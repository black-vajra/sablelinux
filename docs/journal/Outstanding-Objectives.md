# SableLinux — Outstanding Objectives

Initial reconciliation: 2026-12-21
Audit baseline: development commit `43e88614480f39282ae17d9bd608a8eb8ac28caa`.
Scope: all 13 files then present in docs/journal/, with cross-checks against Engineering State, release capability baseline, release inventory, referenced defect records and Pots thermal maintenance. Includes the approved Thermal Guardian objective recorded alongside this register. This is a repository evidence audit, not a fresh running-host inventory or exhaustive audit of all branches and external projects.

Only unresolved objectives or remaining acceptance obligations are listed. Existing IDs are retained; new register IDs group related obligations. An unchecked item means not yet demonstrated closed in the reviewed evidence, not necessarily unimplemented. Some historical findings may have been superseded outside the audited documents: verify current host state and later commits before doing corrective work. Deferred/research objectives are not automatic release blockers.

Use this as the active checklist. On completion, link the validating commit/report, date and acceptance outcome, check the item, then remove it from the active list at the next reconciliation after preserving completion evidence in its source journal and Git history. Add new approved objectives here when journaling them. No work on a host is authorized merely by this list.

## Open objectives

### Release blockers and reproducibility

Sources: [November 19](2026-11-19.md), [November 23](2026-11-23.md), [November 26](2026-11-26.md), [Engineering State](../ENGINEERING_STATE.md), [Release inventory](../architecture/2026-12-17-release-inventory.md)

- [ ] **SL-CRIT-001** — Root directory metadata defect — establish pipeline root cause, enforce 0755/0:0 at staging, SquashFS, live, deployment and installed boot boundaries, validate fleet and regenerate/test affected artifacts. Host repair is already complete. [Defect](../engineering/defects/SL-CRIT-001.md)
- [ ] **REL-001** — Complete release account, live login and service composition policy; enforce explicit account/service allowlists, no inherited credentials, host-specific paths, unauthorized units/enablement, old accounts, Freenet/BOINC/CVMFS or private AI state; validate full staging and installed trees independently.
- [ ] **REL-002** — Complete comprehensive current Z890 package/capability/provenance audit, including local builds and user assets; classify base/optional/live-only/build-only/excluded/pending, record licenses, versions, sources, hashes, recipes, dependencies and defaults. Reconcile actual files and derive build inputs and installer choices from reviewed manifest.
- [ ] **REL-003** — Freeze exact portable kernel source/config/toolchain provenance; audit built-ins versus modules, device/firmware coverage and running config diagnostics; integrate Qualcomm ath11k Wi-Fi recovery; review stale boot entries and validate corrected candidate.
- [ ] **REL-004** — Qualify metadata preservation across staged root, SquashFS, overlay and installation (ACLs, xattrs, capabilities, ownership, links); preserve fail-closed preflight. Existing fixture tests are not full image acceptance.
- [ ] **SL-DEV-ACL-001** — Replay corrected GNU tar 1.35 package build from clean inputs and integrate/validate metadata restoration in release pipeline; native repair already passed. [Defect](../engineering/defects/SL-DEV-ACL-001.md)
- [ ] **REL-005** — Complete canonical artifact generation and same-workspace idempotence; separate invocation metadata from reproducible payload, compare two fresh builds, version and hash inputs/outputs; use documented staging, SquashFS, initramfs and media scripts.
- [ ] **REL-006** — Complete release-neutral installer account/admin modes, unique per-machine provisioning, offline selectable features with prepared dependencies, failure/rollback, selection receipt and base/optional combinations. Validate all modes on clean qcow2 targets.
- [ ] **REL-007** — Qualify current candidate through Tier 1 direct kernel, Tier 2 OVMF/GRUB/ISO, Tier 3 qcow2 installation/first boot/upgrades, Tier 4 physical fleet validation (including independent boot without media). Run full contamination and capability acceptance on actual artifacts; earlier live/physical boots are not next-release qualification.
- [ ] **REL-008** — Establish versioned release bundle, source/build metadata, manifests, hashes, test reports, tags, release notes and recovery instructions. Release only after mandatory gates pass; no revived historical deadline.

### Networking, connectivity and privacy

Sources: [November 26](2026-11-26.md), [December 1](2026-12-01.md), [December 19](2026-12-19-local-lan-engineering.md), [Network privacy](2026-12-21-network-privacy-engineering.md), [December 21 host engineering](2026-12-21.md)

