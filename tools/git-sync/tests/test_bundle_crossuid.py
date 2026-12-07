#!/usr/bin/env python3

import hashlib
import os
import subprocess
import sys

from pathlib import Path

WORK = Path(__file__).resolve().parents[1]

sys.path.insert(0, str(WORK / "candidate"))

from sync_bundle import private_bundle_workspace

source = WORK / "fixtures/integration-v1/source"

with private_bundle_workspace(1000, 1000) as (
    bundle, prepare
):

    directory = bundle.parent

    subprocess.run(
        [
            "git", "-C", str(source),
            "bundle", "create",
            str(bundle), "main"
        ],
        check=True
    )

    before = hashlib.sha256(
        bundle.read_bytes()
    ).hexdigest()

    prepare(bundle)

    code = """
import hashlib
import os
import subprocess
import sys

os.chdir("/")
os.setgroups([])
os.setgid(1000)
os.setuid(1000)

with open(sys.argv[1], "rb") as stream:
    actual = hashlib.file_digest(
        stream, "sha256"
    ).hexdigest()

assert actual == sys.argv[2]

print("PASS: Cross-UID bundle SHA256 verified.")

subprocess.run(
    [
        "/usr/bin/git", "bundle",
        "list-heads", sys.argv[1]
    ],
    check=True
)

print("PASS: Destination Git access verified.")
"""

    subprocess.run(
        [
            "sudo", "/usr/bin/python3",
            "-c", code,
            str(bundle), before
        ],
        check=True
    )

    assert not os.access(bundle, os.R_OK)

    print("PASS: Source unprivileged access revoked.")

    try:
        prepare(bundle)
    except ValueError:
        print("PASS: Duplicate preparation refused.")
    else:
        raise AssertionError(
            "Duplicate preparation accepted"
        )

assert not directory.exists()

print("PASS: Private workspace removed.")
