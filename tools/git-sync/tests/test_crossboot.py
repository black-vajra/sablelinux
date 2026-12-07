import subprocess
import sys
import tempfile
import unittest

from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "candidate"))

from sync_crossboot import assert_secondary_clear


class CrossbootTests(unittest.TestCase):

    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)

        self.root = Path(self.temp.name)

        self.cfg = {"mountpoint": str(self.root)}
        self.destination = {"home": "/home/fixture"}

        self.state = (
            self.root / "home/fixture/.sable-git-sync-lock"
        )

        self.journal = self.state / "journal"

    def check(self):
        return assert_secondary_clear(
            self.cfg, self.destination
        )

    def test_absent_journal_accepted(self):
        self.assertTrue(self.check())

    def test_empty_journal_accepted(self):
        self.journal.mkdir(parents=True)
        self.assertTrue(self.check())

    def test_completed_transaction_accepted(self):
        self.journal.mkdir(parents=True)

        (self.journal / "completed.json").write_text(
            '{"stage":"COMPLETE"}'
        )

        self.assertTrue(self.check())

    def test_pending_transaction_refused(self):
        self.journal.mkdir(parents=True)

        (self.journal / "active.json").write_text(
            '{"stage":"FAST_FORWARD_COMPLETE"}'
        )

        with self.assertRaisesRegex(
            ValueError, "Unresolved secondary transaction"
        ):
            self.check()

    def test_malformed_pending_transaction_refused(self):
        self.journal.mkdir(parents=True)

        (self.journal / "active.json").write_text(
            "Invalid JSON"
        )

        with self.assertRaises(ValueError):
            self.check()

    def test_pending_symlink_refused(self):
        self.journal.mkdir(parents=True)

        (self.journal / "active.json").symlink_to(
            "/nonexistent"
        )

        with self.assertRaises(ValueError):
            self.check()

    def test_symlink_directory_refused(self):
        self.state.parent.mkdir(parents=True)
        self.state.symlink_to("/tmp")

        with self.assertRaises(
            subprocess.CalledProcessError
        ):
            self.check()

    def test_invalid_directory_refused(self):
        self.state.parent.mkdir(parents=True)
        self.state.write_text("Not a directory")

        with self.assertRaises(
            subprocess.CalledProcessError
        ):
            self.check()


if __name__ == "__main__":
    unittest.main(verbosity=2)
