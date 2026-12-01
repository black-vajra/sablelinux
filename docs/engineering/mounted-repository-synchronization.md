# Mounted Repository Synchronization

Established: 2026-12-01
Utility version: 0.1.0
Status: Initial implementation; validation pending

## Purpose

Maintain synchronized Git checkouts across the canonical
Z890 SableLinux installation and the Z890 Kubuntu
installation known as pots.

The inactive operating system is mounted at /mnt/one.

Canonical release authority remains Z890 SableLinux.

## Supported Directions

Running SableLinux:

    Source:
        /home/sable/sablelinux

    Destination:
        /mnt/one/home/pepper/sablelinux

    Destination UID:GID:
        1000:1000

Running Kubuntu (pots):

    Source:
        /home/pepper/sablelinux

    Destination:
        /mnt/one/home/sable/sablelinux

    Destination UID:GID:
        1001:1002

## Engineering Findings

Unprivileged findmnt path resolution failed when the
mounted destination repository was protected by private
home-directory permissions.

Privileged findmnt successfully resolved the destination.

Executing Git through sudo with a numeric UID failed on
SableLinux because UID 1000 was absent from its local
account database.

The available BusyBox setpriv implementation did not
provide util-linux UID/GID switching options.

Python numeric privilege switching was subsequently
validated on canonical Z890 SableLinux.

The verification demonstrated:

    UID: 1000
    GID: 1000
    Supplementary groups: []
    Successful mounted Kubuntu Git repository access.

## Numeric Privilege Switching

The synchronization utility uses Python:

    os.setgroups([])
    os.setgid(destination_gid)
    os.setuid(destination_uid)

Git executes after privileges have been dropped.

The destination user's mounted home directory is assigned
to HOME before executing Git.

No temporary local user account is required.

No sudoers modification is required.

No mounted home-directory permission relaxation is required.

## Synchronization Policy

The source commit must already be published to GitHub.

The utility must:

- Verify running host and user identity.
- Verify source and destination repository identity.
- Verify branch and remote configuration.
- Fetch and verify the published source checkpoint.
- Verify destination mount and numeric ownership.
- Refuse staged or unstaged tracked modifications.
- Preserve unrelated untracked files.
- Refuse incoming conflicts with untracked files.
- Refuse divergent history.
- Transfer committed Git objects through a temporary bundle.
- Verify bundle integrity.
- Perform a fast-forward-only update.
- Update the verified destination tracking reference.
- Verify final commit identity and filesystem ownership.
- Remove the temporary transfer bundle.

Do not use recursive ownership changes to repair a
failed synchronization.

Investigate failures before attempting recovery.

## Invocation

On either supported operating system:

    ~/.local/bin/sable-git-sync

No root shell is required for invocation.

The utility requests elevated privileges only where
mounted-filesystem access or numeric identity switching
requires them.

## Release Boundary

This is a private development administration utility.

It is not a general SableLinux runtime requirement and
must not be automatically included in public ISO images.

Repository synchronization does not transfer installed
desktop configurations, credentials, uncommitted source
changes or release artifacts.

## Validation

Python numeric identity switching has been validated
from canonical SableLinux to mounted Kubuntu.

Complete utility validation in both synchronization
directions remains required.

Record successful synchronization commits and any
limitations in the engineering journal.
