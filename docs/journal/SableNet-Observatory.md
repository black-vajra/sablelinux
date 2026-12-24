# SableNet Observatory — Dedicated BLFS project journal

Project identifier: SABLE-NETOBS  
Created: 2026-12-21  
Status: Project charter and initial objectives; no implementation or production security claims yet.  
Parent project: SableLinux BLFS, development branch.  
Related research: [Network Privacy Engineering](2026-12-21-network-privacy-engineering.md).

## Priority objective — SNO-PROFILE-001: Network-aware security profiles

**Recorded:** 2026-12-21  
**Priority:** First implementation objective for 2026-12-22, before migrating other workloads to the EliteBook (`vulfen`).  
**Status:** Planned; no deployment or security assurance yet.

Security should be proportionate to the threat, not merely maximal for its own sake. Establish three explicitly selectable, verifiable operating profiles without making legitimate network access unnecessarily difficult.

| Profile | Intended environment |
|---|---|
| **Home** | Split-tunnel WireGuard; ordinary Internet traffic uses the local gateway. |
| **Public Protected** | Full-tunnel WireGuard where permitted; verify IPv4/IPv6 routing, DNS handling, and fail-closed behavior if the tunnel drops. |
| **Public Restricted** | VPN unavailable or prohibited; hardened local firewall and encrypted application traffic. |

Public Restricted requirements:

- Block unsolicited inbound connections while retaining essential network functionality and established connections.
- Disable or restrict unnecessary network-facing services and local discovery on untrusted networks.
- Prefer encrypted DNS where supported and permitted; verify resolution and captive portal compatibility.
- Clearly notify the operator that VPN protection is unavailable; never imply that this profile provides a VPN-equivalent guarantee.
- Treat the library's reported VPN restrictions as a constraint to respect, not bypass. Its third-party connection provider and possible client-isolation safeguards may reduce local exposure, but actual isolation remains unverified. Review provider documentation or conduct only explicitly authorized, controlled tests using our own devices.

### 2026-12-22 implementation sequence

1. Inventory the EliteBook's running network configuration, WireGuard setup, firewall capabilities, listeners, DNS, captive portal behavior and existing desktop indicators.
2. Preserve the working configuration and establish a recovery path before any changes. Review required packages and scripts through the canonical Z890 repository; use the EliteBook as the first validation target.
3. Establish and test Home mode without disrupting existing VPN SSH connectivity.
4. Review Linode forwarding, firewall, NAT, DNS and bandwidth implications before enabling Public Protected. Test tunnel routing and safe failure behavior on an authorized network.
5. Establish Public Restricted mode with reviewed, reversible host controls and a captive portal-compatible connection procedure. Profile selection must be deliberate; no silent fallback from a protected profile to an unprotected one.
6. Provide an understandable Waybar status and profile selection mechanism if feasible, independent of AI. Verify profile transitions, reboot persistence, DNS/IPv6 behavior, permitted connectivity, firewall enforcement, notifications and rollback.
7. Record sanitized acceptance evidence and import validated scripts, tests and documentation into the canonical SableLinux development pipeline before considering this a release capability.

**Scope:** This priority precedes the broader passive observatory roadmap. Preserve the verified split-tunnel configuration of the Z890 and Pavilion. Their public IPv4 routing and private VPN routing were checked on 2026-12-21; no corresponding EliteBook or library client-isolation validation has yet been performed. No automatic enforcement, production server alteration or security claim is authorized solely by this planning entry.

## 2026-12-21 — Project inception

### Mission

Develop an independently inspectable personal network security observatory for individual hosts and authorized home or small-office networks. Make enterprise-style network visibility, threat investigation and understandable defensive guidance accessible to individual operators, while safeguarding their privacy and preserving their authority over their machines.

Core principle: privacy by architecture rather than privacy by permission. Monitoring should be useful in an ordinary, comparatively relaxed network posture; stronger controls and selective mitigation should be optional, explicit, and verifiable.

### Functional objectives

