#!/usr/bin/env python3

import hashlib
import subprocess
import sys
import tempfile
import unittest

from pathlib import Path

WORK = Path(__file__).resolve().parents[1]

sys.path.insert(0, str(WORK / "candidate"))

from sync_transfer import transfer
from sync_conflicts import git_bytes


class TransferNegativeTests(unittest.TestCase):

    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)

        self.root = Path(self.temp.name)
        self.source = self.root / "source"
        self.destination = self.root / "destination"
        self.bundle = self.root / "transfer.bundle"

        subprocess.run(
            [
                "git", "init", "-q",
                "--initial-branch=main",
                str(self.source)
            ],
            check=True
        )

        self.configure(self.lg)

        (self.source / "README.md").write_text(
            "Baseline\n"
        )

        (self.source / ".gitignore").write_text(
            "*.sqlite3\n"
        )

        self.lg("add", ".")
        self.lg("commit", "-qm", "Baseline")

        self.base = self.head(self.lg)

        subprocess.run(
            [
                "git", "clone", "-q",
                "--no-hardlinks",
                str(self.source),
                str(self.destination)
            ],
            check=True
        )

        self.configure(self.dg)

        (self.source / "incoming.txt").write_text(
            "Published update\n"
        )

        self.lg("add", "incoming.txt")
        self.lg("commit", "-qm", "Incoming update")

        self.target = self.head(self.lg)

    def configure(self, git):
        git("config", "user.name", "SableLinux Test")
        git("config", "user.email", "test@example.invalid")
        git("config", "commit.gpgsign", "false")

    def lg(self, *args):
        return git_bytes(self.source, *args)

    def dg(self, *args):
        return git_bytes(self.destination, *args)

    def head(self, git):
        return git("rev-parse", "HEAD").decode().strip()

    def digest(self, path):
        return hashlib.sha256(path.read_bytes()).hexdigest()

    def attempt(self, base=None, target=None):
        return transfer(
            self.lg,
            self.dg,
            "main",
            base or self.base,
            target or self.target,
            self.bundle
        )

    def assert_refused(self, message, base=None, target=None):
        before_head = self.head(self.dg)

        before_tracking = self.dg(
            "rev-parse", "origin/main"
        )

        before_status = self.dg(
            "status", "--porcelain=v1", "-z", "--ignored"
        )

        with self.assertRaisesRegex(ValueError, message):
            self.attempt(base, target)

        self.assertEqual(
            self.head(self.dg),
            before_head
        )

        self.assertEqual(
            self.dg("rev-parse", "origin/main"),
            before_tracking
        )

        self.assertEqual(
            self.dg(
                "status", "--porcelain=v1", "-z", "--ignored"
            ),
            before_status
        )

        self.assertFalse(self.bundle.exists())

    def test_dirty_source(self):
        (self.source / "README.md").write_text(
            "Uncommitted source work\n"
        )

        self.assert_refused(
            "Source: tracked working-tree changes"
        )

    def test_dirty_destination(self):
        path = self.destination / "README.md"
        path.write_text("Uncommitted destination work\n")

        before = self.digest(path)

        self.assert_refused(
            "Destination: tracked working-tree changes"
        )

        self.assertEqual(self.digest(path), before)

    def test_staged_destination(self):
        path = self.destination / "README.md"
        path.write_text("Staged destination work\n")

        self.dg("add", "README.md")

        before = self.digest(path)

        self.assert_refused(
            "Destination: tracked working-tree changes"
        )

        self.assertEqual(self.digest(path), before)

    def test_untracked_collision(self):
        path = self.destination / "incoming.txt"

        path.write_text("Preserve local content\n")

        before = self.digest(path)

        self.assert_refused("Incoming path conflicts")

        self.assertEqual(self.digest(path), before)

    def test_ignored_database_collision(self):
        source_db = self.source / "catalog.sqlite3"
        source_db.write_text("Incoming database\n")

        self.lg("add", "-f", "catalog.sqlite3")
        self.lg("commit", "-qm", "Tracked database")

        self.target = self.head(self.lg)

        destination_db = (
            self.destination / "catalog.sqlite3"
        )

        destination_db.write_text(
            "Preserve original scientific data\n"
        )

        before = self.digest(destination_db)

        self.assert_refused("Incoming path conflicts")

        self.assertEqual(
            self.digest(destination_db), before
        )

    def test_directory_collision(self):
        directory = self.destination / "incoming.txt"
        directory.mkdir()

        path = directory / "research.dat"
        path.write_text("Preserve directory content\n")

        before = self.digest(path)

        self.assert_refused("Incoming path conflicts")

        self.assertEqual(self.digest(path), before)

    def test_destination_revision_changed(self):
        (self.destination / "local.txt").write_text(
            "Independent local commit\n"
        )

        self.dg("add", "local.txt")
        self.dg("commit", "-qm", "Independent local work")

        self.assert_refused(
            "Destination revision changed"
        )

    def test_tracking_reference_changed(self):
        self.dg(
            "update-ref",
            "refs/remotes/origin/main",
            self.target
        ) if self.has_target_object() else None

        if not self.has_target_object():
            self.dg("fetch", "-q", "origin", "main")

        self.assert_refused(
            "Destination tracking reference changed"
        )

    def has_target_object(self):
        result = subprocess.run(
            [
                "git", "-C", str(self.destination),
                "cat-file", "-e", self.target
            ],
            capture_output=True
        )

        return result.returncode == 0

    def test_source_revision_changed(self):
        (self.source / "later.txt").write_text(
            "Later source revision\n"
        )

        self.lg("add", "later.txt")
        self.lg("commit", "-qm", "Later source work")

        self.assert_refused("Source revision changed")


if __name__ == "__main__":
    unittest.main(verbosity=2)
