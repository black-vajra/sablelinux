import json
import sys
import tempfile
import unittest

from pathlib import Path

sys.path.insert(
    0,
    str(Path(__file__).resolve().parents[1] / "candidate")
)

from sync_journal import TransactionJournal, STAGES


class JournalTests(unittest.TestCase):

    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)

        self.path = Path(self.temp.name) / "journal"
        self.journal = TransactionJournal(self.path)

    def begin(self):
        return self.journal.begin(
            "radio",
            "/fixture/source",
            "/fixture/destination",
            "a" * 40,
            "b" * 40
        )

    def test_initial_state(self):
        self.assertIsNone(self.journal.pending())
        self.journal.assert_clear()

    def test_persistent_prepared_state(self):
        self.begin()

        reopened = TransactionJournal(self.path)

        self.assertEqual(
            reopened.pending()["stage"],
            "PREPARED"
        )

    def test_second_transaction_refused(self):
        self.begin()

        with self.assertRaisesRegex(
            ValueError, "Unresolved"
        ):
            self.begin()

    def test_interrupted_transaction_detected(self):
        self.begin()
        self.journal.advance("BUNDLE_CREATED")

        reopened = TransactionJournal(self.path)

        with self.assertRaisesRegex(
            ValueError, "Unresolved"
        ):
            reopened.assert_clear()

        self.assertEqual(
            reopened.pending()["stage"],
            "BUNDLE_CREATED"
        )

    def test_invalid_stage_rejected(self):
        self.begin()

        with self.assertRaises(ValueError):
            self.journal.advance("INVALID")

    def test_skipped_stage_rejected(self):
        self.begin()

        with self.assertRaises(ValueError):
            self.journal.advance("TRACKING_UPDATED")

    def test_failure_preserves_stage(self):
        self.begin()
        self.journal.advance("BUNDLE_CREATED")

        self.journal.failure("Simulated failure")

        record = self.journal.pending()

        self.assertEqual(
            record["stage"], "BUNDLE_CREATED"
        )

        self.assertEqual(
            record["error"], "Simulated failure"
        )

    def test_unverified_completion_refused(self):
        self.begin()

        with self.assertRaises(ValueError):
            self.journal.complete()

    def test_failed_completion_refused(self):
        self.begin()

        for stage in STAGES[1:-1]:
            self.journal.advance(stage)

        self.journal.failure("Verification failed")

        with self.assertRaises(ValueError):
            self.journal.complete()

    def test_successful_transaction_archived(self):
        self.begin()

        for stage in STAGES[1:-1]:
            self.journal.advance(stage)

        archive = self.journal.complete()

        self.assertTrue(archive.is_file())
        self.assertIsNone(self.journal.pending())

        record = json.loads(archive.read_text())

        self.assertEqual(record["stage"], "COMPLETE")

        self.journal.assert_clear()

    def test_private_journal_permissions(self):
        self.begin()

        self.assertEqual(
            self.journal.active.stat().st_mode & 0o777,
            0o600
        )

    def test_unsafe_directory_rejected(self):
        self.path.chmod(0o755)

        with self.assertRaises(ValueError):
            TransactionJournal(self.path)


if __name__ == "__main__":
    unittest.main(verbosity=2)
