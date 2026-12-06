# Shared Encrypted Research Storage

Established: 2026-12-06
Engineering checkpoint: Z890-MIG-004

## Purpose

Provide operating-system-independent scientific research storage
for the dual-boot Z890 workstation while preserving independent
native operating environments.

SableLinux remains the sole canonical distribution build and
release authority.

Kubuntu Pots remains a supported research and development
environment.

Only one Z890 operating system runs at any given time.

## Storage architecture

A dedicated LUKS2-encrypted ext4 volume provides shared research
storage at /srv/research.

Scientific databases, archives, acquisition checkpoints and
analysis state are intended to reside on this shared volume.

Native runtimes and Git working trees remain independent on
each operating system.

Radio astronomy acquisition remains assigned to the independent
Pavilion system. Transaction-consistent replicas are intended
to reside on the shared research volume.

Replication does not transfer acquisition authority.

## Directory layout

    /srv/research/
        data/
            rubin/
            euclid/
            cisi/
        replicas/
            radio-astronomy/
        backups/
            sablelinux/
            kubuntu-pots/
            sable-hp/
        engineering/
            manifests/
            logs/
            checkpoints/
        staging/

Backups stored on this volume are not independent recovery
copies of data residing on the same physical device.

## Encryption and configuration

The volume uses LUKS2 with cryptsetup defaults and an ext4
filesystem with one percent reserved blocks.

Unlocking requires an interactive passphrase.

Host-specific storage identifiers are maintained outside Git:

    /etc/sablelinux/research-storage.conf

The configuration must be owned by root:root with mode 0644.

A portable template is provided at:

    configs/research/research-storage.conf.example

The configuration parser treats the file as data rather than
executing it as shell code.

Never store encryption passphrases in this configuration.

## Access policy

A dedicated research group uses numerical GID 3000.

Existing user identities are preserved.

The mounted filesystem root is owned by root:research with
mode 2770 and default ACLs granting group access.

Shared directories inherit the research group.

Applications creating restrictive file permissions require
individual compatibility validation.

The underlying unmounted directory is owned by root:root
with mode 000 to prevent accidental unprivileged writes
to the operating system root filesystem.

Privileged processes can bypass this protection. Research
services must verify the expected mounted filesystem identity
before starting.

## Operation

From the SableLinux repository:

    tools/maintenance/research-open.sh

To release the volume:

    tools/maintenance/research-close.sh

Both utilities use a shared configuration parser.

The closure utility does not force or lazily unmount filesystems.

Stop scientific applications and acquisition services before
closing the volume.

Do not switch operating systems through hibernation while the
shared filesystem remains active.

## Systemd integration

The inspected SableLinux systemd 257.8 build lacks native
LIBCRYPTSETUP integration.

Standalone cryptsetup is operational.

No systemd rebuild or boot configuration modification is
required for the current interactive mounting approach.

Native systemd encryption integration may be evaluated as
a separate distribution engineering objective.

## Validation

Verified on canonical Z890 SableLinux:

- LUKS2 initialization and interactive unlocking.
- ext4 creation and filesystem identity verification.
- Unprivileged file creation, reading and modification.
- Shared group ownership and ACL inheritance.
- Normal filesystem unmount and encryption closure.
- Repeated open and close invocation.
- Protection of the underlying unmounted directory.
- Reopening over the protected directory.
- Configuration-driven operational regression testing.
- Valid configuration acceptance.
- Rejection of invalid UUIDs, duplicate keys, unknown keys,
  invalid mapper names, unexpected mountpoints, insecure
  configuration modes and symbolic-link configurations.

Configuration fixture tests used a temporary adapted parser
to permit unprivileged testing.

Production ownership enforcement and all exceptional storage
failure paths have not been independently tested.

## Outstanding requirements

- Native Kubuntu installation and cross-OS access validation.
- Application-specific database permission compatibility.
- Scientific repository synchronization.
- Transaction-consistent scientific data migration.
- Acquisition and analysis checkpoint coordination.
- Pavilion replication and tested authority transfer.
- Encrypted independent versioned backups.
- Secure off-device LUKS header backup.
- Recovery and restoration testing.
- Scientific service mount guards and shutdown coordination.
- Verification that research data and host-specific configuration
  are excluded from distribution release artifacts.

No scientific data migration or acquisition authority transfer
has been completed at this checkpoint.

This infrastructure work does not close any distribution
ISO release acceptance gate.
