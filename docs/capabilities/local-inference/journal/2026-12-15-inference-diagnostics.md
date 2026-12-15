# Local Inference Engineering — GPU diagnostics

Date: 2026-12-15
Host: canonical Z890 SableLinux
Kernel: 6.16.1-sable-portable-test1
GPU: Radeon RX 9060 XT, gfx1200
Runtime: ROCm 7.2.2
Engine: llama.cpp, commit 15fa3c4

## Model

Qwen2.5-Coder-14B-Instruct-Q4_K_M

SHA256:
c1e659736d89ac1065fb495330fb824d94001974a4bfa78e7270e43476a8d940

Acquisition integrity verified.

## AI-INFERENCE-001A

Native GPU architecture confirmed as gfx1200.
No HSA architecture override required for detection.

## AI-INFERENCE-001B

Full GPU offload requested.
Context: 4096.
Memory mapping enabled.
Inference failed with SIGSEGV, exit 139.

VRAM before inference: 753 MiB.
VRAM immediately after crash: 9987 MiB.

## AI-INFERENCE-001C

VRAM returned to baseline of 753 MiB.
No persistent inference process detected.
Dynamic library dependencies resolved.
GDB and debugging information available.

## AI-INFERENCE-001D

Kernel journal contains numerous AMDGPU errors:

amdgpu: init_user_pages: Failed to get user pages: -1

Core dump preserved by systemd-coredump.
Kernel reports protection fault inside libamdhip64.

## AI-INFERENCE-001E

GDB backtrace identifies initial decode failure in:

libamdhip64.so.7
rms_norm_mul_f32_cuda
ggml_cuda_op_rms_norm_fused
ggml_cuda_graph_evaluate_and_capture

The failure occurs during computational graph execution.
Exact underlying defect remains unidentified.

## AI-INFERENCE-001F

Single changed inference parameter: --no-mmap.

Host-page registration errors: zero.
Inference exit status: 139.
HIP runtime fault persists.
VRAM returned to baseline.

Disabling mmap is an observed workaround for the
host-page registration errors, not the inference crash.

## AI-INFERENCE-001G

Retained --no-mmap.
Requested GGML_CUDA_DISABLE_GRAPHS=1.
Environment-variable string verified in installed backend.

Host-page registration errors: zero.
Inference exit status: 139.
HIP runtime protection fault persists.
Reported library-relative fault offset: 0x2b09df.
VRAM before and after: 755 MiB.

Graph disabling did not resolve the observed failure.
Actual runtime graph state not independently verified.

## Evidence retained locally

Under /srv/research/local-ai/logs:

AI-INFERENCE-001B-20261215T133924Z.log
AI-INFERENCE-001E-20261215T134550Z.log
AI-INFERENCE-001F-20261215T134743Z.log
AI-INFERENCE-001F-20261215T134743Z-kernel.log
AI-INFERENCE-001G-20261215T134859Z.log
AI-INFERENCE-001G-20261215T134859Z-kernel.log

SHA256 sidecars verified.

## Engineering conclusions

- Native GPU detection is functional.
- Model acquisition integrity is established.
- GPU memory reclamation is functional.
- Disabling mmap eliminates observed page errors.
- Successful GPU inference has not been demonstrated.
- No kernel or runtime modifications have been made.
- No generated software has executed on the host.

## Next action

AI-INFERENCE-001H: CPU-only comparative inference.
Establish model and general inference engine functionality
independently of GPU computational execution.

Subsequently investigate installed GPU compilation targets,
HIP kernel dispatch and runtime compatibility.

Sandbox commissioning and SG-001 remain pending.
