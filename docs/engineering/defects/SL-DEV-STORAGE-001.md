# SL-DEV-STORAGE-001

## Research storage opening script accepts read-only mount

- Registered: 2026-12-08
- Status: OPEN
- Category: Storage administration
- Discovery environment: Z890, Kubuntu pots
- Component: tools/maintenance/research-open.sh
- Source commit: 670138746073b8918a2c66fd9f1f8b13521e70fd
- Source SHA256: 28eb366b8a77e0ce4689f62a6c44faf98a672b43d6c6e8cc6b1eed445dd1aaad
- Evidence: Source inspection during shared-storage migration

## Observed defect

The existing-mount branch verifies the mounted filesystem UUID
but does not verify that the mount is writable before reporting
successful completion.

Consequently, an already-mounted read-only research filesystem
can satisfy the opening script's existing-mount checks.

This finding is based on source inspection. A dedicated runtime
reproduction of this branch remains outstanding.

## Expected behavior

The opening script must not report successful operational
readiness unless the expected filesystem is mounted read-write.

An existing read-only mount must produce a clear diagnostic
and a nonzero exit status.

The script must not silently remount a deliberately read-only
filesystem.

## Existing mitigation

The separate research-storage-guard.sh checks writable mount
state before permitting guarded application operations.

This mitigation does not eliminate the opening script defect.

## Required remediation

Implement and validate the correction on the canonical Z890
SableLinux installation.

## Regression requirements

- Correct filesystem mounted read-write: success.
- Correct filesystem mounted read-only: failure.
- Incorrect filesystem UUID: failure.
- Unexpected mount configuration: failure.
- No automatic read-only to read-write remount.
- No regression in normal encrypted-volume opening.
- No regression in storage guard behavior.

## Closure criteria

Documented implementation, regression evidence, canonical
validation and repository commit.

No implementation changes were made during defect registration.
