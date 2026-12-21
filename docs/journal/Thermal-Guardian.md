# Thermal Guardian — SableLinux hardware-aware installation

Date: 2026-12-21
Status: APPROVED OBJECTIVE — implementation and qualification pending.
Target: next coordinated SableLinux ISO build (subject to release gates; no release date implied).
Canonical engineering and release authority: Z890 SableLinux.

## Objective

Develop a native, optional, hardware-aware thermal monitoring and warning service for SableLinux. Use this as the first concrete experiment in an installer that discovers the target machine's capabilities and configures selected features accordingly, rather than assuming the target belongs to the existing validation fleet.

The [Pots thermal maintenance record](../hardware/pots-z890-cpu-thermal-maintenance.md) documents the original Kubuntu Thermal Guardian and a successful autonomous emergency shutdown on November 28. It is useful design evidence, not proof of a deployed SableLinux implementation. Its host-specific frequency guard, sensor mapping and shutdown policy must not become generic distribution defaults. Verify the actual SableLinux installation before implementation; the recent inventory established the presence of sensors, not a working Guardian.

## Architecture

- **SableLinux Hardware Discovery Engine (SHDE):** read-only enumeration of CPU/GPU/storage identities, drivers, available hwmon sensors, thermal zones and supported capabilities. Generate a versioned local profile. Resolve stable device identities across reboots rather than relying on hwmon numbering. Report absent, ambiguous and unsupported capabilities explicitly.
- **Thermal Guardian:** deterministic monitoring, sensor-specific policies, trend and sustained-threshold detection, hysteresis/debouncing, deduplicated desktop alerts and bounded structured event history. Prefer validated device limits and supported kernel sensor attributes; preserve units, source, confidence and policy provenance. Never guess universal safe limits, treat missing readings as normal, or override kernel/firmware protection.
- **Desktop integration:** Waybar summary plus native warnings with component, reading, relevant policy, reason and diagnostic guidance. Monitor without a graphical session; present notifications in the user's session when available. No AI dependency.
- **Installer:** integrate with the reviewed release manifest and offline optional payload contract in [release inventory and installer choices](../architecture/2026-12-17-release-inventory.md). Discover capabilities in the live environment, allow explicit selection or refusal, provision only approved assets and dependencies, record non-secret selections, then rediscover and validate on first boot of the actual installed kernel. Enable only on successful configuration. If no sensors are supported, report that limitation without breaking installation or boot. Opting out leaves no Guardian-specific daemon or desktop indicator.
- **Safety boundary:** initial version observes and advises only; no autonomous shutdowns, fan or frequency changes, invasive probing or unreviewed privileged actions. Any future mitigation requires separate explicit approval and safety validation. Existing platform protections stay intact.

SHDE is a reusable distribution component, deliberately separated from Guardian. Future consumers may include graphics, local inference, power management, networking, virtualization, BOINC, storage and audio; these are architectural possibilities, not newly authorized implementations.

## Work packages and acceptance

| ID | Objective | Acceptance evidence |
|---|---|---|
| TG-001 | Inventory canonical host sensors, drivers, dependencies and existing Guardian assets | Read-only inventory, identified sensors and gaps; no inferred installation status |
| TG-002 | Implement reusable discovery engine and schema | Stable identification, repeatable profiles, missing/ambiguous sensor fixtures, sanitized output; no hardware mutations |
| TG-003 | Build monitoring daemon and policy engine | Validated sensor-specific rules, synthetic warning/recovery tests, stale/missing sensor handling, bounded resource use and logs |
| TG-004 | Integrate Waybar and session notifications | Warning, recovery, acknowledgment/deduplication and session restart tests; daemon works headlessly |
| TG-005 | Implement first-boot discovery and configuration | Clean-install and changed-hardware tests, explicit failure diagnostics, idempotent repeated discovery, enable/disable and rollback |
| TG-006 | Validate representative hardware | Z890 Intel/AMD GPU, EliteBook AMD, Pavilion Intel, ASUS if available; QEMU absence-of-sensors fixtures; no deliberate overheating |
| TG-007 | Optional offline ISO installer integration | Selected and unselected paths, dependency resolution, first boot and reboot, release-tree reconciliation |
| TG-008 | Qualify canonical reproducible release integration | Appropriate tiers of QEMU/OVMF/qcow2/physical validation, versioned assets, manifest, hashes, acceptance results and rollback |

## Release and change management

All authoritative code, package builds, tests and release artifacts originate on Z890 SableLinux. Secondary hosts are validation targets. No changes to production services or hardware controls are authorized by this documentation. Keep personal logs, machine identifiers and historical private configuration out of distribution images. Link implementation commits and acceptance records here; track remaining work in [Outstanding Objectives](Outstanding-Objectives.md).

Next: TG-001, with current runtime inventory and review of the original implementation before adopting reusable components.
