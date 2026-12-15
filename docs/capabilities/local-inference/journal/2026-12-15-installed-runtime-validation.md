# Installed native inference runtime validation

Date: 2026-12-15
Host: canonical Z890 SableLinux

## AI-INFERENCE-002B

Independent installed runtime: PASS.

Runtime prefix:
/srv/research/local-ai/tools/llama-b8920-gfx1200

Upstream commit:
15fa3c493bfcd040b5f4dcb29e1c998a0846de16

GPU: AMD Radeon RX 9060 XT, native gfx1200.
ROCm: 7.2.2.
Architecture override: none.

Model: Qwen2.5-Coder-14B-Instruct-Q4_K_M.
Context: 4096.
Batch: 512.
Microbatch: 256.
CPU threads: 4.
Memory mapping: disabled.
GPU offload: all requested.

## Observed performance

CPU baseline:
- Prompt processing: 17.9 tokens/s.
- Generation: 4.6 tokens/s.

Native GPU staging build:
- Prompt processing: 454.7 tokens/s.
- Generation: 29.3 tokens/s.

Native GPU installed runtime:
- Prompt processing: 486.4 tokens/s.
- Generation: 29.4 tokens/s.

Installed GPU speedup relative to CPU baseline:
- Prompt processing: approximately 27.2x.
- Generation: approximately 6.39x.

Single-run observations, not statistical benchmarks.

## Memory allocation

Engine-reported GPU allocation: 9090 MiB.
Model: 8148 MiB.
Context: 768 MiB.
Compute: 174 MiB.
Free VRAM during inference: 6479 MiB.
Host inference allocation: 431 MiB.

## Resource recovery

Exit status: 0.
VRAM before: 753 MiB.
VRAM after: 753 MiB.
VRAM delta: 0 MiB.
Available host memory after execution: 27 GiB.
No residual inference processes reported.
Runtime integrity verified after execution.

## Correctness

Generated function identical to CPU and staging GPU
control outputs.

Correct by inspection for the specified integer domain.
Minor instruction-adherence deviation: Markdown fences.
Generated software was not executed.

## AI-PERF-001A

Installed performance evidence extracted and verified.

llama-bench supports:
- Repeated benchmark trials.
- JSON and CSV output.
- Prompt processing and generation tests.
- Existing-context depth tests.
- Explicit batch and microbatch sizes.
- Explicit KV cache formats.
- Explicit device and GPU layer configuration.

## Evidence

/srv/research/local-ai/logs/AI-INFERENCE-002B-20261215T142735Z.log

## Next engineering phase

Characterize context allocation and actual utilization.
Establish statistically repeated performance measurements.
Evaluate model programming and reasoning capability.
Commission restricted inference service.
Validate isolated development guests.

No production runtime replacement.
No autonomous execution or background activity authorized.
