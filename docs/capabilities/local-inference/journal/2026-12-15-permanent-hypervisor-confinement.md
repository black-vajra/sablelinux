# Permanent hypervisor identity and confinement

Date: 2026-12-15
Host: canonical Z890 SableLinux
Kernel: 6.16.1-sable-portable-test1

## AI-SANDBOX-002D — PASS

Dedicated system account established:

- Account: sablevm.
- UID: 997.
- Primary GID: 995.
- Supplementary group: kvm.
- Login shell: nologin.
- Password locked.
- No home directory provisioned.
- No research or administrative group membership.

Dedicated storage:

/srv/research/local-ai/vms/development/lie-dev-001

Separate media and disk directories established.
Original parent directory ACLs preserved.

Parent traversal-only access validated.
Dedicated disk directory writable.
Installation media directory protected.
Adjacent research and model storage access denied.

## AI-SANDBOX-002E — PASS

Permanent account tested under restricted systemd
execution with private mount and network namespaces.

Verified:

- Effective capabilities: zero.
- Capability bounding set: zero.
- NoNewPrivileges: enabled.
- Research storage hidden.
- Host home and root directories inaccessible.
- Physical GPU devices inaccessible.
- Selective KVM device access retained.
- KVM acceleration initialized successfully.
- Controlled QEMU termination.

## Storage namespace

Host /srv hidden behind a temporary filesystem.

Dedicated VM disks exposed as:

/srv/vm-disks

Read/write access verified.

Dedicated installation media exposed as:

/srv/vm-media

Read-only mount verified.

Both bind mounts resolve to the encrypted research
storage device.

## Network namespace

Reported interfaces:

- lo
- sit0

No physical network interface reported.
Guest routing and connectivity remain untested.

## Limitations

Seccomp filtering inactive.
QEMU and systemd seccomp integration absent.
Hard host-side memory containment not established.
Actual guest isolation not yet validated.
Installation media requires further security review.

Successful hypervisor confinement does not constitute
proof against arbitrary hypervisor exploitation.

## Next steps

Create independent virtual disk.
Prepare verified installation media.
Establish manually initiated guest service.
Install guest operating system.
Validate combined guest and hypervisor isolation.

Native GPU inference remains on the trusted host.
No autonomous development authorized yet.

## Evidence

/srv/research/local-ai/logs/AI-SANDBOX-002D-20261215T144541Z.log

SHA256: f08770fe3b09e50f223780cab2d9dc0c592638bdf554d3a5bb4b6024d330102f

/srv/research/local-ai/logs/AI-SANDBOX-002E-20261215T144659Z.log

SHA256: 18487cf78f343a4a1bcee70650ea2564d65311347440c1bcf6698473f50196fa
