# Resource recovery and persistent runtime installation

Date: 2026-12-15
Host: canonical Z890 SableLinux
Kernel: 6.16.1-sable-portable-test1

## AI-INFERENCE-002A — Final resource recovery

Inference execution exit status: PASS
Application terminated normally.
No residual llama-cli processes reported.

Post-execution system memory:

- Total: 30 GiB
- Used: 3.1 GiB
- Available: 27 GiB
- Buffer/cache: 26 GiB
- Swap: none

Post-execution GPU memory utilization: 755 MiB.

GPU memory returned to its established idle range.
No persistent resource retention observed.

Inference evidence checksum verified.

These observations were supplied by the operator from
the terminal output following successful inference.

Resource recovery validation: PASS.

## AI-BUILD-001H — Persistent runtime installation

Installation initiated: 2026-12-15 14:25:36 UTC.

Upstream release: llama.cpp b8920.
Commit: 15fa3c493bfcd040b5f4dcb29e1c998a0846de16
Native GPU target: gfx1200.
ROCm: 7.2.2.

Independent runtime prefix:

/srv/research/local-ai/tools/llama-b8920-gfx1200

Installed principal executables:

- bin/llama-cli
- bin/llama-server
- bin/llama-bench

Inference libraries resolve from the independent
installation's lib64 directory.

ROCm dependencies resolve from /opt/rocm-7.2.2.

Native GPU detection:

- Device: ROCm0
- Architecture: gfx1200
- Addressable VRAM: 16304 MiB
- Runtime-reported free VRAM: 15768 MiB

Installed runtime footprint: 96 MiB.

Runtime integrity manifest: 54 regular files.
Manifest verification: PASS.

Original installed HIP backend SHA256 unchanged.

Independent installation: PASS.

## Evidence

Under /srv/research/local-ai:

- logs/AI-INFERENCE-002A-20261215T142110Z.log
- logs/AI-BUILD-001H-20261215T142536Z.log
- manifests/AI-BUILD-001H-20261215T142536Z.sha256

## Outstanding validation

Repeat inference using the installed executable.
Verify installed runtime performance against build baseline.
Characterize sustained inference and context capacity.

The installed runtime has passed linkage, integrity
and native device detection checks. A complete inference
test from the installed prefix remains pending.

## Security and integration boundaries

No system-wide runtime replacement.
No kernel or ROCm modification.
No architecture override.
No inference service enabled.
No autonomous AI execution authorized.
Experimental generated software remains subject to
mandatory sandboxing.

Production integration remains under BLFS authority.
