# First confined SableLinux guest

Date: 2026-12-15

## Verified milestones

- AI-SANDBOX-002F: independent virtual disk and ISO.
- AI-SANDBOX-002L: UEFI and direct boot artifacts.
- AI-SANDBOX-003A: successful live guest boot.
- AI-SANDBOX-003B: guest hardware inspection.
- AI-SANDBOX-003C-R1: installer readiness inspection.
- AI-SANDBOX-003D: independent host verification.

## Guest configuration

Name: lie-dev-001.
Virtualization: QEMU/KVM.
Virtual processors: 6.
Configured RAM: 8 GiB.
Observed RAM: 7.8 GiB.
Observed idle memory use: 174 MiB.
Virtual disk: independent 60 GiB QCOW2.
Console: ttyS0.
Firmware: 64-bit UEFI.

## Verified isolation observations

No physical network adapter.
No external network routes.
No physical GPU devices.
No research storage exposed.
No host filesystem shares observed.

Actual hypervisor file descriptors verified.
System disk and ISO opened read-only.
Independent EFI variable store opened writable.

Hypervisor UID: 997.
Effective and bounding capabilities: zero.
NoNewPrivileges: enabled.

## Outstanding findings

Nested virtualization exposed through vmx CPU flag.
Disable vmx in subsequent guest configuration.

Non-Secure-Boot firmware does not expose the
SecureBoot EFI variable expected by the installer.

Installer service binds explicitly to tty1.
Manual serial installation is planned.

Seccomp integration remains unavailable.
Hard host-side memory containment remains unvalidated.

Permanent installation, guest sanitization and final
isolation validation remain pending.

No experimental AI-generated software executed.

## Host-side evidence

/srv/research/local-ai/logs/AI-SANDBOX-003D-20261215T153046Z.log

SHA256: 09d363c33d7b5ceef819cd9b45cc72ee5379f385272d282c91b15aef4ea5d0d9