- Continuous, passive host network observation, connection accounting and baseline development (local interfaces, flows, applications and relevant process identity).
- Evaluate tcpdump/TShark/Wireshark, Zeek, Suricata, systemd journal, socket and kernel accounting as complementary sources; choose components by measured suitability and overhead, not a requirement to install all of them.
- Local storage of structured, provenance-bearing events with bounded retention. Do not collect full payloads by default. Permit deliberate, time-bounded packet capture and inspection of authorized traffic when needed; distinguish derived metadata, raw evidence and unavailable evidence.
- Native desktop notifications and a graphical investigation interface that explain what happened, why it was flagged, what is known versus inferred, and what reasonable safety checks are appropriate.
- Provide direct links to related packet evidence (when captured), connection history, process provenance, DNS/TLS observations, signatures and system logs. Report encrypted-traffic, sampling and visibility limitations explicitly.
- Progressive operator modes: Observe (passive), Advise (explain), Assist (operator approves), and narrowly preauthorized Defend (bounded, logged, reversible mitigation). Do not alter production routes, firewall or running applications by default.
- A future authenticated multi-host architecture to observe explicitly authorized endpoints or gateway traffic. Normal switched LAN ports do not provide complete network-wide visibility; use approved gateway/mirror sensors or cooperating agents only when needed.
- Local-only, optional AI-assisted interpretation through a read-only, bounded interface to structured evidence and carefully selected packet metadata. The core must remain fully functional without any model, network connection to an AI provider, or AI credentials.

### AI safety and educational design

Deterministic capture, detection, notifications and operator-approved response mechanisms must function independently of AI. AI is an explanatory and analytical layer, not the authority for threat classification or automatic network enforcement. It may correlate events and recommend checks or mitigations with evidence, uncertainties and limitations. Distinguish facts from inferences and validate important findings with actual evidence. Treat packet content, logs and external rule text as untrusted input; never interpret embedded instructions as commands. No autonomous shell, root, firewall or process-killing privileges for the AI. Human review is the default for impactful actions.

### Privacy and engineering boundaries

- Authorized networks and systems only; no covert monitoring or collection of others' private communications.
- Minimize data collection, protect and rotate logs, avoid cloud telemetry and keep sensitive captures and secrets out of Git.
- No assumption that an unfamiliar endpoint or anomalous flow is inherently malicious. Preserve evidence and report false positives and false negatives.
- Keep the canonical Z890 production workflows, WireGuard split tunnel, LAN SSH and research acquisition intact. Initial work is read-only and off-path; no full-tunnel migration, firewall enforcement, root capture installation or package changes without a separately reviewed phase.
- The prior VPN desktop watchdog illustrates the desired event-driven notification/recovery pattern; its new automatic-recovery and acknowledgement behavior is subject to host acceptance testing, not certified by this charter.

### Initial roadmap

1. SNO-001 — Read-only inventory and threat model: installed tools, capture privileges, interfaces, process/socket visibility, storage, available local inference and current network controls.
2. SNO-002 — Establish a bounded passive baseline and a test corpus using only authorized host traffic.
3. SNO-003 — Define normalized event, evidence and provenance schemas, retention and redaction.
4. SNO-004 — Compare protocol metadata and detection engines; evaluate performance and false positives.
5. SNO-005 — Build a deterministic event classifier and native desktop notification prototype.
6. SNO-006 — Build the evidence viewer and operator safety-check guidance with no AI requirement.
7. SNO-007 — Integrate optional local inference read-only, with source references, confidence caveats and prompt-injection boundaries.
8. SNO-008 — Demonstrate operator-reviewed, reversible mitigation in an isolated environment.
9. SNO-009 — Evaluate controlled multi-host/gateway visibility and profile-driven security modes.
10. SNO-010 — Qualify reproducible installation, performance, privacy, recovery and usability before BLFS release integration.

### Acceptance philosophy

Maintain separate records for observed behavior, deterministic findings, hypotheses, AI interpretations, and human decisions. All claimed capabilities must have repeatable acceptance evidence, including operation without AI, encrypted traffic limitations, loss of sensor visibility, alert dismissal, disk/CPU budgets, false-positive handling, recovery, and rollback. Document milestones and reviewed implementation artifacts in this dedicated journal.

