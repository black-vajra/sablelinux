# Infrastructure Administrative Cheat Sheet

Status: living document; initial verified commands.

## Shared encrypted research storage

On Z890 SableLinux:

    ~/sablelinux/tools/maintenance/research-open.sh

    ~/sablelinux/tools/maintenance/research-close.sh

Inspect the mounted research filesystem:

    findmnt --mountpoint /srv/research

Inspect the mounted secondary operating system:

    findmnt --mountpoint /mnt/one

Inspect storage devices:

    lsblk -f

Inspect available capacity:

    df -h

## Git synchronization v0.2.0

Release candidate; production installation pending.

From ~/sablelinux/tools/git-sync:

    candidate/sable-git-sync-v2 --version

    candidate/sable-git-sync-v2 --list

    candidate/sable-git-sync-v2 --dry-run --all

    candidate/sable-git-sync-v2 --recover-status

Do not execute production write mode until authorized
and validated.

## General Git inspection

    git status --short
    git branch --show-current
    git rev-parse HEAD
    git remote -v

## Pending administrative sections

- Radio Astronomy manual collection and replication
- Rubin/Fink administration
- CISI administration
- Pavilion remote administration
- SSH and WireGuard
- Backup and restoration
- BOINC administration
- Thermal and GPU management
- SableLinux build and release operations

Populate each section with verified commands as the
corresponding operational migration is completed.

## Installed Git synchronization utility v0.2.0

Install or refresh the validated read-only utility:

    ~/sablelinux/tools/git-sync/install.sh

List configured repositories:

    /usr/local/bin/sable-git-sync-v2 --list

Inspect all repository synchronization requirements:

    /usr/local/bin/sable-git-sync-v2 --dry-run --all

Inspect an individual repository:

    /usr/local/bin/sable-git-sync-v2 --dry-run radio

Inspect unresolved local transactions:

    /usr/local/bin/sable-git-sync-v2 --recover-status

Production write mode remains pending validation.
