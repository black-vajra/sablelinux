import os
import sys
import tempfile
import unittest

from pathlib import Path

WORK = Path(__file__).resolve().parents[1]

sys.path.insert(0, str(WORK / "candidate"))

from sync_filesystem import (
    validate_config_file,
    validate_incoming_filesystem,
    local_inspector
)


class FilesystemTests(unittest.TestCase):

    def setUp(self):

        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)

        self.root = Path(self.temp.name)
        self.inspect = local_inspector(self.root)

    def validate(self, incoming, tracked=None):

        validate_incoming_filesystem(
            incoming,
            tracked or set(),
            self.inspect
        )

    def test_absent_path_accepted(self):

        self.validate({b"new.txt"})

    def test_existing_parent_directory_accepted(self):

        (self.root / "docs").mkdir()

        self.validate({b"docs/new.txt"})

    def test_empty_directory_collision(self):

        (self.root / "new.txt").mkdir()

        with self.assertRaisesRegex(
            ValueError, "Incoming path already exists"
        ):
            self.validate({b"new.txt"})

    def test_symlink_collision(self):

        (self.root / "new.txt").symlink_to(
            "/nonexistent"
        )

        with self.assertRaises(ValueError):
            self.validate({b"new.txt"})

    def test_symlink_parent_refused(self):

        (self.root / "docs").symlink_to("/tmp")

        with self.assertRaisesRegex(
            ValueError, "Incoming parent"
        ):
            self.validate({b"docs/new.txt"})

    def test_existing_untracked_file_refused(self):

        (self.root / "new.txt").write_text("Preserve")

        with self.assertRaises(ValueError):
            self.validate({b"new.txt"})

    def test_existing_tracked_file_accepted(self):

        (self.root / "README.md").write_text("Baseline")

        self.validate(
            {b"README.md"},
            {b"README.md"}
        )

    def test_tracked_file_replaced_by_directory(self):

        (self.root / "README.md").mkdir()

        with self.assertRaises(ValueError):
            self.validate(
                {b"README.md"},
                {b"README.md"}
            )

    def test_unsafe_path_refused(self):

        with self.assertRaises(ValueError):
            self.validate({b"../outside"})

    def test_secure_configuration_accepted(self):

        path = self.root / "config.json"

        path.write_text("{}")
        path.chmod(0o600)

        validate_config_file(path, os.getuid())

    def test_group_writable_configuration_refused(self):

        path = self.root / "config.json"

        path.write_text("{}")
        path.chmod(0o660)

        with self.assertRaises(ValueError):
            validate_config_file(path, os.getuid())

    def test_wrong_configuration_owner_refused(self):

        path = self.root / "config.json"

        path.write_text("{}")
        path.chmod(0o600)

        with self.assertRaises(ValueError):
            validate_config_file(path, os.getuid() + 1)

    def test_configuration_symlink_refused(self):

        target = self.root / "original.json"
        target.write_text("{}")

        path = self.root / "config.json"
        path.symlink_to(target)

        with self.assertRaises(ValueError):
            validate_config_file(path, os.getuid())

    def test_configuration_hardlink_refused(self):

        path = self.root / "config.json"
        path.write_text("{}")
        path.chmod(0o600)

        os.link(path, self.root / "second.json")

        with self.assertRaises(ValueError):
            validate_config_file(path, os.getuid())


if __name__ == "__main__":
    unittest.main(verbosity=2)
