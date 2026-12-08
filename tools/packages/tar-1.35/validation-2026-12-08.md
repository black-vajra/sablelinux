# Native Z890 validation — 2026-12-08

- Host: SableLinux
- Kernel: 6.16.1-sable-portable-test1
- GCC: 15.2.0
- GNU Make: 4.4.1
- GNU Binutils: 2.45
- GNU tar: 1.35
- libacl: 2.4.0

## Results

- C1/C1A: Native ACL storage, inheritance, enforcement
  and revocation passed.
- C2: Native libacl compilation and API probe passed.
- C3: Source verified; initial compilation failed due
  to conflicting ACL helper declarations.
- C3A: Compatibility patch applied; compilation passed.
- C4: ACL/XATTR regression passed.
- C4: Upstream suite: 230 passed, 0 failed, 14 skipped.
- C5: Atomic installed executable replacement passed.
- C6: Installed-system regression passed without warnings.

## Original executable SHA256

8cf1fede1249247d8ab9e8630c974ee8591aca6cdf5be92a3f7ed68406e366ab

## Installed executable SHA256

7a010bf78ab06f80b24c6e0c8afc0b20a6feae02939dcb98d119fbc6d95b509e

## Rollback executable

/var/backups/sablelinux/SL-DEV-ACL-001.6i65Bu/tar.original

Original and replacement fingerprints independently verified.

## Limitations

The original reason ACL support was omitted remains unknown.
Fourteen upstream tests were skipped.
Arbitrary cross-user ownership restoration was not validated.
Independent upstream GPG signature verification was not performed.

No kernel changes, ISO regeneration or scientific data changes
were required for the native repair.

The packaged build script requires a fresh end-to-end replay.
Release artifact integration remains pending.
