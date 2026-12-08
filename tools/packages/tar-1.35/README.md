# GNU tar 1.35 — SableLinux ACL-enabled build

Engineering reference: SL-DEV-ACL-001.

## Source

https://ftp.gnu.org/gnu/tar/tar-1.35.tar.xz

The expected upstream SHA256 is recorded in SHA256SUMS.source.

## Compatibility

GNU tar 1.35 contains private ACL helper names that conflict
with declarations exposed by libacl 2.4.0.

The retained compatibility patch renames three private helpers
and their references without changing their implementation.

Upstream correction reference:
08c3fc2e9337094aff01a511170fd35fdb8f1ee3

The retained patch is a locally reproduced backport.

## Build prerequisites

- GCC
- GNU Make
- GNU Binutils
- libacl runtime and development headers
- pkg-config
- Git
- Python 3
- getfacl and setfacl
- Native filesystem supporting ACLs and extended attributes

## Build and validate

Run as an unprivileged user:

    bash tools/packages/tar-1.35/build.sh \
        /path/to/tar-1.35.tar.xz \
        "$HOME/build-work/tar"

The script verifies source integrity, applies the compatibility
patch, builds the candidate, verifies libacl linkage, executes
the ACL/XATTR regression and runs the upstream test suite.

It does not install or replace system executables.

## Installed-system regression

    bash tools/packages/tar-1.35/test-tar-acl.sh /usr/bin/tar

## Release integration

Future canonical staging roots must include an ACL-enabled tar.
The regression script must pass before release acceptance.

Live-media and ISO integration remain outstanding.
Bit-for-bit build reproducibility has not been established.
