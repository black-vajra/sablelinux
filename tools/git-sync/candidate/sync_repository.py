#!/usr/bin/env python3

"""Repository identity, ownership and path safeguards."""

import os
import subprocess
import sys
from pathlib import Path

from sync_config import (
    load_config,
    parse_args,
    remote_matches,
    require,
)
from sync_runtime import validate_runtime


def execute(command):
    result = subprocess.run(
        command,
        capture_output=True,
        text=True
    )

    require(
        result.returncode == 0,
        f"Command failed: {command[0]}: {result.stderr.strip()}"
    )

    return result.stdout.strip()


def privileged(*args):
    return execute(["sudo", *map(str, args)])


def local_git(path, *args):
    return execute([
        "/usr/bin/env",
        "GIT_OPTIONAL_LOCKS=0",
        "/usr/bin/git",
        "-c", "core.fsmonitor=false",
        "-C", str(path),
        *args
    ])


def destination_git(path, home, uid, gid, *args):
    code = """
import os
import sys

uid = int(sys.argv[1])
gid = int(sys.argv[2])
home = sys.argv[3]
repo = sys.argv[4]

os.setgroups([])
os.setgid(gid)
os.setuid(uid)

env = {
    "HOME": home,
    "PATH": "/usr/bin:/bin",
    "LANG": "C",
    "GIT_OPTIONAL_LOCKS": "0"
}

os.chdir(repo)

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

    return privileged(
        "/usr/bin/python3", "-c", code,
        uid, gid, home, path, *args
    )


def validate_path(path, mountpoint, identity):
    path = str(path)

    resolved = privileged(
        "realpath", "-e", "--", path
    )

    require(
        resolved == path,
        f"Unexpected path resolution: {path}"
    )

    require(
        privileged(
            "realpath", "-e", "--", f"{path}/.git"
        ) == f"{path}/.git",
        f"Unexpected Git directory resolution: {path}"
    )

    for item in (path, f"{path}/.git"):
        privileged("test", "-d", item)

        actual_mount = privileged(
            "findmnt", "-n", "-o", "TARGET",
            "-T", item
        )

        require(
            actual_mount == mountpoint,
            f"Unexpected filesystem for {item}"
        )

        owner = privileged(
            "stat", "-c", "%u:%g", "--", item
        )

        expected = f'{identity["uid"]}:{identity["gid"]}'

        require(
            owner == expected,
            f"Ownership mismatch: {item}: {owner}"
        )


def validate_git(git, path, repo):
    require(
        git("rev-parse", "--show-toplevel") == str(path),
        f"Unexpected repository root: {path}"
    )

    require(
        git("rev-parse", "--absolute-git-dir")
        == str(path / ".git"),
        f"Unexpected Git metadata directory: {path}"
    )

    require(
        git("branch", "--show-current") == repo["branch"],
        f"Branch mismatch: {path}"
    )

    remote = git("remote", "get-url", "origin")

    require(
        remote_matches(remote, repo["remote"]),
        f"Unexpected repository remote: {path}"
    )

    return git("rev-parse", "HEAD")


def validate_repository(cfg, host, destination, name):
    repo = cfg["repositories"][name]

    source = Path(host["home"]) / repo["directory"]

    destination_home = (
        Path(cfg["mountpoint"])
        / destination["home"].lstrip("/")
    )

    target = destination_home / repo["directory"]

    validate_path(source, "/", host)
    validate_path(target, cfg["mountpoint"], destination)

    def lg(*args):
        return local_git(source, *args)

    def dg(*args):
        return destination_git(
            target,
            destination_home,
            destination["uid"],
            destination["gid"],
            *args
        )

    source_head = validate_git(lg, source, repo)
    target_head = validate_git(dg, target, repo)

    return {
        "name": name,
        "source": str(source),
        "destination": str(target),
        "source_head": source_head,
        "destination_head": target_head
    }


def main():
    config_path = Path(__file__).resolve().with_name(
        "git-sync.json"
    )

    cfg = load_config(config_path)
    args, selected = parse_args(cfg)

    require(
        args.dry_run and not args.list,
        "Development module requires --dry-run"
    )

    host, destination, _, _ = validate_runtime(
        cfg, dry_run=True
    )

    subprocess.run(["sudo", "-v"], check=True)

    for name in selected:
        result = validate_repository(
            cfg, host, destination, name
        )

        print(f"\n=== {name} ===")

        for key, value in result.items():
            print(f"{key}: {value}")

        print("PASS: Repository identity")
        print("PASS: Filesystem containment")
        print("PASS: Numeric ownership")
        print("PASS: Branch and remote identity")

    print("\nPASS: All selected repositories validated.")
    print("VALIDATION ONLY: No synchronization performed.")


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
