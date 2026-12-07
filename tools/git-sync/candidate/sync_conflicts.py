#!/usr/bin/env python3

"""Working-tree, ancestry and incoming-path protection."""

import subprocess


def require(condition, message):
    if not condition:
        raise ValueError(message)


def nul_paths(output):
    require(
        isinstance(output, bytes),
        "Expected binary Git output"
    )

    if output:
        require(
            output.endswith(b"\0"),
            "Invalid NUL-delimited Git output"
        )

    return set(filter(None, output.split(b"\0")))


def git_bytes(path, *args):
    return subprocess.check_output([
        "git",
        "--no-optional-locks",
        "-c", "core.fsmonitor=false",
        "-C", str(path),
        *args
    ])


def tracked_changes(git):
    return nul_paths(
        git(
            "diff", "--name-only", "-z",
            "--no-ext-diff", "--"
        )
    ) | nul_paths(
        git(
            "diff", "--cached", "--name-only", "-z",
            "--no-ext-diff", "--"
        )
    )


def protected_paths(git):
    # Without exclude-standard, this includes ignored files.
    return nul_paths(
        git("ls-files", "--others", "-z")
    )


def incoming_paths(git, base, target):
    return nul_paths(
        git(
            "diff", "--name-only", "-z",
            "--no-renames", base, target, "--"
        )
    )


def overlaps(first, second):
    return (
        first == second
        or first.startswith(second + b"/")
        or second.startswith(first + b"/")
    )


def find_conflicts(protected, incoming):
    conflicts = set()

    for existing in protected:
        for proposed in incoming:
            if overlaps(existing, proposed):
                conflicts.add((existing, proposed))

    return conflicts


def validate_clean(git, label):
    changes = tracked_changes(git)

    require(
        not changes,
        f"{label}: tracked working-tree changes present"
    )


def validate_conflicts(protected, incoming):
    conflicts = find_conflicts(protected, incoming)

    if conflicts:
        details = "\n".join(
            f"Existing: {existing!r}; Incoming: {proposed!r}"
            for existing, proposed in sorted(conflicts)
        )

        raise ValueError(
            f"Incoming path conflicts detected:\n{details}"
        )


def validate_ancestry(path, base, target):
    result = subprocess.run([
        "git", "-C", str(path),
        "merge-base", "--is-ancestor",
        base, target
    ], capture_output=True)

    require(
        result.returncode == 0,
        "Destination ancestry not established"
    )
