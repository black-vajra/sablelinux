#!/usr/bin/env python3

import hashlib
import json
import os
import subprocess
import sys
import tempfile

from pathlib import Path

WORK = Path(__file__).resolve().parents[1]

sys.path.insert(0, str(WORK / "candidate"))

from sync_bundle import private_bundle_workspace
from sync_conflicts import git_bytes
from sync_journal import TransactionJournal
from sync_preflight import destination_bytes
from sync_transaction import execute_transaction


def run(*args):
    subprocess.run(
        list(map(str, args)),
        check=True
    )


def revision(git, ref):
    return git("rev-parse", ref).decode().strip()


root = Path(
    tempfile.mkdtemp(
        prefix="sable-sync-integrated.",
        dir="/tmp"
    )
)

root.chmod(0o711)

source = root / "source"
destination = root / "destination"
destination_home = root / "destination-home"
journal_path = root / "journal"

uid = 1000
gid = 1000

try:
    run(
        "git", "init", "-q",
        "--initial-branch=main", source
    )

    def lg(*args):
        return git_bytes(source, *args)

    lg("config", "user.name", "SableLinux Test")
    lg("config", "user.email", "test@example.invalid")
    lg("config", "commit.gpgsign", "false")

    (source / "README.md").write_text("Baseline\n")
    (source / ".gitignore").write_text("*.sqlite3\n")

    lg("add", ".")
    lg("commit", "-qm", "Baseline")

    base = revision(lg, "HEAD")

    run(
        "git", "clone", "-q", "--no-hardlinks",
        source, destination
    )

    protected = {
        "catalog.sqlite3": b"Protected scientific data\n",
        "operator-notes.txt": b"Preserve operator notes\n"
    }

    for name, content in protected.items():
        (destination / name).write_bytes(content)

    (source / "update.txt").write_text(
        "Engineering update\n"
    )

    lg("add", "update.txt")
    lg("commit", "-qm", "Engineering update")

    target = revision(lg, "HEAD")

    destination_home.mkdir(mode=0o700)

    run(
        "sudo", "chown", f"{uid}:{gid}",
        destination_home
    )

    run(
        "sudo", "chown", "-R", f"{uid}:{gid}",
        destination
    )

    run("sudo", "chmod", "700", destination)

    def dg(*args):
        return destination_bytes(
            destination,
            destination_home,
            uid, gid,
            *args
        )

    plan = {
        "name": "fixture",
        "source": str(source),
        "destination": str(destination),
        "destination_head": base,
        "source_head": target,
        "action": "FAST_FORWARD"
    }

    journal = TransactionJournal(journal_path)

    print("=== EXECUTE ACTUAL CANDIDATE MODULES ===")

    with private_bundle_workspace(uid, gid) as (
        bundle, prepare
    ):

        bundle_directory = bundle.parent

        action = execute_transaction(
            journal, plan,
            lg, dg, "main", bundle,
            prepare_bundle=prepare
        )

        assert action == "FAST_FORWARD"

    assert not bundle_directory.exists()

    print("PASS: Integrated bundle cleanup.")

    assert revision(dg, "HEAD") == target

    assert revision(
        dg, "origin/main"
    ) == target

    print("PASS: Final destination references.")

    assert journal.pending() is None

    archives = list(journal_path.glob("*.json"))

    assert len(archives) == 1

    record = json.loads(
        archives[0].read_text()
    )

    assert record["stage"] == "COMPLETE"
    assert record["error"] is None

    print("PASS: Persistent transaction archived.")

    for name, content in protected.items():

        expected = hashlib.sha256(
            content
        ).hexdigest()

        received = subprocess.check_output(
            [
                "sudo", "sha256sum",
                str(destination / name)
            ],
            text=True
        ).split()[0]

        assert received == expected, name

        print(f"PASS: Protected file: {name}")

    unexpected = subprocess.check_output(
        [
            "sudo", "find", str(destination),
            "(",
            "!", "-uid", str(uid),
            "-o",
            "!", "-gid", str(gid),
            ")",
            "-print"
        ],
        text=True
    )

    assert not unexpected, unexpected

    print("PASS: Recursive destination ownership.")

    plan["destination_head"] = target
    plan["action"] = "NOOP"

    with private_bundle_workspace(uid, gid) as (
        bundle, prepare
    ):

        action = execute_transaction(
            journal, plan,
            lg, dg, "main", bundle,
            prepare_bundle=prepare
        )

        assert action == "NOOP"

    assert len(list(journal_path.glob("*.json"))) == 1

    print("PASS: Repeated synchronization is a no-op.")

    print("PASS: Integrated cross-UID transaction.")

finally:
    run("sudo", "rm", "-rf", "--", root)

assert not root.exists()

print("PASS: Disposable fixture removed.")
