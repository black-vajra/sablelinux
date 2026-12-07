#!/usr/bin/env python3

"""Private temporary Git bundle workspace."""

import os
import stat
import subprocess
import tempfile

from contextlib import contextmanager
from pathlib import Path


def require(condition, message):
    if not condition:
        raise ValueError(message)


@contextmanager
def private_bundle_workspace(uid, gid):

    directory = Path(
        tempfile.mkdtemp(
            prefix="sable-git-sync.",
            dir="/tmp"
        )
    )

    directory.chmod(0o700)

    bundle = directory / "transfer.bundle"

    prepared = False

    def prepare(path):
        nonlocal prepared

        path = Path(path)

        require(
            path == bundle,
            "Unexpected transfer bundle path"
        )

        require(
            not prepared,
            "Transfer bundle already prepared"
        )

        info = path.lstat()

        require(
            stat.S_ISREG(info.st_mode),
            "Invalid transfer bundle type"
        )

        require(
            info.st_uid == os.getuid(),
            "Unexpected bundle ownership"
        )

        require(
            info.st_nlink == 1,
            "Unexpected bundle hard links"
        )

        path.chmod(0o600)

        owner = f"{uid}:{gid}"

        subprocess.run(
            [
                "sudo", "chown", "--no-dereference",
                owner, str(path)
            ],
            check=True
        )

        subprocess.run(
            [
                "sudo", "chown", "--no-dereference",
                owner, str(directory)
            ],
            check=True
        )

        for item, mode in (
            (directory, "700"),
            (bundle, "600")
        ):
            actual = subprocess.check_output(
                [
                    "sudo", "stat",
                    "-c", "%u:%g:%a",
                    "--", str(item)
                ],
                text=True
            ).strip()

            require(
                actual == f"{owner}:{mode}",
                f"Transfer permissions mismatch: {item}"
            )

        prepared = True

    try:
        yield bundle, prepare

    finally:
        subprocess.run(
            [
                "sudo", "rm", "-f",
                "--", str(bundle)
            ],
            check=True
        )

        subprocess.run(
            [
                "sudo", "rmdir",
                "--", str(directory)
            ],
            check=True
        )
