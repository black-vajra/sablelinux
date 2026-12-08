# SL-DEV-ACL-001 - Archive POSIX ACL preservation

Discovered: 2026-12-08
Status: OPEN
Priority: Release engineering validation
Component: GNU tar / filesystem metadata preservation

## Observed behavior

During a real-world administrative backup operation,
the native SableLinux tar executable reported:

    tar: POSIX ACL support is not available

The archive creation and subsequent comparison
completed successfully despite this warning.

Successful archive creation therefore does not
establish successful POSIX ACL preservation.

## Engineering significance

SableLinux release generation, system backup,
filesystem staging, installer deployment and
restoration procedures may depend upon reliable
preservation of filesystem security metadata.

The scope of the observed limitation is not yet
fully established.

## Required investigation

- Establish installed GNU tar version and provenance.
- Inspect original LFS/BLFS build configuration.
- Determine whether libacl support was available
  when GNU tar was configured and built.
- Inspect linked libraries and compile-time features.
- Determine whether extended attribute preservation
  is functional independently of POSIX ACL support.
- Review other archive and deployment utilities.
- Review release generation for affected operations.
- Evaluate historical artifacts where appropriate.

## Required regression tests

Construct a synthetic filesystem fixture containing:

- Ordinary UNIX ownership and permission modes.
- Named-user POSIX ACL entries.
- Named-group POSIX ACL entries.
- Default directory ACLs.
- Setgid directories.
- Extended attributes.
- File capabilities where supported.
- Symbolic links and hard links.

Validate archive creation, extraction and restoration
against the original fixture.

Verify effective permissions and metadata, not merely
archive exit status or file-content checksums.

## Acceptance criteria

- Root cause established.
- Required metadata preservation policy documented.
- Archive toolchain corrected where necessary.
- Synthetic restoration regression tests pass.
- Relevant release pipeline stages validated.
- Build and validation procedures reproducible.
- Results committed to the SableLinux repository.

## Current disposition

Investigation deferred while independent workload
integration is underway.

No package rebuild or system configuration change
has been authorized by this discovery alone.

Do not assume existing archives preserve POSIX ACLs
without independent verification.


## Discovery environment

```text
Tue Dec  8 03:55:28 PM UTC 2026
6.16.1-sable-portable-test1
/usr/bin/tar
tar (GNU tar) 1.35
Copyright (C) 2023 Free Software Foundation, Inc.
License GPLv3+: GNU GPL version 3 or later <https://gnu.org/licenses/gpl.html>.
This is free software: you are free to change and redistribute it.
There is NO WARRANTY, to the extent permitted by law.

Written by John Gilmore and Jay Fenlason.
8cf1fede1249247d8ab9e8630c974ee8591aca6cdf5be92a3f7ed68406e366ab  /usr/bin/tar
	linux-vdso.so.1 (0x00007fe294e44000)
	libc.so.6 => /usr/lib/libc.so.6 (0x00007fe294bdb000)
	/lib64/ld-linux-x86-64.so.2 (0x00007fe294e46000)
getfacl 2.4.0
setfacl 2.4.0
```

## Native repair — 2026-12-08

Native kernel ACL functionality passed. No kernel modification
was required.

GNU tar 1.35 was rebuilt against libacl 2.4.0 using a
compatibility patch for conflicting private ACL helper names.

Candidate validation: 230 upstream tests passed, zero failed,
14 skipped. Custom ACL/XATTR regression passed.

The corrected executable was atomically installed and the
installed-system regression passed without warnings.

Native installed-system defect: RESOLVED.

Release pipeline integration: OPEN.

Package build procedure, compatibility patch, regression
script and validation evidence are retained under
tools/packages/tar-1.35/.
