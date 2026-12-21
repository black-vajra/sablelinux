# WS-SYNC-003 — Desktop source reconciliation

2026-12-21. Operator-provided six-file diff at source capture commit 2a276304daecc0e47e56d7f3ee15db356c30bfd7; all six staged hashes independently checked on Z890. Candidate portable changes below are isolated under tools/workstation-sync — not part of release defaults, not an installer and not deployed.

| Asset | Review decision |
|---|---|
| Sway config | Preserve the existing local Super+Shift+O wake shortcut, but do not deploy hardcoded HDMI-A-2. Hardware-dependent optional wake target needs separate detection/operator selection. |
| Upper Waybar | Portable Calendar clock toggle, only when the Calendar is installed and tested. Preserve all existing indicators, time zone and target configuration. |
| Bottom Waybar | Add selectable Celluloid, Ardour and Record module fragments, use quoted $HOME for command paths instead of /home/sable. Merge into target-specific configuration only after prerequisite checks. |
| Bottom CSS | Preserve visual styles and recording states; substitute target icon URIs, derive installed Ardour icon path. Don't distribute unreviewed icons or unresolved templates; only include selected module blocks. |
| MIME defaults | Keep release-neutral firefox.desktop/thunar.desktop defaults. Do not copy browser-generated userapp identifier or accidental image/png and text/plain browser defaults from this personal session. Preserve existing target preferences. |
| Window controller | Exact reviewed two-change candidate adds Celluloid and fixed button labels while preserving tooltip status. Reconstructed SHA256 matches deployed Z890 (2b6b08809cee221f6937bcc4d87a1a4447cf1351ac028cbf95f6220a12715767). Syntax check passed in review environment; deployment and behavior tests pending. The /usr/bin/celluloid executable is a selection prerequisite, not a universal default. |

## Candidate inputs

- `sable-window-control` — exact reconstructed candidate, install only after target review.
- `modules.json` — portable overlay fragments, not a complete Waybar config. The requires entries are human-readable prerequisites, not automated assertions.
- `bottom-additions.css.in` — template for selected modules. Resolve all icon URI tokens against approved per-user asset destinations and installed applications. Preserve existing peer layout/style and never replace an entire target config blindly.

Review the privately staged Ardour and recorder controllers, CLI, Foot config, WG scripts/units and wifi-connect before promotion. Locate canonical source/build recipes for Calendar, recorder GUI and WG notice; review icon provenance (Celluloid, projector pair, Ardour installed icon). The existing sensor and LAN/WG indicators already match Git. Preserve their actual module bindings, CSS, tooltip text and sensor menu, not only script binaries.

Next: bounded desktop source review and comparable target audits. No automatic deployment or Ansible installation authorized by these candidate assets.

## Operator scope clarification — 2026-12-21

- The existing HDMI wake binding works on Z890 and Pavilion; preserve both installations unchanged. Do not deploy the binding to laptops. A standalone display wake candidate is cataloged in [available scripts](../../../available-scripts/README.md) for the next release, no automatic activation.
- Ardour, its controller/button and audio-production dependencies are Z890-only during this migration; Pavilion and laptops are excluded. A later EliteBook evaluation is a separate decision. The preserved Ardour source is in canonical-only/, not the secondary payload. Explicit secondary module order omits Ardour; do not render its CSS on secondary hosts.
- Recorder CLI/controller and Foot configuration are captured exactly from the supplied source review; syntax checks only. The Record GUI remains blocked on reviewed source/build recipe and functional acceptance. Do not replace the working Z890 implementation. Preserve target-specific Foot settings until reviewed.
- Scope ordinary desktop functionality and selected media to the Pavilion first. Compare the target before choosing installs or changing services; no kernel, ISO or research changes.
