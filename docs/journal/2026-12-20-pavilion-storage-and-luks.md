# Pavilion Storage Reconfiguration and Encrypted Root Experiment

Date: 2026-12-20
Validation host: HP Pavilion, sable-hp
Canonical engineering authority: Z890

## Executive outcome

The encrypted-root migration experiment was retired after unsuccessful
physical boot validation, despite successful virtualized encryption tests.

The original SableLinux installation was preserved. The former Kubuntu
partition space was consolidated into a persistent, unencrypted ext4
storage volume accessible over authenticated LAN SSH.

## Encrypted root investigation

The existing SableLinux installation was cloned into a newly created
380 GiB LUKS2 container while preserving the original root partition.

Investigated boot approaches:

- Systemd-based Dracut initramfs
- Shell-based Dracut initramfs
- Dracut without the early microcode archive
- Minimal BusyBox initramfs with encryption support
- Kernel-embedded BusyBox encryption initramfs

The original working Beta 1 kernel was retained as the reference.

Systemd-based Dracut revealed an encryption integration limitation:
the deployed systemd lacked LIBCRYPTSETUP support.

The shell-based Dracut archive reached early diagnostic userspace under
QEMU. Physical boot stalled after EFI initrd loading and PCR measurement.

Removing the early microcode archive did not resolve the physical failure.

A BusyBox candidate derived from the canonical Beta 1 live initramfs
successfully performed LUKS2 authentication, device mapping, ext4 mounting
and switch_root in both direct-kernel and OVMF/GRUB QEMU tests.

Embedding the validated BusyBox archive directly in a separately compiled
kernel also passed both QEMU validation tiers. Physical boot nevertheless
produced a black screen without a visible unlock challenge.

The underlying physical boot failure remains unresolved. No hardware
failure or firmware defect was conclusively established.

## Validation artifacts

Reference kernel SHA256:

    09f9650f3ca6c64b843330797b646eaf826727c8fa978fc514ba5a85b3389a3b

BusyBox LUKS initramfs SHA256:

    b4980ed6d4b4ffcc5221c0f6b5faa443989104721622e47fad96f1a0f5cdd35c

Embedded LUKS kernel SHA256:

    5b8b7dab2ec0943efbe2c09757429b10bb52ad2dc56d9537b4fb518d971baba4

Canonical validation evidence:

- /srv/sablelinux/testing/busybox-luks-eRQW4r/
- /srv/sablelinux/kernel-builds/embedded-luks-lkfqcX/
- validation-HWFjwf/TIER1.log
- validation-HWFjwf/TIER2.log

These are experimental artifacts, not qualified release inputs.

## Final storage configuration

The experimental LUKS root, retired Kubuntu boot partition and
intervening free space were replaced by one contiguous ext4 partition.

| Partition | Size | Function |
|---|---:|---|
| sda1 | 512 MiB | EFI |
| sda2 | 2 GiB | BOOT |
| sda3 | 293.3 GiB | Original SableLinux root |
| sda4 | 658.1 GiB | Shared storage |

Storage label: SABLE_STORAGE
Mount point: /srv/storage
Filesystem: ext4
Observed available capacity: approximately 647 GiB
Persistent mounting: UUID-based fstab entry with nofail

Partition geometry and identities of partitions 1-3 were verified unchanged.
The pre-conversion GPT backup was transferred to Z890.

Storage is intentionally unencrypted following the operator's decision
to retire the encrypted-root experiment.

## Storage access policy

- Root ownership with the private sable group.
- Directory mode 2750.
- Ordinary sable processes have read and traversal access.
- Ordinary writes are denied.
- Privileged writes use password-authenticated sudo.
- A remote sudo -k write test succeeded.
- Sudo credential caching policy was not globally changed.
- Other ordinary users have no directory access.

This protects storage through operating-system permissions, not against
offline physical access or a privileged administrator.

## LAN engineering

Bidirectional direct LAN SSH access was validated.

The Z890 alias sable-hp-lan uses verified host identity, existing public-key
authentication and the physical LAN rather than WireGuard.

Existing SSH authorization was preserved.

Remote unprivileged write denial and authenticated privileged write
operations both passed.

Site-specific addresses, authentication material and storage UUIDs are
excluded from this journal.

## Boot restoration

The original direct-kernel boot procedure was restored.

The Pavilion successfully rebooted through its original SableLinux UEFI
entry and automatically mounted the new storage volume.

The GRUB menu contains a single SableLinux entry.

Retired Linux EFI loaders were archived outside the EFI system partition.
The temporary migration and obsolete Ubuntu firmware entries were removed.

The standard UEFI fallback executable was replaced with a byte-identical
copy of the restored SableLinux loader. The fallback itself has not been
separately boot-tested.

## Final acceptance

| Validation | Result |
|---|---|
| Original SableLinux preservation | PASS |
| Storage partition consolidation | PASS |
| Ext4 filesystem creation | PASS |
| Persistent mount across reboot | PASS |
| Local permission enforcement | PASS |
| Bidirectional LAN SSH | PASS |
| Remote authenticated storage writes | PASS |
| Original UEFI boot | PASS |
| Final firmware entry cleanup | PASS |
| Physical encrypted-root boot | FAIL / RETIRED |

## Engineering lessons

- Prefer extending proven boot architecture over substituting additional
  infrastructure without a demonstrated need.
- Preserve known-working kernel, bootloader and storage configurations
  throughout migrations.
- Virtualized boot success does not establish physical hardware readiness.
- Treat EFI stub messages as observations, not definitive failure causes.
- Establish controlled hardware comparisons before repeated boot attempts.
- Retain the BusyBox encryption candidate and validation evidence for
  future canonical development if encrypted-root support is revisited.

No experimental kernel was promoted into the production installation.
The experimental builders and tests remain candidates for future
reproducible implementation in the canonical release pipeline.
