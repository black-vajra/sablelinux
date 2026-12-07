import sys
import unittest

from pathlib import Path

sys.path.insert(
    0,
    str(Path(__file__).resolve().parents[1] / "candidate")
)

from sync_recovery import classify_recovery


class RecoveryTests(unittest.TestCase):

    def setUp(self):
        self.base = "a" * 40
        self.target = "b" * 40
        self.other = "c" * 40

        self.record = {
            "base": self.base,
            "target": self.target
        }

    def classify(self, head, tracking):
        return classify_recovery(
            self.record, head, tracking
        )

    def test_original_references(self):
        self.assertEqual(
            self.classify(self.base, self.base),
            "REFERENCES_UNCHANGED"
        )

    def test_tracking_pending(self):
        self.assertEqual(
            self.classify(self.target, self.base),
            "TRACKING_UPDATE_PENDING"
        )

    def test_final_verification_required(self):
        self.assertEqual(
            self.classify(self.target, self.target),
            "FINAL_VERIFICATION_REQUIRED"
        )

    def test_unexpected_head(self):
        self.assertEqual(
            self.classify(self.other, self.base),
            "UNEXPECTED_REPOSITORY_STATE"
        )

    def test_unexpected_tracking(self):
        self.assertEqual(
            self.classify(self.target, self.other),
            "UNEXPECTED_REPOSITORY_STATE"
        )

    def test_reversed_reference_state(self):
        self.assertEqual(
            self.classify(self.base, self.target),
            "UNEXPECTED_REPOSITORY_STATE"
        )

    def test_invalid_transaction(self):
        self.record["target"] = self.base

        with self.assertRaises(ValueError):
            self.classify(self.base, self.base)


if __name__ == "__main__":
    unittest.main(verbosity=2)
