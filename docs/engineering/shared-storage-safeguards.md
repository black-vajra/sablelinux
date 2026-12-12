# Shared Research Storage Safeguards

Established December 7, 2026 UTC.

## Mounted-storage startup guard

Implementation:

    tools/maintenance/research-storage-guard.sh

The guard verifies:

- Research mountpoint exists and is mounted.
- Exactly one research mount record exists.
- Filesystem UUID matches the designated research volume.
- Mount is read/write.
- Executing identity belongs to GID 3000.
- Requested path resolves inside research storage.
- Requested object is a directory.
- Requested directory resides on the expected filesystem.
- Executing identity has required directory access.

The guard fails closed on invalid or ambiguous conditions.

## Validation evidence

Z890-MIG-004C.09 through C.10C.

Positive tests:

- Eight shared data directories accepted.
- Three native symbolic directory mappings accepted.

Negative tests:

- Outside storage paths rejected.
- Nonexistent directory rejected.
- Database file rejected as directory argument.
- Missing argument rejected.
- Ambiguous stacked mounts rejected.
- Incorrect filesystem UUID rejected.
- Missing filesystem rejected.
- Read-only filesystem rejected.
- Missing research group membership rejected.

Twenty-two scheduled positive and negative
test cases passed.

Mount failure testing used isolated private mount
namespaces. The host mount remained unaffected.

BusyBox setpriv lacked the required identity-changing
options. Python os.setgroups, os.setgid and os.setuid
were used instead.

Both findmnt --mountpoint and findmnt --target
returned multiple records for stacked mounts.
The guard therefore explicitly rejects ambiguity.

Independent read-only testing used a read-only
bind mount moved into the namespace-local mountpoint.
The underlying filesystem superblock was not
remounted read-only.

## Shared atomic file replacement

Validation: Z890-MIG-004C.08.

Default temporary-file creation produced mode 0600,
preventing access by the other operating system identity.

Ordinary new files created with Path.write_text
inherited mode 0660 in the tested shared directories.

Four alternating atomic replacements passed under
UID 1001 and UID 1000 with shared GID 3000.

Required pattern for shared atomic output:

1. Verify mounted storage.
2. Create temporary file in the destination directory.
3. Write complete replacement content.
4. Flush userspace buffers.
5. Explicitly set file mode 0660 using fchmod.
6. Synchronize file contents using fsync.
7. Atomically replace the destination using os.replace.
8. Synchronize the destination directory using fsync.
9. Clean up temporary files following failures.

Private credentials must not use shared file permissions.

Do not symlink individual files that applications
replace atomically. Use explicit shared paths or
directory-level mappings instead.

This pattern was validated experimentally.
A reusable application implementation remains pending.

## Operational integration requirements

Scientific service launchers must verify storage
before invoking applications that consume shared data.

Directory mappings must be validated before use.

New SQLite databases and auxiliary files require
the separately documented shared SQLite policy.

Services must be stopped before closing the
encrypted research volume.

## Validation limitations

The guard provides startup verification rather than
continuous runtime enforcement.

Validation used the native SableLinux runtime and
simulated numeric identities.

Native Kubuntu validation remains pending.

Crash recovery, concurrent replacement behavior
and sudden power-loss durability have not been tested.

The guard is currently specific to the designated
Z890 research filesystem.

## 2026-12-12 — Read-only mount protection

Reference: SL-DEV-STORAGE-001 / AN.23-E.18Q-R3.

The research storage guard explicitly rejects read-only
mount options at both the research root and the resolved
requested directory.

Validation on canonical Z890 SableLinux:

- Writable research storage: accepted.
- Nested read-only bind mount: rejected.
- Ambiguous stacked root mount: rejected.
- Unambiguous read-only root mount: rejected.
- Production mount after isolated tests: writable and accepted.

Negative controls used a private mount namespace.
No scientific records or production mounts were modified.

Evidence:
- AN23-E18Q-storage-correction.RE8T5fxN.log
- AN23-E18R2-storage-negative-tests.9eJ8JG4Y.log
- AN23-E18R3-storage-root-test.xi8mHUis.log

Earlier harness failures involved unavailable runuser
and an overly restrictive rejection-message assertion.
Neither demonstrated acceptance of unsafe storage.

Limitation: mount-option validation does not guarantee
successful future writes, available capacity or device health.
