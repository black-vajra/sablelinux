# Sable Git Sync v0.2.0

Status: validated release candidate; production deployment pending.

## Purpose

Synchronize committed, published Git revisions between the
two operating systems on Z890 without replacing local
scientific databases or unrelated untracked files.

## Validation

- 78 automated regression tests across eight suites.
- Integrated cross-UID Git bundle transaction.
- Persistent transaction journaling.
- Interrupted transaction detection.
- Read-only recovery inspection.
- Production preflight across four repository pairs.

## Repository selectors

- sablelinux
- rubin
- radio
- cisi

## Validated inspection commands

    candidate/sable-git-sync-v2 --version
    candidate/sable-git-sync-v2 --list
    candidate/sable-git-sync-v2 --recover-status
    candidate/sable-git-sync-v2 --dry-run --all

## Operational restrictions

Production write-mode deployment requires separate approval.

Do not synchronize repositories while independent Git
operations are underway.

Do not automatically remove unresolved transaction journals.

Git synchronization does not replicate scientific databases,
archives, acquisition checkpoints, or runtime environments.

## Outstanding validation

- Trusted installation packaging.
- Production writable synchronization.
- Reverse-direction synchronization.
- Cross-boot unresolved transaction handling.
- Documented recovery procedures.

The original transfer fixture and bundle integration tests
require disposable fixture preparation before execution
outside the original development workspace.

## Cross-boot transaction protection

Synchronization refuses to proceed when an unresolved
transaction journal exists on the mounted secondary OS.

Eight additional regression tests validate absent,
completed, active, malformed and unsafe journal states.

Total automated regression coverage: 86 tests.

The production preflight also correctly refused an
uncommitted modification to the synchronization utility
in its own canonical source repository.

## Reproducible installation

Run as the ordinary administrative user:

    ~/sablelinux/tools/git-sync/install.sh

Installed command:

    /usr/local/bin/sable-git-sync-v2

Installed modules:

    /usr/local/lib/sable-git-sync-v0.2.0/

The installer verifies the package manifest, establishes
root-owned modules and configuration, and validates the
installed command interface.

The installed launcher currently permits inspection and
dry-run operations only.

Production writable validation remains pending.
