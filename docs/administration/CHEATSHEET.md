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

## Z890 protected Kubuntu inspection

Open the inactive Kubuntu encrypted partition read-only:

    sudo cryptsetup open --readonly /dev/disk/by-id/nvme-eui.6479a7a390c00005-part3 pots_verify
    sudo mount -t ext4 -o ro,noload /dev/mapper/pots_verify /mnt/one

Verify protection:

    findmnt --mountpoint /mnt/one
    sudo blockdev --getro /dev/mapper/pots_verify

Expected block-device result: 1.

Inspect repository synchronization requirements:

    /usr/local/bin/sable-git-sync-v2 --dry-run --all

Inspect unresolved transactions:

    /usr/local/bin/sable-git-sync-v2 --recover-status

Close the inactive Kubuntu filesystem:

    sudo umount /mnt/one
    sudo cryptsetup close pots_verify

## Pavilion Radio Astronomy repository verification

Run on sable-hp:

    cd ~/radio-live
    git status --short
    git fetch origin
    git rev-parse HEAD
    git rev-parse origin/main
    git rev-list --left-right --count HEAD...origin/main

Expected divergence for synchronized commits: 0 0.

This procedure does not update the working tree or
modify scientific databases and acquisition services.

## Shared scientific SQLite inspection

Inspect database and auxiliary file permissions:

    stat -c '%A %a %u:%g %n' /path/to/database.sqlite3
    ls -ln /path/to/database.sqlite3*

Inspect containing directory ACL:

    getfacl -p /path/to/database-directory

Read-only preliminary database integrity check:

    sqlite3 -readonly /path/to/database.sqlite3 'PRAGMA quick_check;'

Shared database policy requires GID 3000 and mode 0660.

Read-only SQLite connections may still create or modify
shared-memory auxiliary files on writable storage.

Never remove WAL files to resolve permission errors.
See docs/engineering/shared-sqlite-policy.md.

## Scientific Python runtime reconstruction

From the canonical SableLinux repository:

    tools/python-runtime/reconstruct.sh \
        tools/python-runtime/profiles/rubin-live \
        "$HOME/rubin-live/wheelhouse" \
        "$HOME/rubin-live-reconstructed"

Verify running glibc:

    getconf GNU_LIBC_VERSION

Inspect Python binary compatibility tags:

    python3 -m pip debug --verbose

Verify operational Rubin dependencies:

    ~/rubin-live/venv/bin/python -m pip check

Verify preserved wheelhouse:

    (cd ~/rubin-live/wheelhouse && sha256sum -c SHA256SUMS)

## Shared research storage startup verification

From the canonical SableLinux repository:

    tools/maintenance/research-storage-guard.sh \
        /srv/research/data/rubin/live

Validate a native directory mapping:

    tools/maintenance/research-storage-guard.sh \
        "$HOME/rubin-live/cumulative"

Inspect research mount identity and options:

    findmnt -o TARGET,SOURCE,UUID,OPTIONS \
        --mountpoint /srv/research

The guard rejects missing, ambiguous, incorrect
and read-only research mounts.

See docs/engineering/shared-storage-safeguards.md.
