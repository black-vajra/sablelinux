#!/usr/bin/env python3

"""Configuration trust and incoming filesystem collision checks."""

import os
import stat

from pathlib import Path


def require(condition, message):
    if not condition:
        raise ValueError(message)


def validate_config_file(path, expected_uid):

    path = Path(path)
    info = path.lstat()

    require(
        stat.S_ISREG(info.st_mode),
        "Configuration must be a regular file"
    )

    require(
        info.st_uid == expected_uid,
        "Configuration ownership mismatch"
    )

    require(
        not info.st_mode & 0o022,
        "Configuration is writable by group or others"
    )

    require(
        info.st_nlink == 1,
        "Unexpected configuration hard links"
    )


def validate_incoming_filesystem(
    incoming, tracked, inspect
):
    """
    incoming: paths present in the target revision
              that change relative to the base revision.

    tracked: paths tracked in the destination base revision.

    inspect: returns None for absent paths or an lstat mode.
    """

    for path in sorted(incoming):

        parts = path.split(b"/")

        require(
            all(part not in (b"", b".", b"..", b".git")
                for part in parts),
            f"Unsafe incoming path: {path!r}"
        )

        for length in range(1, len(parts)):

            parent = b"/".join(parts[:length])
            mode = inspect(parent)

            if mode is None:
                continue

            require(
                stat.S_ISDIR(mode),
                f"Incoming parent is not a directory: {parent!r}"
            )

        mode = inspect(path)

        if mode is None:
            continue

        if path not in tracked:

            raise ValueError(
                f"Incoming path already exists: {path!r}"
            )

        require(
            not stat.S_ISDIR(mode),
            f"Tracked file replaced by directory: {path!r}"
        )


def local_inspector(root):

    root = os.fsencode(root)

    def inspect(path):

        try:
            return os.lstat(
                os.path.join(root, path)
            ).st_mode

        except (FileNotFoundError, NotADirectoryError):
            return None

    return inspect
