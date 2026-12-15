# Local Inference Engineering — Native GPU architecture

Date: 2026-12-15
Host: canonical Z890 SableLinux
Kernel: 6.16.1-sable-portable-test1
GPU: Radeon RX 9060 XT
Native architecture: gfx1200
Runtime: ROCm 7.2.2
Engine: llama.cpp revision 15fa3c4

## AI-INFERENCE-001H — CPU control PASS

Model: Qwen2.5-Coder-14B-Instruct-Q4_K_M
Context: 4096
CPU threads: 4
Memory mapping: disabled
GPU offload: disabled
Exit status: 0

Prompt processing: 17.9 tokens/s
Generation: 4.6 tokens/s

Engine-reported memory allocation: 9512 MiB.
VRAM before and after: 753 MiB.

Generated Python function meets the requested integer
conversion semantics by inspection.

Minor instruction-following deviation: Markdown fences.
Generated software was not executed.

Model and general inference engine functionality
established independently of GPU execution.

## AI-INFERENCE-001I — Preliminary architecture evidence

Installed backend:
/usr/local/lib/libggml-hip.so.0.10.0

SHA256:
178ef53369bf347ff01acf62c7692c02bf4a3be48bfd75eceac7215ff9298687

ELF contains .hip_fatbin and .hipFatBinSegment.
String inspection identifies 254 gfx1201 occurrences.
No gfx1200 identifiers reported.

System LLVM inspection inconclusive.

## AI-INFERENCE-001J — Tooling investigation

AMD LLVM 22.0.0git available.
roc-obj-ls blocked by missing Perl File::Which.
LLVM offload extraction encountered permission denied.
Native gfx1200 detection independently reconfirmed.

No dependencies installed.

## AI-INFERENCE-001K — Code-object extraction PASS

Copied installed backend into writable encrypted staging.
Copy verified against original backend SHA256.

AMD llvm-objdump successfully extracted HIP bundles.
Extracted bundle identifiers explicitly identify gfx1201.

Architecture summary:
256 gfx1201 occurrences.
No gfx1200 occurrences reported.

The installed backend has no identified native gfx1200
code objects. Corrective compilation is justified.

Whether the mismatch fully explains the HIP segmentation
fault remains unverified.

## Evidence

Local logs under /srv/research/local-ai/logs:

AI-INFERENCE-001H-20261215T135154Z.log
AI-INFERENCE-001I-20261215T135359Z.log
AI-INFERENCE-001J-20261215T135534Z.log
AI-INFERENCE-001K-20261215T135635Z.log

Extracted artifacts retained under:

/srv/research/local-ai/staging/hip-inspect.MsAwpDtg

## Corrective engineering plan

Recover and verify original llama.cpp source revision.
Inspect original build configuration if available.
Prepare native gfx1200 candidate build.
Preserve existing CPU-functional installation.
Use separate candidate installation prefix.
Validate embedded native GPU code objects.
Validate inference without architecture override.
Measure correctness, throughput and resource recovery.

No kernel rebuild or ROCm replacement indicated.

Experimental development remains subject to mandatory
sandboxing. Trusted host GPU runtime validation is
separate from execution of AI-generated software.

Production integration remains under BLFS authority.
