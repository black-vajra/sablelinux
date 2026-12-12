# SableLinux autonomous scientific inference — ongoing research objectives

Date: 2026-12-12
Status: Proposed ongoing development program; objectives approved for documentation, implementation and deployment not yet authorized.
Working name: SableLinux Autonomous Scientific Inference Framework (SASIF).

## Development journal

During Radio Astronomy engineering work on 2026-12-12, the project owner proposed using local inference agents to evaluate scientific data streams and datasets daily, produce useful progress reports, assess system efficiency and reliability, and produce engineering reports. This extends SableLinux's AI/LLM roadmap from demonstrating local model execution to demonstrating sustained, useful, measurable scientific and engineering workloads on consumer hardware.

The discussion followed radio astronomy acceptance gate RAD-OPS-012F-07 (109 offline regression tests passed). At the earlier historical audit, 231 CHIME monitoring reports contained 218 complete inventories, 11 degraded metadata responses and two transport failures; the 11 degraded responses had been classified as PASS by the legacy monitor. These are dated, user-reported verified engineering results, not local AI benchmark results. The revised monitor and comparison software were still in development, not deployed. Catalogue metadata stability does not establish absence of new astronomical events.

## Mission and ownership

SableLinux owns the local inference runtime, agent orchestration, hardware acceleration, resource management, security boundaries and reproducible performance evaluation. Astronomy projects own their collectors, canonical data, scientific validation and interpretation. The HP Pavilion remains independently responsible for its radio astronomy acquisition and indexing; the Z890 is the intended higher-computation analysis and inference environment. Rubin/Fink and defensive scientific infrastructure security research retain their independent repositories and responsibilities. Evidence interfaces should not become mandatory acquisition dependencies.

Demonstrate that SableLinux can sustain productive AI-assisted scientific research on ordinary consumer hardware, not merely execute a chatbot or synthetic benchmark. Reduce dependence on paid external inference for routine reports where local quality is sufficient, while retaining independent human and external review when warranted.

## Ongoing objectives

- Develop local, evidence-grounded scientific and engineering agents with versioned instructions, bounded tools and structured reports.
- Evaluate daily scientific acquisition, catalogue revisions, missing evidence, provider availability, archive completeness and operational recovery.
- Support radio and optical astronomy, pulsars, FRBs, spectral analysis, SETI/technosignatures and cross-observatory evidence correlation through validated scientific tools.
- Produce systems engineering reports on service health, logs, failures, recovery, CPU/GPU utilization, memory, storage, networking, thermal behavior and efficiency.
- Produce evidence integrity reports on provenance, immutable payloads, fingerprints, database integrity and reproducibility.
- Consolidate scientific and engineering findings into daily research briefings, with explicit uncertainties, outstanding objectives and proposed follow-up.
- Benchmark local models, quantizations, context sizes, acceleration configurations and inference backends under identical real workloads.
- Investigate graduated autonomy, including bounded research experiments and reviewed engineering proposals, without compromising scientific integrity or production independence.

## Proposed architecture

Independent collectors -> validated, versioned evidence exports -> deterministic scientific analysis -> local agent orchestration -> independent output validation -> reviewed reports.

Start with lightweight Python orchestration and interchangeable Ollama and llama.cpp adapters. Evaluate structured JSON outputs and allowlisted tool calls; verify their actual availability in the installed runtime. Multiple specialist roles may share one model sequentially to conserve memory. Initial roles: acquisition analyst, radio analyst, optical analyst, SETI analyst, cross-observatory analyst, evidence auditor, systems engineer, performance engineer, inference evaluator and research coordinator.

Target evaluation platform: Z890 with Core Ultra 5 245K, approximately 32 GB system memory and AMD Radeon RX 9060 XT 16 GB VRAM, as previously documented. Validate present hardware, drivers, runtime and acceleration before benchmarking. Quantized 7–14B models are proposed initial candidates, not verified performance or compatibility claims.

## Scientific and engineering safeguards

Use deterministic tested software for numerical and scientific computations. Agents may interpret and propose investigations but must distinguish observations, validated associations, candidates, hypotheses, qualified non-detections, unavailable and conflicting evidence. Require traceable evidence identifiers and independent numerical verification. Treat provider data and logs as untrusted inputs, not instructions. Validate structured outputs, enforce tool allowlists, timeouts, resource ceilings and bounded retries; do not expose credentials or sensitive infrastructure details.

Initial agents have read-only access to approved evidence exports and write only to dedicated report or experiment directories. No unrestricted shell, canonical database mutation, production service restarts, security changes, acquisition activation or automatic publication. Later changes require explicit authorization, reviewed patches and rollback safeguards. Acquisition continues if inference is unavailable. No scheduled jobs or services are enabled by this journal entry.

## Reproducible scientific inference benchmark

Record model identifier and fingerprint, quantization, runtime/backend version, prompt and tool versions, evidence manifest, hardware/software configuration, context size, sampling settings, timestamps, run failures and validation outcomes. Preserve raw outputs and reviewed results. Compare repeated runs, cold/warm starts and tool-assisted versus unassisted evaluation under comparable resource conditions.

Measure prompt and generation throughput, time to first token, end-to-end report latency, peak RAM/VRAM, CPU/GPU utilization, temperature, energy per report where instrumented, tool success, numerical accuracy, evidence citation accuracy, unsupported claim rate, anomaly precision/recall, repeated-run consistency and human correction effort. Report missing instrumentation rather than inventing values. Establish deterministic and human-reviewed baselines; use held-out cases to reduce overfitting. Do not equate token throughput with scientific usefulness.

First proposed benchmark: freeze a manifest of the CHIME historical monitoring evidence, with independent reference labels. Evaluate whether models distinguish complete/degraded/transport-failed responses, recover the 11 misleading legacy PASS classifications, identify recovery, compute reliability correctly, avoid unsupported astronomical conclusions and propose defensible engineering follow-up. Keep reference answers out of unassisted prompts. This benchmark has not yet been executed.

## Staged roadmap and acceptance gates

0. Complete current scientific infrastructure acceptance independently of inference.
1. Verify local inference runtime, acceleration and resource isolation.
2. Establish a reproducible baseline benchmark harness and evidence manifests.
3. Implement and validate a read-only CHIME reporting agent.
4. Implement and validate a read-only systems engineering agent.
5. Compare models, quantizations and inference backends against identical workloads.
6. Introduce locally scheduled daily reporting only after quality, recovery and resource limits are accepted and scheduling is explicitly authorized.
7. Extend to cross-observatory analysis and scientific correlation assistance.
8. Permit bounded isolated experiments and reviewed engineering proposals; any operational autonomy needs separate authorization.
9. Publish reproducible, appropriately reviewed benchmark results with limitations and negative findings.

Initial success means useful, evidence-grounded reports with independently verified numerical and provenance accuracy, measured inference performance, predictable resource use and no disruption to production acquisition. Establish quantitative acceptance thresholds before benchmark execution. Autonomous scientific discovery and unattended engineering remain experimental, not promised capabilities.

## Reporting deliverables

Daily scientific acquisition and progress reports; scientific candidate and correlation assessments; evidence integrity audits; systems health and efficiency reports; inference benchmark reports; consolidated research briefings with recommended next steps. Preserve evidence references, uncertainty, model provenance and verification results in each report.

## Coordination checkpoint

This is a documentation-only addition to the ongoing SableLinux development objectives. It does not establish that Ollama acceleration, agent infrastructure, scheduled reporting or benchmark acceptance has already been achieved. The radio astronomy work resumes independently from RAD-OPS-012F-07.
