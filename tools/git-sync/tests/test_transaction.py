#!/usr/bin/env python3

import hashlib
import subprocess
import sys
import tempfile
import unittest

from pathlib import Path

WORK = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(WORK / "candidate"))

from sync_conflicts import git_bytes
from sync_journal import TransactionJournal
from sync_transaction import execute_transaction


class SimulatedInterruption(Exception):
    pass


class InterruptingJournal(TransactionJournal):

    def __init__(self, directory, interrupt_stage):
        super().__init__(directory)
        self.interrupt_stage = interrupt_stage

    def advance(self, stage):
        super().advance(stage)

        if stage == self.interrupt_stage:
            raise SimulatedInterruption(
                f"Interrupted after {stage}"
            )


class TransactionTests(unittest.TestCase):

    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)

        self.root = Path(self.temp.name)
        self.source = self.root / "source"
        self.destination = self.root / "destination"
        self.bundle = self.root / "transfer.bundle"
        self.journal_path = self.root / "journal"

        subprocess.run(
            [
                "git", "init", "-q",
                "--initial-branch=main",
                str(self.source)
            ],
            check=True
        )

        self.lg("config", "user.name", "SableLinux Test")
        self.lg("config", "user.email", "test@example.invalid")
        self.lg("config", "commit.gpgsign", "false")

        (self.source / "README.md").write_text("Baseline\n")
        (self.source / ".gitignore").write_text("*.sqlite3\n")

        self.lg("add", ".")
        self.lg("commit", "-qm", "Baseline")

        self.base = self.revision(self.lg, "HEAD")

        subprocess.run(
            [
                "git", "clone", "-q", "--no-hardlinks",
                str(self.source), str(self.destination)
            ],
            check=True
        )

        self.protected = self.destination / "catalog.sqlite3"
        self.protected.write_bytes(b"Protected scientific data\n")

        self.original_hash = self.digest()

        (self.source / "update.txt").write_text(
            "Engineering update\n"
        )

        self.lg("add", "update.txt")
        self.lg("commit", "-qm", "Engineering update")

        self.target = self.revision(self.lg, "HEAD")

        self.plan = {
            "name": "fixture",
            "source": str(self.source),
            "destination": str(self.destination),
            "destination_head": self.base,
            "source_head": self.target,
            "action": "FAST_FORWARD"
        }

    def lg(self, *args):
        return git_bytes(self.source, *args)

    def dg(self, *args):
        return git_bytes(self.destination, *args)

    def revision(self, git, ref):
        return git("rev-parse", ref).decode().strip()

    def digest(self):
        return hashlib.sha256(
            self.protected.read_bytes()
        ).hexdigest()

    def execute(self, journal):
        return execute_transaction(
            journal, self.plan,
            self.lg, self.dg,
            "main", self.bundle
        )

    def assert_interrupted(self, stage, expected_head,
                           expected_tracking):

        journal = InterruptingJournal(
            self.journal_path, stage
        )

        with self.assertRaises(SimulatedInterruption):
            self.execute(journal)

        reopened = TransactionJournal(self.journal_path)

        record = reopened.pending()

        self.assertIsNotNone(record)
        self.assertEqual(record["stage"], stage)
        self.assertIn(
            "SimulatedInterruption", record["error"]
        )

        self.assertEqual(
            self.revision(self.dg, "HEAD"),
            expected_head
        )

        self.assertEqual(
            self.revision(self.dg, "origin/main"),
            expected_tracking
        )

        self.assertEqual(
            self.digest(), self.original_hash
        )

        with self.assertRaisesRegex(
            ValueError, "Unresolved"
        ):
            self.execute(reopened)

    def test_interrupt_after_bundle_creation(self):
        self.assert_interrupted(
            "BUNDLE_CREATED",
            self.base, self.base
        )

    def test_interrupt_after_bundle_verification(self):
        self.assert_interrupted(
            "BUNDLE_VERIFIED",
            self.base, self.base
        )

    def test_interrupt_after_object_import(self):
        self.assert_interrupted(
            "OBJECTS_IMPORTED",
            self.base, self.base
        )

    def test_interrupt_after_fast_forward(self):
        self.assert_interrupted(
            "FAST_FORWARD_COMPLETE",
            self.target, self.base
        )

    def test_interrupt_after_tracking_update(self):
        self.assert_interrupted(
            "TRACKING_UPDATED",
            self.target, self.target
        )

    def test_interrupt_after_final_verification(self):
        self.assert_interrupted(
            "VERIFIED",
            self.target, self.target
        )

    def test_successful_transaction(self):
        journal = TransactionJournal(self.journal_path)

        self.assertEqual(
            self.execute(journal),
            "FAST_FORWARD"
        )

        self.assertIsNone(journal.pending())

        archives = list(self.journal_path.glob("*.json"))
        self.assertEqual(len(archives), 1)

        self.assertEqual(
            self.revision(self.dg, "HEAD"),
            self.target
        )

        self.assertEqual(
            self.revision(self.dg, "origin/main"),
            self.target
        )

        self.assertEqual(
            self.digest(), self.original_hash
        )

    def test_noop_creates_no_transaction(self):
        journal = TransactionJournal(self.journal_path)

        self.plan["action"] = "NOOP"
        self.plan["source_head"] = self.base

        self.lg("reset", "--hard", self.base)

        self.assertEqual(self.execute(journal), "NOOP")
        self.assertIsNone(journal.pending())

        self.assertEqual(
            list(self.journal_path.glob("*.json")),
            []
        )

        self.assertEqual(
            self.digest(), self.original_hash
        )


if __name__ == "__main__":
    unittest.main(verbosity=2)
