# Hypervisor confinement investigation

Date: 2026-12-15
Host: canonical Z890 SableLinux
Kernel: 6.16.1-sable-portable-test1
QEMU: 9.2.3
systemd: 257.8

## AI-SANDBOX-002A

Host security prerequisite audit completed.

Findings:

- Dedicated hypervisor account not yet established.
- Research storage protected by group permissions.
- Host home directory traversable by other users.
- KVM device restricted to kvm group.
- GPU compute and render devices have mode 0666.
- QEMU compiled without seccomp sandbox support.
- systemd compiled without seccomp integration.
- Cgroup CPU and PID controllers available.
- Cgroup memory controller not listed.

## AI-SANDBOX-002B

Confinement prerequisite investigation completed.

libseccomp library and headers not found.
Running kernel configuration unavailable.
Kernel seccomp support remains unverified.

Namespace management utilities available.

Existing udev rules explicitly assign mode 0666
to DRM render device nodes.

## AI-SANDBOX-002C

Temporary restricted systemd execution probe: PASS.

Validated:

- Unprivileged execution.
- Empty effective capability set.
- Empty capability bounding set.
- NoNewPrivileges enabled.
- Separate mount namespace.
- Separate network namespace.
- Host home directory access denied.
- Research storage access denied.
- Physical GPU device access denied.
- Selective KVM device access retained.
- KVM hardware acceleration initialized successfully.
- Controlled QEMU termination.

The temporary probe used the existing nobody account
with supplementary KVM group access.

No permanent hypervisor account was created.

## Security interpretation

The tested namespace protections provide a foundation
for restricted hypervisor execution.

The probe does not establish complete guest isolation
or resistance to hypervisor exploitation.

Missing seccomp integration remains a defense-in-depth
limitation.

Resource controls and isolation must be revalidated
against the permanent guest launch configuration.

## Proposed BLFS improvement identifiers

BLFS-SEC-DEVICE-001:
Review physical GPU device permissions.

BLFS-SEC-QEMU-001:
Enable and validate QEMU seccomp integration.

BLFS-SEC-SYSTEMD-001:
Evaluate systemd seccomp and device-policy support.

BLFS-KERNEL-ACCT-001:
Evaluate memory cgroup and PSI support.

These are proposed improvements, not implemented fixes.

## Next steps

Establish dedicated restricted hypervisor account.
Prepare independent guest storage.
Validate permanent hypervisor confinement.
Commission guest operating system.
Perform positive and negative isolation tests.
Authorize bounded experimental development.

GPU inference remains native on the trusted host.

No autonomous execution or persistent background
activity authorized.

## Verified evidence

/srv/research/local-ai/logs/AI-SANDBOX-002A-20261215T144111Z.log

SHA256: 439ff6291f786a39dcb76474401b4a814b6aa832bf1ddd9aecdbc872ff0369e3

/srv/research/local-ai/logs/AI-SANDBOX-002B-20261215T144215Z.log

SHA256: d9f16f7d98bdc421b20d6df8c4c1a9d844b250f1a0599b8ecb63ac730c63cdf3

/srv/research/local-ai/logs/AI-SANDBOX-002C-20261215T144349Z.log

SHA256: 0008dba991353830d682461d8fdc4316070f2c91bf81a290efe8a69190bedd4a
