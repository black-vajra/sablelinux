#!/usr/bin/env python3

"""Persistent synchronization transaction journal."""

import json
import os
import stat
import tempfile
import uuid

from datetime import datetime, timezone
from pathlib import Path


STAGES = (
    "PREPARED",
    "BUNDLE_CREATED",
    "BUNDLE_VERIFIED",
    "OBJECTS_IMPORTED",
    "FAST_FORWARD_COMPLETE",
    "TRACKING_UPDATED",
    "VERIFIED",
    "COMPLETE",
)


def utc_now():
    return datetime.now(timezone.utc).isoformat()


def require(condition, message):
    if not condition:
        raise ValueError(message)


class TransactionJournal:

    def __init__(self, directory):
        self.directory = Path(directory)

        self.directory.mkdir(
            mode=0o700,
            exist_ok=True
        )

        info = self.directory.lstat()

        require(
            stat.S_ISDIR(info.st_mode),
            "Invalid journal directory"
        )

        require(
            info.st_uid == os.getuid(),
            "Journal directory ownership mismatch"
        )

        require(
            stat.S_IMODE(info.st_mode) == 0o700,
            "Unsafe journal directory permissions"
        )

        self.active = self.directory / "active.json"

    def atomic_write(self, path, record):
        fd, temporary = tempfile.mkstemp(
            prefix=".journal-",
            dir=self.directory
        )

        try:
            with os.fdopen(
                fd, "w", encoding="utf-8"
            ) as stream:

                json.dump(record, stream, indent=2)
                stream.write("\n")
                stream.flush()

                os.fsync(stream.fileno())

            os.replace(temporary, path)

            self.sync_directory()

        finally:
            if os.path.exists(temporary):
                os.unlink(temporary)

    def sync_directory(self):
        fd = os.open(
            self.directory,
            os.O_RDONLY | os.O_DIRECTORY
        )

        try:
            os.fsync(fd)
        finally:
            os.close(fd)

    def pending(self):
        if not self.active.exists():
            require(
                not self.active.is_symlink(),
                "Unexpected journal symlink"
            )
            return None

        info = self.active.lstat()

        require(
            stat.S_ISREG(info.st_mode),
            "Invalid active journal"
        )

        require(
            info.st_uid == os.getuid(),
            "Active journal ownership mismatch"
        )

        require(
            stat.S_IMODE(info.st_mode) == 0o600,
            "Unsafe active journal permissions"
        )

        with self.active.open(
            encoding="utf-8"
        ) as stream:

            return json.load(stream)

    def assert_clear(self):
        record = self.pending()

        require(
            record is None,
            "Unresolved synchronization transaction"
        )

    def begin(self, repository, source, destination,
              base, target):

        self.assert_clear()

        record = {
            "schema_version": 1,
            "transaction_id": uuid.uuid4().hex,
            "repository": repository,
            "source": str(source),
            "destination": str(destination),
            "base": base,
            "target": target,
            "started_utc": utc_now(),
            "updated_utc": utc_now(),
            "stage": "PREPARED",
            "error": None
        }

        self.atomic_write(self.active, record)

        return record

    def advance(self, stage):
        record = self.pending()

        require(
            record is not None,
            "No active transaction"
        )

        require(
            stage in STAGES,
            "Unknown transaction stage"
        )

        require(
            STAGES.index(stage)
            == STAGES.index(record["stage"]) + 1,
            "Invalid transaction stage transition"
        )

        record["stage"] = stage
        record["updated_utc"] = utc_now()

        self.atomic_write(self.active, record)

    def failure(self, message):
        record = self.pending()

        require(
            record is not None,
            "No active transaction"
        )

        record["error"] = str(message)
        record["updated_utc"] = utc_now()

        self.atomic_write(self.active, record)

    def complete(self):
        record = self.pending()

        require(
            record is not None,
            "No active transaction"
        )

        require(
            record["error"] is None,
            "Failed transaction requires investigation"
        )

        require(
            record["stage"] == "VERIFIED",
            "Transaction has not been verified"
        )

        self.advance("COMPLETE")

        record = self.pending()

        archive = self.directory / (
            record["transaction_id"] + ".json"
        )

        require(
            not archive.exists(),
            "Transaction archive already exists"
        )

        os.rename(self.active, archive)

        self.sync_directory()

        return archive