- [ ] **NET-REL-001** — Fix missing sshdgenkeys.service dependency or equivalent first-start generation; ship neutral OpenSSH defaults with approved no-remote-root policy, disabled-by-default service and no private usernames/ports/backups/keys; test independent identity and authentication.
- [ ] **NET-REL-002** — Resolve IPv6 policy routing, required Netfilter modules/tables (including xt_comment, xt_connmark and IPv6 raw), full-tunnel activation/teardown and failure cleanup; executable QEMU and installed/physical regressions, IPv4/IPv6 leak behavior, verify sysctl persistence. Preserve working administrative split tunnel; full tunnel only where required.
- [ ] **NET-REL-003** — Review device-local firewall/SSH exposure, service presets and relay firewall persistence without disrupting private access; distinguish local policy from relay policy.
- [ ] **NET-FLEET-001** — Validate DHCP reservation persistence across renewals, fleet current-state reconciliation and reproducible private provisioning; already verified LAN SSH and administrative split-tunnel access are not reimplementation tasks.
- [ ] **NET-WATCH-001** — Capture and qualify existing VPN warning/recovery implementation; operator reports completed host work and WG-002 manual recovery passed. Remaining: actual source/service provenance, bounded automatic recovery, persistent logging, acknowledgment/recurrence, false positives, restart/login and release integration. December 21 real outage: warning/one restart observed, automatic recovery failed, manual stop/start succeeded on both desktops with helpers inactive. Reproduce and distinguish the original interruption from recovery failure; qualify explicit stop/wait/start versus immediate restart, and bounded redacted incident evidence/relay maintenance verification. Keep helpers inactive pending controlled tests. [Incident evidence](2026-12-21-network-privacy-engineering.md) [December 21](2026-12-21.md)
- [ ] **NET-VPN-CTRL-001** — Capture reviewed `.vpn-stop` and `.vpn-start` source and validate deliberate unmonitored stop versus monitored start, service ordering and no unwanted reconnect/warning, reboot and LAN preservation; operator accepted the controls already. [December 21](2026-12-21.md)
- [ ] **BLFS-NET-PRIVACY-001** — Evaluate threat model and measurable metadata privacy: encrypted DNS (DoH/DoT/tunnel resolver), DNS-over-tunnel with direct HTTPS, ECH negotiation/fallback, tracking/HTTPS-only and selective relay routing. Authorized controlled captures, IPv4/IPv6 and outage behavior, bandwidth/metadata comparisons and rollback; preserve split tunnel/LAN SSH.
- [ ] **NET-WIFI-UI-001** — Implement graphical wifi-connect using existing backend, safe credential handling, adapter/scan/security/hidden-network selection, errors/cancel/retry and reboot reconnect tests. [Installer objectives](../architecture/2026-12-17-release-inventory.md)

### Desktop, applications and multimedia

Sources: [November 19](2026-11-19.md), [December 1](2026-12-01.md), [December 15](2026-12-15.md), [December 17](2026-12-17-video-and-desktop.md), [December 21](2026-12-21.md)

