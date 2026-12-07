import sys
import unittest
from pathlib import Path

sys.path.insert(
    0,
    str(Path(__file__).resolve().parents[1] / "candidate")
)

from sync_conflicts import (
    nul_paths,
    overlaps,
    find_conflicts,
    validate_conflicts
)


class ConflictTests(unittest.TestCase):

    def test_empty_inventory(self):
        self.assertEqual(nul_paths(b""), set())

    def test_normal_filenames(self):
        self.assertEqual(
            nul_paths(b"alpha\0beta\0"),
            {b"alpha", b"beta"}
        )

    def test_newline_filename(self):
        self.assertEqual(
            nul_paths(b"file\nname\0"),
            {b"file\nname"}
        )

    def test_invalid_delimiter(self):
        with self.assertRaises(ValueError):
            nul_paths(b"missing-terminator")

    def test_exact_conflict(self):
        self.assertTrue(overlaps(b"data.db", b"data.db"))

    def test_directory_conflict(self):
        self.assertTrue(
            overlaps(b"data", b"data/catalog.db")
        )

    def test_reverse_directory_conflict(self):
        self.assertTrue(
            overlaps(b"data/catalog.db", b"data")
        )

    def test_unrelated_path(self):
        self.assertFalse(
            overlaps(b"data.db", b"data-old.db")
        )

    def test_unrelated_directory(self):
        self.assertFalse(
            overlaps(b"data/one.db", b"data/two.db")
        )

    def test_conflicting_ignored_database(self):
        with self.assertRaises(ValueError):
            validate_conflicts(
                {b"runtime/catalog.sqlite3"},
                {b"runtime/catalog.sqlite3"}
            )

    def test_preserve_unrelated_files(self):
        self.assertEqual(
            find_conflicts(
                {b"runtime/catalog.sqlite3"},
                {b"docs/README.md"}
            ),
            set()
        )

    def test_multiple_conflicts(self):
        self.assertEqual(
            len(find_conflicts(
                {b"data.db", b"archive/raw.csv"},
                {b"data.db", b"archive"}
            )),
            2
        )


if __name__ == "__main__":
    unittest.main(verbosity=2)