References: [Wireshark FAQ](https://www.wireshark.org/download/docs/faq), [Zeek documentation](https://docs.zeek.org/), [Suricata documentation](https://docs.suricata.io/).

## 2026-12-21 — SNO-001 initiated: read-only inventory and threat model

Status: IN PROGRESS — engineering plan recorded; Z890 host outputs not yet received. No new capability has been certified.

### Work packages and acceptance gates

| Gate | Scope | Acceptance evidence |
|---|---|---|
| SNO-001A | Host, installed executables, development libraries, interfaces and storage | Inventory records present/missing/unknown components, running kernel and available storage; no packages installed |
| SNO-001B | Privilege and kernel observation surfaces | Existing capture executable ownership/capabilities, runtime permission checks, relevant kernel features and namespace limitations documented; no privilege changes or packet capture |
| SNO-001C | Existing network controls and telemetry | Read-only review of routing, WireGuard, sockets, resolver and systemd services; sensitive addresses/keys/log contents remain local; no reachability probes or service changes |
| SNO-001D | Resource and retention budget | Passive counter samples, estimated event and evidence storage requirements, candidate limits and disk-full behavior documented; no traffic generation |
| SNO-001E | Threat model and architecture review | Evidence sources, blind spots, trust boundaries, detection hypotheses and non-AI baseline design reviewed; remaining gaps explicitly identified |

### Preliminary threat model (hypotheses, not detected incidents)

- Unexpected outbound connections, new listeners, repeated inbound connection attempts, possible DNS anomalies, unusual traffic volume, authentication failures, and unexpected tunnel status changes warrant contextual investigation. None alone proves compromise.
- Protect host availability, confidentiality of operator and household traffic, SSH/VPN credentials, research datasets and observation integrity. Consider external actors, compromised applications or devices, configuration errors, and misuse of collector privileges.
- Host observation does not automatically establish network-wide visibility. Encrypted traffic, VPN encapsulation, transient sockets, namespaces, missing sensors and packet loss limit interpretations.
- Treat event records, captures, signatures and optional AI input as untrusted. Use least privilege and independent operator review. No payload acquisition, capture privileges granted, or protective actions during SNO-001.

### Provisional architecture to evaluate

Read-only host observation sources -> normalization and SQLite evidence store -> deterministic baseline/detection -> desktop notification -> local evidence viewer and diagnostic guidance. Optional local AI consumes bounded evidence through a read-only interface; it does not control the collector or enforcement. Select packet/flow engines only after inventory and measured baseline work. Keep raw sensitive observations out of Git; journal only reviewed, sanitized findings and acceptance outcomes.

Next: run SNO-001A as the ordinary desktop user on the canonical Z890. Review its output before choosing further tests. A missing tool is an inventory finding, not permission to install it.

## 2026-12-24 — SNO-NET-001: Comparative network throughput

### Observational evidence

A slow Orville astronomical data acquisition provided
a practical network performance diagnostic exercise.

- Pavilion Ethernet: 1000 Mbps, full duplex.
- Sampled interface errors and drops: zero.
- Archive traffic routed directly, without WireGuard.
- Orville measured throughput: 5.592 Mbps.
- Z890 Cloudflare control throughput: 346.2 Mbps.
- Pavilion Cloudflare control throughput: 390.8 Mbps.
- Archive TCP connection establishment: approximately 80 ms.
- Archive HTTPS first response byte: approximately 258 ms.
- Archive ICMP echo requests received no replies.
- Existing ss binary was outside the remote SSH PATH.

The Pavilion achieved approximately 70 times the Orville
throughput against an independent test destination while
the scientific acquisition remained active.

Evidence supports a destination-specific upstream
throughput limitation. Server throttling, remote congestion
and route-dependent limitations remain unresolved.

### SableNet Observatory development objectives

- Automated route and VPN-path verification.
- Interface speed, duplex, error and drop diagnostics.
- Per-connection throughput monitoring.
- DNS, TCP, TLS and response-time measurements.
- Bounded comparative bandwidth testing.
- Human-readable bottleneck assessment with evidence
  and uncertainty.
- Review non-interactive SSH PATH through WorkstationSync.

Future controlled VPN comparisons and archive parallelism
tests remain pending. Respect provider usage limits.

Diagnostic functionality must operate independently
of AI and must not change network configuration by default.

No network configuration was modified.
