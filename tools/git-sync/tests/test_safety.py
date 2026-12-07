import os
import subprocess
import sys
import tempfile
import unittest

from pathlib import Path

WORK = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(WORK / "candidate"))

from sync_conflicts import git_bytes
from sync_safety import validate_safety


class SafetyTests(unittest.TestCase):

    def setUp(self):

        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)

        self.repo = Path(self.temp.name)

        subprocess.run(
            [
                "git", "init", "-q",
                "--initial-branch=main",
                str(self.repo)
            ],
            check=True
        )

        self.git("config", "user.name", "SableLinux Test")
        self.git("config", "user.email", "test@example.invalid")
        self.git("config", "commit.gpgsign", "false")

        (self.repo / "README.md").write_text("Baseline\n")

        self.git("add", "README.md")
        self.git("commit", "-qm", "Baseline")

    def git(self, *args):
        return git_bytes(self.repo, *args)

    def exists(self, path):
        return os.path.lexists(self.repo / path)

    def validate(self):
        validate_safety(
            self.git, self.exists, "Fixture"
        )

    def test_clean_repository(self):
        self.validate()

    def test_assume_unchanged_refused(self):

        self.git(
            "update-index",
            "--assume-unchanged",
            "README.md"
        )

        with self.assertRaisesRegex(
            ValueError, "Assume-unchanged"
        ):
            self.validate()

    def test_skip_worktree_refused(self):

        self.git(
            "update-index",
            "--skip-worktree",
            "README.md"
        )

        with self.assertRaisesRegex(
            ValueError, "Skip-worktree"
        ):
            self.validate()

    def test_merge_operation_refused(self):

        (self.repo / ".git/MERGE_HEAD").write_text(
            "a" * 40 + "\n"
        )

        with self.assertRaisesRegex(
            ValueError, "MERGE_HEAD"
        ):
            self.validate()

    def test_rebase_operation_refused(self):

        (self.repo / ".git/rebase-merge").mkdir()

        with self.assertRaisesRegex(
            ValueError, "rebase-merge"
        ):
            self.validate()

    def test_index_lock_refused(self):

        (self.repo / ".git/index.lock").touch()

        with self.assertRaisesRegex(
            ValueError, "index.lock"
        ):
            self.validate()

    def test_cherry_pick_refused(self):

        (self.repo / ".git/CHERRY_PICK_HEAD").write_text(
            "a" * 40 + "\n"
        )

        with self.assertRaisesRegex(
            ValueError, "CHERRY_PICK_HEAD"
        ):
            self.validate()

    def test_sequencer_refused(self):

        (self.repo / ".git/sequencer").mkdir()

        with self.assertRaisesRegex(
            ValueError, "sequencer"
        ):
            self.validate()


if __name__ == "__main__":
    unittest.main(verbosity=2)
