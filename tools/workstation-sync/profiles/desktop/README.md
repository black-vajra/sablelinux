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


## Pavilion deployment checkpoint — 2026-12-21

Target sable-hp, kernel 6.16.1-sable-beta1-test1, administrative user sable. Canonical source host remains Z890. No new kernel/ISO. Ordinary desktop tools only; Ardour excluded.

- Window controller installed from reviewed candidate, exact source/destination SHA256 match. Formal interactive acceptance pending.
- Three original canonical C sources recovered locally and transferred as private source inputs, checked by SHA256, and built on Pavilion. Record GUI and WG notice built with GTK3; Calendar additionally needed the gtk-layer-shell-0 pkg-config flags (installed version 0.9.0) and wayland-client. All three built and linked successfully. Compile command pattern: gcc -O2 -g -Wall -Wextra $(pkg-config --cflags PACKAGES) SOURCE -o OUTPUT $(pkg-config --libs PACKAGES). These are successful target build settings, not binary-reproducibility proof or a published source package.
- Source SHA256: Calendar deafb0d94be124c50d3a6d19b76696535b00e3354e5ca546d4c8707f2cc7e70a; recorder GUI c4e2db21f4a8bd1d483688cdc3c8f0541addf043aad0573f8fc28c1a60877c19; WG notice 21c88c52e03dbc46b0f3194c6148c4334e5dd4c1e39778117d3c4c5b347b771c. Installed target binaries: Calendar 864c99c90bbf48e8332fb818448b59c873e5a356597b53b1dfe3b560343024d5; recorder GUI 67ad4779c17d413529d413be6c7b5ff68c589256bcb6ee0847a4a421d3d0633a; WG notice b6bc73031a9e0fb16841854fc9e015baf060708da63bafa6240e4700bb63e3c3. Review and package sources separately.
- Recorder controller and CLI match canonical SHA256. Both canonical projector PNGs transferred privately for local use; release redistribution/provenance review remains open. Record controller returned idle JSON. Original lower bar disappeared during first integration/reload attempt; exact cause not established. Restored working configuration and relaunched lower bar through Sway. Independent Record test button visible with upper and lower bars running. Operator reported proceeding to permanent integration and Calendar activation; formal interactive acceptance and final process/config audit deferred at operator request.
- Waybar change policy: preserve working config/CSS and process identity; generate candidate files separately, launch isolated nonexclusive test bar using distinct paths, verify visual rendering and expected controller state, merge only selected modules into current target config, stop only affected production bar and relaunch through Sway, restore backup on process-start failure. Never blindly signal or kill all Waybar processes. A living process is not sufficient evidence of correct visual rendering. Manual visual confirmation remains necessary even when process-level rollback is automated.
- WireGuard desktop watchdog and static user service installed with canonical hashes. Adapted root recovery service and both manual controls from wg-z890 to client1; relay 10.0.0.1 verified reachable via client1 and recent handshake; Pavilion ping supports the exact canonical -c 1 -W 2 invocation. Root recovery installed as root-owned executable and service; daemon reload completed. Target wg-quick@client1.service remained enabled and active, recovery loaded/inactive/disabled, desktop watchdog not started. No credential/config copying or new sudo authorization. Manual stop suspends recovery and desktop notification before disconnect; manual start starts them after the connection. Deferred activation and intentional-disconnect/restart tests until consolidated acceptance and the movie transfer is no longer at risk.
- Existing Git Sync v0.2.0 candidate is specific to Z890 dual-boot (host identity, filesystem UUID, mountpoint and cross-UID assumptions) and its shipped launcher is inspection/dry-run only. Do not install that configuration on Pavilion. LAN/Git remote fleet synchronization is a separate design and validation task.


## 2026-12-22 · Pavilion multimedia and desktop checkpoint

- Celluloid 0.29 and remaining framework dependencies built on Pavilion from canonical hash-checked source archives. Exact canonical executable SHA256 matched. The malformed JACK pkg-config metadata was isolated and corrected, and a fresh Celluloid Meson build passed without generated-file edits. Details: [video/desktop journal](../../../../docs/journal/2026-12-17-video-and-desktop.md).
- Generated Celluloid PNG from the installed application SVG; preserved original lower config/CSS, prepared candidate separately, tested isolated button with production bars running. Operator verified test button visual rendering and launch. Targeted replacement passed operator visual confirmation; final process inventory shows unchanged upper Waybar PID and new lower production process. Lower modules ordered Foot, Firefox, Celluloid, Record. No Ardour added. Consolidated functional acceptance (including playback/audio, Record, Calendar, workspace behavior, passive network and thermal tooltips) remains pending.
- Final command inventory confirmed all selected executables except notify-send, which remains missing; do not claim complete parity yet. Root filesystem had 245 GiB available, separate movie storage 23 GiB free. No deletion authorized.
- Operator deliberately retired VPN automatic recovery and desktop warning for this target after recurring outage; both units inactive/masked, independently started WireGuard active/enabled, fresh handshake and 3/3 relay replies. Retain passive indicators and LAN SSH. Do not deploy or start helpers pending separately authorized qualification. [Network journal](../../../../docs/journal/2026-12-21-network-privacy-engineering.md).