- [ ] **DESK-001** — Finish release rootfs/clean-user qualification of dual Waybar, workspace registry and app controls, menu lifecycle/concurrency, polling overhead, session/reboot, rollback and stale-path tests; verify Firefox/Celluloid icon provenance, portable templates and screenshot bindings. Existing baseline desktop functionality is demonstrated; December 21 feature parity and consolidated acceptance remain pending.
- [ ] **WS-ANSIBLE-001** — Evaluate Ansible for reproducible, user-selectable SableLinux workstation provisioning and staging profiles (inspired by IppSec's parrot-build). Compare it with the existing controlled deployment utility using an isolated guest and harmless pilot role; demonstrate audited inputs, SSH authentication, check/diff limits, idempotence, dependency/recipe integration for LFS/BLFS, privilege boundaries, rollback and no credential leakage. Retain existing implementation until comparative acceptance; no general-purpose package manager assumptions or kernel/ISO generation. See [workstation synchronization guide](../../tools/workstation-sync/README.md).
- [ ] **AVAIL-SCRIPTS-001** — Next canonical release: provide an opt-in available-scripts catalog/directory for small standalone utilities (including display wake with explicit device selection and operator-mentioned x/y/z cleanup scripts after identifying and reviewing their actual behavior). Document dependencies, usage, scope, safe failure and applicable tests; do not enable or run cleanup or hardware-specific actions by default. Distinguish optional lightweight utilities from installed services such as Thermal Guardian. [Candidate catalog](../../tools/available-scripts/README.md).
- [ ] **WS-SYNC-001** — Establish interim workstation feature parity kit independent of kernel/ISO generation: audit canonical and target hosts, capture reviewed newer assets and recipes, create feature-specific deploy/rollback and acceptance procedures; extend existing fleet deployment only after reviewed inventory. December 21 Pavilion partial deployment: controller, native GUI builds, Record and Calendar integration, VPN infrastructure, GTK4 framework and libxmlb; remaining Celluloid dependency/build work, final configuration review and consolidated functionality acceptance. [End-of-day checkpoint](2026-12-21.md) [Workstation synchronization guide](../../tools/workstation-sync/README.md). Do not conflate this feature-parity work with the Z890-only cross-boot Git Sync package; consult that package for engineering patterns only. No new fleet Git synchronization utility is implied.
- [ ] **DESK-REC-001** — Capture existing `.screencap`, `sable-screencap-control`, Record Waybar assets and dependencies; region capture with desktop audio has host evidence. Finish duration-default correction verification, timed/manual stop, status, cancellation, duplicate-start and clean-install/optional provisioning tests. [December 21](2026-12-21.md)
- [ ] **DESK-002** — Finish and ship SableLinux Sway Desktop User Manual based on tested controls; qualify Foot navigation settings, Waybar, audio, screenshots, power/session actions, graphical file manager and desktop utilities; validate hardware-neutral audio device selection/persistence.
- [ ] **DESK-003** — Evaluate standardized display idle policy (deferred); preserve accepted always-visible bars and existing desktop behaviors.
- [ ] **BLFS-DESKTOP-CALENDAR-001** — Next rollout: package Sable Calendar and clock integration, exclude personal notes; qualify toggle/dismissal, date/note persistence and unsaved-change handling on clean installation.
- [ ] **BLFS-DESKTOP-FOOT-001** — Next rollout: investigate and develop optional interactive Foot scrollback scrollbar in qualified isolated guest; preserve selection, application mouse reporting, resizing/scaling and navigation; review patch, package and test.
- [ ] **MEDIA-001** — Reproduce DVD extraction toolchain from reviewed sources, capture optical access fix, promote reviewed rip/title helper and test naming, episodic discs, missing media, permissions, interrupted/existing output; review codec/DVD redistribution and exclude user media/keys.
- [ ] **MEDIA-002** — Reproduce Celluloid/libmpv/GTK dependency builds, fix source of malformed include flag and replace transient generated edits; verify source provenance/signatures where available, replay clean builds and test playback formats, audio, seek, fullscreen, chooser and optional installer selected/unselected behavior; verify proposed play shortcut.
- [ ] **MEDIA-003** — Finish multimedia and Ardour release-scope inventory/qualification if selected; Ardour, its controller/button and audio-production dependency group are canonical-Z890-only for current fleet migration, with possible later EliteBook evaluation subject to approval. Working host installations do not imply release inclusion. [December 6](2026-12-06.md)
- [ ] **DESK-BT-001** — Audit Bluetooth drivers/firmware, BlueZ, D-Bus authorization, PipeWire/WirePlumber audio and Sway device management; validate pairing, reconnection and audio on applicable hardware.

### Platform security and local inference

Sources: [November 23](2026-11-23.md), [December 1](2026-12-01.md), [December 8](2026-12-08.md), [Security confinement](2026-12-15-security-confinement.md)

- [ ] **SEC-BOOT-001** — Future (not immediate release blocker): develop signed UKI/Secure Boot profile, key management/recovery/rollback, negative signature tests in OVMF then installer/hardware qualification; evaluate shim and optional TPM measured boot/PCR-bound unlocking separately.
- [ ] **SEC-AUTH-001** — Evaluate native Polkit and graphical authentication agent, local/remote and AI agent authorization boundaries in isolated QEMU; retain working restricted sudo until approved alternative validated.
- [ ] **SL-SEC-PQC-001** — Read-only post-quantum readiness inventory and interoperability/migration plan across SSH, TLS, browsers, WireGuard, LUKS, signing, Git and cryptographic libraries; no automatic crypto changes.
- [ ] **BLFS-SEC-DEVICE-001** — Evaluate least-privilege GPU compute/render and KVM device access while preserving desktop and ROCm functionality.
- [ ] **BLFS-SEC-QEMU-001** — Evaluate reproducible QEMU/libseccomp integration and validate sandbox capabilities.
- [ ] **BLFS-SEC-SYSTEMD-001** — Evaluate systemd seccomp support and service regressions before coordinated platform update.
- [ ] **BLFS-KERNEL-ACCT-001** — Recover authoritative kernel config; evaluate cgroup memory/CPU/PID controls and pressure/accounting requirements.
- [ ] **AI-001** — Qualify isolated guest confinement, optional inference/runtime/backend provisioning and evidence-based GPU/resource validation; maintain engine-agnostic base, no bundled models/credentials/host services. Full guest isolation and release qualification remain open.

### Storage, synchronization and research infrastructure

Sources: [December 1](2026-12-01.md), [December 6](2026-12-06.md), [December 8](2026-12-08.md), [December 20](2026-12-20-pavilion-storage-and-luks.md)

- [ ] **SYNC-001** — Superseded scope (2026-12-21): complete the one-way inventory and migration of remaining required Kubuntu Z890 functionality into canonical SableLinux Z890, using reviewed sources, recipes, data-preservation procedures and acceptance evidence. The cross-boot sable-git-sync package was designed exclusively for the two Z890 OS installations; its historical forward transaction and 86-test evidence is retained, but routine bidirectional repository synchronization and reverse-direction production validation are no longer objectives. Do not deploy it to Pavilion/laptops. Retire Kubuntu only after required functionality and preserved data are verified and the operator separately authorizes retirement.
- [ ] **STOR-001** — Validate encrypted shared research storage lifecycle and native Kubuntu integration, cross-UID/ACL access and independent off-machine backups including metadata/restoration; independent wheelhouse backup and administrative cheatsheet upkeep.
- [ ] **SL-DEV-STORAGE-001** — Complete planned normal encrypted-volume opening lifecycle acceptance; read-only rejection and implementation already remediated. [Defect](../engineering/defects/SL-DEV-STORAGE-001.md)
- [ ] **STOR-002** — Reconcile outstanding research integration evidence (native Kubuntu runtime and shared-data paths, service/runtime portability, Pavilion-to-Z890 radio replication/recovery); verify current deployment instead of repeating completed scientific migrations. Keep Pavilion collection authoritative; no automatic failover.
- [ ] **STOR-003** — Verify restored Pavilion UEFI fallback boot separately when appropriate. Encrypted-root physical experiment was retired; preserve its evidence, do not reopen or make encryption a current mandatory task without approval.

### Thermal Guardian and adaptive installation

Sources: [Thermal Guardian](Thermal-Guardian.md), [Pots maintenance](../hardware/pots-z890-cpu-thermal-maintenance.md)

- [ ] **TG-001** — Inventory native hardware sensors and original Guardian implementation on canonical Z890.
- [ ] **TG-002** — Implement and test reusable hardware discovery engine and local capability profile.
- [ ] **TG-003** — Develop deterministic advisory monitoring and device-specific policy engine.
- [ ] **TG-004** — Integrate desktop warnings, Waybar status and bounded event history.
- [ ] **TG-005** — Implement first-boot discovery, validation, configuration and enablement/rollback.
- [ ] **TG-006** — Qualify on representative physical fleet and QEMU with unsupported/missing sensors.
- [ ] **TG-007** — Integrate optional offline installation, including opt-out and clean first boot.
- [ ] **TG-008** — Qualify canonical reproducible ISO integration and record release evidence.
- [ ] **TG-MAINT-001** — Verify current Pots Guardian protection, frequency limits and extended thermal investigation results; reconcile cooler/CPU health, firmware and persistent hardware-error monitoring as applicable. Host-specific maintenance, not generic policy.

### SableNet Observatory

Sources: [Dedicated journal](SableNet-Observatory.md) — separate project; initial inventory began, no host outputs certified at audit baseline.

- [ ] **SNO-001** — Complete read-only host inventory and threat model (A–E acceptance gates).
- [ ] **SNO-002** — Establish bounded passive baseline and authorized test corpus.
- [ ] **SNO-003** — Define normalized evidence/event/provenance schemas, retention and redaction.
- [ ] **SNO-004** — Compare collection/detection engines, overhead and false positives.
- [ ] **SNO-005** — Build deterministic event classifier and desktop notification prototype.
- [ ] **SNO-006** — Build evidence viewer and non-AI operator safety guidance.
- [ ] **SNO-007** — Integrate optional read-only local inference with evidence citations and untrusted-input boundaries.
- [ ] **SNO-008** — Demonstrate operator-reviewed reversible mitigation in isolation.
- [ ] **SNO-009** — Evaluate authorized multi-host/gateway visibility and security modes.
- [ ] **SNO-010** — Qualify reproducible installation, performance, privacy, usability and recovery; core works without AI.

---
Initial count: 58 outstanding checklist entries; December 21 host-work reconciliation: 60 (two new source-capture/qualification entries, not two new feature implementations). Interim workstation synchronization objective: 61; approved Ansible evaluation: 62; available-scripts catalog: 63. This is a count of grouped work packages, not estimates of effort. Release-blocker priority: SL-CRIT-001 and release privacy/composition/metadata gates, then canonical inputs and ordered release validation; parallel feature research may proceed under its approved scope without bypassing these gates.

### Next kernel/system release — Wireless management

- [ ] **NET-WIFI-TOOLS-001** — Build and validate iw 6.9
  and wpa_cli 2.11 on the canonical Z890 host.
- [ ] Add wireless adapter discovery and access-point scanning.
- [ ] Implement connection-state monitoring without fixed delays.
- [ ] Replace global wpa_supplicant termination with
  interface-specific management.
- [ ] Validate saved network profiles and automatic reconnection.
- [ ] Integrate wireless management with SableNet Observatory.

The existing wifi-connect backend remains operational.
These enhancements are deferred until the next release cycle.
