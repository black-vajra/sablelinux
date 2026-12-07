# Shared SQLite Storage Policy

Established: December 7, 2026 UTC
Validation: Z890-MIG-004A.16 through A.16D

## Purpose

Permit scientific databases to remain accessible from
both Z890 operating systems without maintaining
independent authoritative database copies.

## Numeric identities

- SableLinux: UID 1001, primary GID 1002.
- Kubuntu Pots: UID 1000, primary GID 1000.
- Shared research group: GID 3000.

## Required filesystem permissions

- Shared directories: mode 2770.
- Shared SQLite databases: mode 0660.
- Shared SQLite auxiliary files: mode 0660.
- Shared group ownership: GID 3000.
- Default directory ACL: owner and group rwx,
  other no access.

## Observed failure

SQLite 3.47.0 initially created a database with
mode 0640 despite the directory default ACL.

The initial transaction succeeded, but the resulting
database was not writable by the secondary identity.

Correcting the main database alone was insufficient
because existing WAL and shared-memory files retained
mode 0640.

The secondary identity encountered SQLITE_READONLY.

## Verified resolution

Normalize the main database and existing SQLite
auxiliary files to mode 0660 before shared operation.

After normalization, SQLite automatically recreated
WAL and shared-memory files with mode 0660 and
GID 3000 under both tested numeric identities.

Five committed records were verified after alternating
transactions between UID 1001 and UID 1000.

## Operational requirements

- Verify mounted filesystem identity before access.
- Verify shared group membership.
- Explicitly initialize new database permissions.
- Validate existing database and auxiliary permissions.
- Perform administrative permission corrections only
  while database users are stopped.
- Never delete WAL files as a permission workaround.
- Preserve transaction state during backup.
- Fail closed if required permissions are absent.
- Do not recursively normalize unrelated files.

## Validation scope

Disposable SQLite database on the actual encrypted
shared research filesystem.

Alternating transactions under simulated numeric
identities passed using the SableLinux SQLite runtime.

Native Kubuntu runtime validation, application-level
validation, crash recovery and concurrent connection
testing remain outstanding.
