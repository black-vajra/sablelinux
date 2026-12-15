# Platform security engineering candidates

Date: 2026-12-15

Discovered during Local Inference Engineering
sandbox commissioning on canonical Z890 SableLinux.

## BLFS-SEC-DEVICE-001

Status: proposed, not implemented.

Review physical GPU compute and render device access.

Current observations:

- /dev/kfd mode 0666.
- DRM render device nodes mode 0666.
- KVM device mode 0660.

Evaluate least-privilege device access while preserving
desktop functionality and native ROCm inference.

## BLFS-SEC-QEMU-001

Status: proposed, not implemented.

QEMU 9.2.3 lacks built-in seccomp sandbox support.
libseccomp development files were not found.

Evaluate dependency introduction and reproducible
QEMU compilation with seccomp integration.

## BLFS-SEC-SYSTEMD-001

Status: proposed, not implemented.

systemd 257.8 reports compilation without seccomp.

Evaluate optional security capabilities and validate
their effects on existing system services.

## BLFS-KERNEL-ACCT-001

Status: proposed, not implemented.

Cgroup v2 CPU and PID controllers are available.
Memory controller was not listed.
Pressure stall information was not obtained.

Recover authoritative running kernel configuration.
Evaluate relevant resource accounting options.

## Existing validated capability

A temporary restricted systemd service successfully
initialized KVM while denying access to selected
host home directories, research storage and
physical GPU device nodes.

Separate mount and network namespaces, empty
capability sets and NoNewPrivileges were verified.

This establishes useful existing confinement
capabilities without requiring immediate rebuilding.

Complete guest isolation remains unvalidated.

## Integration policy

Evaluate these candidates for a coordinated future
SableLinux platform update.

Do not alter production device permissions, rebuild
system components or modify kernel configuration
without separate review and validation.

Development evidence is maintained on:

dev/local-inference-engineering
