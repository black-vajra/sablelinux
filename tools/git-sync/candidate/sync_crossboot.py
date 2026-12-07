#!/usr/bin/env python3

"""Refuse synchronization when the secondary OS has
an unresolved transaction journal."""

import subprocess
from pathlib import Path


def assert_secondary_clear(cfg, destination):

    path = (
        Path(cfg["mountpoint"])
        / destination["home"].lstrip("/")
        / ".sable-git-sync-lock"
        / "journal"
        / "active.json"
    )

    code = """
import os
import sys
import stat
from pathlib import Path

path = Path(sys.argv[1])

for component in reversed(path.parents):
    try:
        info = os.lstat(component)
    except FileNotFoundError:
        print("CLEAR")
        sys.exit(0)

    if not stat.S_ISDIR(info.st_mode):
        sys.exit("Unsafe secondary journal directory")

try:
    os.lstat(path)
except FileNotFoundError:
    print("CLEAR")
else:
    print("PENDING")
"""

    result = subprocess.run(
        [
            "sudo", "/usr/bin/python3",
            "-I", "-c", code, str(path)
        ],
        capture_output=True,
        text=True,
        check=True
    )

    status = result.stdout.strip()

    if status == "PENDING":
        raise ValueError(
            f"Unresolved secondary transaction: {path}"
        )

    if status != "CLEAR":
        raise ValueError(
            "Unable to establish secondary journal state"
        )

    return True
