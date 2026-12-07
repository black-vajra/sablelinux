import os
import subprocess
import sys
import tempfile
import unittest

from pathlib import Path

CANDIDATE = (
    Path(__file__).resolve().parents[1] / "candidate"
)

sys.path.insert(0, str(CANDIDATE))

from sync_lock import exclusive_lock


class LockTests(unittest.TestCase):

    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.directory = Path(self.temp.name) / "locks"

    def child_attempt(self):
        code = """
import sys
sys.path.insert(0, sys.argv[1])
from sync_lock import exclusive_lock

try:
    with exclusive_lock(sys.argv[2]):
        print("ACQUIRED")
except ValueError as exc:
    print(str(exc))
    sys.exit(1)
"""

        return subprocess.run(
            [
                sys.executable, "-c", code,
                str(CANDIDATE),
                str(self.directory)
            ],
            capture_output=True,
            text=True
        )

    def test_initial_acquisition(self):
        with exclusive_lock(self.directory):
            self.assertTrue(
                (self.directory / "sable-git-sync.lock").is_file()
            )

    def test_concurrent_process_rejected(self):
        with exclusive_lock(self.directory):
            result = self.child_attempt()

            self.assertEqual(result.returncode, 1)
            self.assertIn(
                "Another synchronization process is active",
                result.stdout
            )

    def test_reacquisition_after_release(self):
        with exclusive_lock(self.directory):
            pass

        result = self.child_attempt()

        self.assertEqual(result.returncode, 0)
        self.assertIn("ACQUIRED", result.stdout)

    def test_release_after_exception(self):
        with self.assertRaises(RuntimeError):
            with exclusive_lock(self.directory):
                raise RuntimeError("Simulated failure")

        self.assertEqual(self.child_attempt().returncode, 0)

    def test_unsafe_directory_permissions(self):
        self.directory.mkdir(mode=0o755)
        self.directory.chmod(0o755)

        with self.assertRaises(ValueError):
            with exclusive_lock(self.directory):
                pass

    def test_symlink_directory_rejected(self):
        target = Path(self.temp.name) / "target"
        target.mkdir(mode=0o700)

        self.directory.symlink_to(target)

        with self.assertRaises(ValueError):
            with exclusive_lock(self.directory):
                pass

    def test_symlink_lock_rejected(self):
        self.directory.mkdir(mode=0o700)

        target = Path(self.temp.name) / "target"
        target.write_text("preserve")

        (self.directory / "sable-git-sync.lock").symlink_to(target)

        with self.assertRaises(OSError):
            with exclusive_lock(self.directory):
                pass

        self.assertEqual(target.read_text(), "preserve")

    def test_unsafe_lock_permissions(self):
        self.directory.mkdir(mode=0o700)

        path = self.directory / "sable-git-sync.lock"
        path.touch()
        path.chmod(0o644)

        with self.assertRaises(ValueError):
            with exclusive_lock(self.directory):
                pass


if __name__ == "__main__":
    unittest.main(verbosity=2)
