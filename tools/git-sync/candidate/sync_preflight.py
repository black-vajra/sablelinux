#!/usr/bin/env python3

"""Read-only synchronization planning."""

import json
import os
import subprocess
import sys

from pathlib import Path

from sync_config import load_config, parse_args, require
from sync_runtime import validate_runtime
from sync_repository import (
    validate_repository,
    local_git,
    destination_git,
)
from sync_conflicts import (
    git_bytes,
    validate_clean,
    protected_paths,
    incoming_paths,
    validate_conflicts,
    validate_ancestry,
)
from sync_lock import exclusive_lock
from sync_safety import validate_safety
from sync_filesystem import validate_incoming_filesystem
from sync_conflicts import nul_paths


def destination_bytes(path, home, uid, gid, *args):
    code = """
import os
import sys

uid = int(sys.argv[1])
gid = int(sys.argv[2])

os.setgroups([])
os.setgid(gid)
os.setuid(uid)

os.chdir(sys.argv[4])

env = {
    "HOME": sys.argv[3],
    "PATH": "/usr/bin:/bin",
    "LANG": "C",
    "GIT_OPTIONAL_LOCKS": "0"
}

os.execve(
    "/usr/bin/git",
    [
        "git",
        "-c", "core.fsmonitor=false",
        *sys.argv[5:]
    ],
    env
)
"""

    return subprocess.check_output([
        "sudo",
        "/usr/bin/python3",
        "-c", code,
        str(uid),
        str(gid),
        str(home),
        str(path),
        *args
    ])


def verify_published(source, repo, expected):
    branch_ref = f'refs/heads/{repo["branch"]}'

    remote = f'git@github.com:{repo["remote"]}.git'

    result = local_git(
        source,
        "ls-remote", "--exit-code",
        remote, branch_ref
    )

    lines = result.splitlines()

    require(
        len(lines) == 1,
        "Unexpected remote reference response"
    )

    fields = lines[0].split()

    require(
        fields == [expected, branch_ref],
        "Source HEAD differs from published branch"
    )


def plan_repository(cfg, host, destination, name):
    repo = cfg["repositories"][name]

    result = validate_repository(
        cfg, host, destination, name
    )

    source = Path(result["source"])
    target = Path(result["destination"])

    home = (
        Path(cfg["mountpoint"])
        / destination["home"].lstrip("/")
    )

    base = result["destination_head"]
    head = result["source_head"]

    def lg(*args):
        return git_bytes(source, *args)

    def dg(*args):
        return destination_bytes(
            target,
            home,
            destination["uid"],
            destination["gid"],
            *args
        )

    def source_exists(path):
        return os.path.lexists(source / path)

    def destination_exists(path):
        item = target / path

        result = subprocess.run(
            ["sudo", "test", "-e", str(item)]
        )

        require(
            result.returncode in (0, 1),
            "Destination path inspection failed"
        )

        if result.returncode == 0:
            return True

        result = subprocess.run(
            ["sudo", "test", "-L", str(item)]
        )

        require(
            result.returncode in (0, 1),
            "Destination symlink inspection failed"
        )

        return result.returncode == 0

    validate_safety(lg, source_exists, "Source")
    validate_safety(dg, destination_exists, "Destination")

    result["working_tree_safety_verified"] = True

    validate_clean(lg, "Source")
    validate_clean(dg, "Destination")

    verify_published(source, repo, head)

    upstream = destination_git(
        target,
        home,
        destination["uid"],
        destination["gid"],
        "rev-parse",
        f'refs/remotes/origin/{repo["branch"]}'
    )

    require(
        upstream == base,
        "Destination tracking reference mismatch"
    )

    result["published_source_verified"] = True
    result["tracked_trees_clean"] = True

    if base == head:
        result["filesystem_collision_check"] = True
        result["action"] = "NOOP"
        result["incoming_commits"] = 0
        result["incoming_paths"] = 0
        return result

    validate_ancestry(source, base, head)

    protected = protected_paths(dg)
    incoming = incoming_paths(lg, base, head)

    validate_conflicts(protected, incoming)

    tracked = nul_paths(
        dg("ls-files", "--cached", "-z")
    )

    target_paths = nul_paths(
        lg("ls-tree", "-r", "--name-only", "-z", head)
    )

    def destination_inspector(path):
        code = """
import os
import sys

os.setgroups([])
os.setgid(int(sys.argv[2]))
os.setuid(int(sys.argv[1]))

root = os.fsencode(sys.argv[3])
relative = bytes.fromhex(sys.argv[4])

try:
    print(os.lstat(
        os.path.join(root, relative)
    ).st_mode)
except (FileNotFoundError, NotADirectoryError):
    print("ABSENT")
"""

        output = subprocess.check_output(
            [
                "sudo", "/usr/bin/python3",
                "-c", code,
                str(destination["uid"]),
                str(destination["gid"]),
                str(target),
                path.hex()
            ],
            text=True
        ).strip()

        if output == "ABSENT":
            return None

        return int(output)

    validate_incoming_filesystem(
        incoming & target_paths,
        tracked,
        destination_inspector
    )

    result["filesystem_collision_check"] = True

    count = local_git(
        source,
        "rev-list", "--count",
        f"{base}..{head}"
    )

    result["action"] = "FAST_FORWARD"
    result["incoming_commits"] = int(count)
    result["incoming_paths"] = len(incoming)
    result["protected_paths"] = len(protected)

    return result


def main():
    path = Path(__file__).resolve().with_name(
        "git-sync.json"
    )

    cfg = load_config(path)
    args, selected = parse_args(cfg)

    require(
        args.dry_run and not args.list,
        "Preflight engine requires --dry-run"
    )

    lock_directory = (
        Path.home() / ".sable-git-sync-lock"
    )

    with exclusive_lock(lock_directory):

        host, destination, _, _ = validate_runtime(
            cfg, dry_run=True
        )

        subprocess.run(["sudo", "-v"], check=True)

        plans = []

        for name in selected:
            print(f"\n=== PREFLIGHT: {name} ===", flush=True)

            plan = plan_repository(
                cfg, host, destination, name
            )

            plans.append(plan)

            print(json.dumps(plan, indent=2))

            print(f'PASS: {name}: {plan["action"]}')

        print("\n=== SYNCHRONIZATION SUMMARY ===")

        for plan in plans:
            print(
                f'{plan["name"]:12} '
                f'{plan["action"]:15} '
                f'commits={plan["incoming_commits"]}'
            )

        print("\nPASS: All selected preflight checks passed.")
        print("DRY RUN: No repository changes performed.")


if __name__ == "__main__":
    try:
        main()
    except (
        ValueError,
        KeyError,
        TypeError,
        OSError,
        subprocess.SubprocessError
    ) as exc:
        print(f"FAIL: {exc}", file=sys.stderr)
        sys.exit(1)
