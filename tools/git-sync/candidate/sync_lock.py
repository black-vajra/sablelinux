#!/usr/bin/env python3

"""Exclusive synchronization process locking."""

import fcntl
import os
import stat

from contextlib import contextmanager
from pathlib import Path


@contextmanager
def exclusive_lock(directory):
    directory = Path(directory)

    directory.mkdir(mode=0o700, exist_ok=True)

    info = directory.lstat()

    if not stat.S_ISDIR(info.st_mode):
        raise ValueError("Invalid lock directory")

    if info.st_uid != os.getuid():
        raise ValueError("Lock directory ownership mismatch")

    if stat.S_IMODE(info.st_mode) != 0o700:
        raise ValueError("Unsafe lock directory permissions")

    path = directory / "sable-git-sync.lock"

    fd = os.open(
        path,
        os.O_RDWR | os.O_CREAT |
        os.O_NOFOLLOW | os.O_CLOEXEC,
        0o600
    )

    acquired = False

    try:
        info = os.fstat(fd)

        if not stat.S_ISREG(info.st_mode):
            raise ValueError("Invalid lock file")

        if info.st_uid != os.getuid():
            raise ValueError("Lock file ownership mismatch")

        if info.st_nlink != 1:
            raise ValueError("Unexpected lock file links")

        if stat.S_IMODE(info.st_mode) != 0o600:
            raise ValueError("Unsafe lock file permissions")

        try:
            fcntl.flock(
                fd,
                fcntl.LOCK_EX | fcntl.LOCK_NB
            )
        except BlockingIOError:
            raise ValueError(
                "Another synchronization process is active"
            ) from None

        acquired = True

        yield

    finally:
        if acquired:
            fcntl.flock(fd, fcntl.LOCK_UN)

        os.close(fd)
