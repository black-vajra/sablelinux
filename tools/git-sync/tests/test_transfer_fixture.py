#!/usr/bin/env python3

import hashlib
import sys
import tempfile

from pathlib import Path

work = Path(__file__).resolve().parents[1]
fixture = work / "fixtures/integration-v1"

sys.path.insert(0, str(work / "candidate"))

from sync_transfer import transfer
from sync_conflicts import git_bytes

source = fixture / "source"
destination = fixture / "destination"

checkpoint = dict(
    line.split("=", 1)
    for line in
    (fixture / "checkpoint.txt").read_text().splitlines()
)

base = checkpoint["BASE"]
target = checkpoint["TARGET"]


def lg(*args):
    return git_bytes(source, *args)


def dg(*args):
    return git_bytes(destination, *args)


def protected_hashes():
    files = [
        destination / "runtime/catalog.sqlite3",
        destination / "operator-notes.txt"
    ]

    return {
        str(path): hashlib.sha256(path.read_bytes()).hexdigest()
        for path in files
    }


before = protected_hashes()

with tempfile.TemporaryDirectory(
    prefix="transfer-",
    dir=fixture
) as temporary:

    bundle = Path(temporary) / "transfer.bundle"

    action = transfer(
        lg, dg, "main",
        base, target, bundle
    )

    assert action == "FAST_FORWARD"

    print("PASS: Fast-forward transaction completed.")

    assert protected_hashes() == before

    print("PASS: Protected file contents unchanged.")

    action = transfer(
        lg, dg, "main",
        target, target, bundle
    )

    assert action == "NOOP"

    print("PASS: Repeated synchronization is a no-op.")

assert not bundle.exists()

print("PASS: Temporary bundle removed.")
