#!/usr/bin/env python3

"""Conservative Git working-tree safety checks."""

from sync_conflicts import nul_paths, require


def validate_index(git, label):

    entries = nul_paths(
        git("ls-files", "-v", "-z")
    )

    for entry in entries:

        require(
            len(entry) >= 3 and entry[1:2] == b" ",
            f"{label}: Invalid index entry"
        )

        flag = entry[:1]

        require(
            flag != b"S",
            f"{label}: Skip-worktree index flag detected"
        )

        require(
            not flag.islower(),
            f"{label}: Assume-unchanged index flag detected"
        )

    require(
        not git("ls-files", "--unmerged", "-z"),
        f"{label}: Unmerged index entries detected"
    )


def validate_operations(git, exists, label):

    for marker in (
        "MERGE_HEAD",
        "CHERRY_PICK_HEAD",
        "REVERT_HEAD",
        "REBASE_HEAD",
        "rebase-apply",
        "rebase-merge",
        "sequencer",
        "BISECT_LOG",
        "index.lock"
    ):

        path = git(
            "rev-parse", "--git-path", marker
        ).decode().strip()

        require(
            not exists(path),
            f"{label}: Active Git operation: {marker}"
        )


def validate_safety(git, exists, label):

    validate_index(git, label)
    validate_operations(git, exists, label)
