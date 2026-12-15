# Native GPU inference restoration

Date: 2026-12-15
Host: Z890 SableLinux
Kernel: 6.16.1-sable-portable-test1

## Status

Native GPU inference: PASS

## Hardware

Intel Core Ultra 5 245K
AMD Radeon RX 9060 XT
Native GPU architecture: gfx1200
Addressable VRAM: 16304 MiB

## Runtime

ROCm 7.2.2
llama.cpp upstream release b8920
Commit: 15fa3c493bfcd040b5f4dcb29e1c998a0846de16
Source tree: 4c2d7311cb5837abc344775c9158b418b974cbba

## Corrective action

Historical backend compiled for gfx1201.
Physical GPU independently verified as gfx1200.
Native candidate compiled using CMake and Ninja.

CMAKE_HIP_ARCHITECTURES=gfx1200
GGML_HIP=ON

Compiled code objects and candidate library linkage verified.

No HSA architecture override.
No kernel modifications.
No ROCm replacement.
Existing production installation preserved.

## AI-INFERENCE-002A

Model: Qwen2.5-Coder-14B-Instruct-Q4_K_M
Context: 4096
Memory mapping: disabled
GPU offload: all requested

CPU prompt processing: 17.9 tokens/s
GPU prompt processing: 454.7 tokens/s
Speedup: approximately 25.4x

CPU generation: 4.6 tokens/s
GPU generation: 29.3 tokens/s
Speedup: approximately 6.37x

## Engine-reported memory

GPU model: 8148 MiB
GPU context: 768 MiB
GPU compute: 174 MiB
GPU inference allocation: 9090 MiB
GPU free: 6479 MiB
Host inference allocation: 431 MiB

## Correctness

Generated function matches CPU control output.
Code correct by inspection for specified integer inputs.
No generated software executed on trusted host.

Application reported normal exit.
Post-execution resource recovery requires separate confirmation.

## Evidence

/srv/research/local-ai/logs/AI-INFERENCE-002A-20261215T142110Z.log

Candidate build:
/srv/research/local-ai/staging/llama-b8920-gfx1200-build

## Deferred work

Confirm post-execution resource recovery.
Install candidate into independent runtime prefix.
Extended inference benchmarking.
Evaluate memory-mapped inference separately.
Commission restricted inference server.
Commission and validate isolated KVM development guests.
Implement controlled inference broker.
Begin Code The Sable experiment SG-001.

Production integration remains under BLFS authority.
No autonomous or background activity authorized.
