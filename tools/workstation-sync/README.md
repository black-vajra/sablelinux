# SableLinux Workstation Synchronization — inventory and deployment guide

Proposed interim side-objective: 2026-12-21. No kernel, ISO or bootloader changes. Canonical authority: Z890 SableLinux. Secondary targets: EliteBook, Pavilion, ASUS. This is the initial audit kit, not a complete installer. Repository evidence is current to 045a995; host functionality must be verified independently.

## Purpose

Bring existing installations to agreed feature parity without imaging the canonical machine. Package reviewed user scripts, configuration fragments, application recipes and feature-specific dependencies. Adapt hardware-dependent settings and maintain distinct user credentials and application data. A feature may be present, missing, different, hardware-inapplicable, intentionally declined or not yet verified. File presence is not functional acceptance.

## Inventory checklist (observed or documented on Z890)

| Group | Functions to inspect and test | Available source / evidence |
|---|---|---|
| Sway | Dual persistent bars; numbered desktops, names, workspace create/select/remove with safeguards; keyboard move/select; tiling/floating/fullscreen/scratchpad; Fuzzel launcher; Mako notifications; lock/idle; screenshot full/region/clipboard | configs/desktop/sway/config, configs/desktop/fuzzel/, configs/desktop/waybar/sable-workspace-control; Nov 19, Dec 1 journal |
| Top Waybar | Workspace indicators and manager, clock, CPU/memory, thermometer icon and per-chip temperature summary, detailed hover tooltip and click-to-open Fuzzel sensor snapshot, audio mute, LAN/WG status, keyboard/battery where applicable, power menu (screen lock, log off, reboot, shutdown) | configs/desktop/waybar/; Nov 19, Dec 1 journal |
| Bottom Waybar | Foot/Firefox launch/hide/restore/focus per workspace; fixed labels, tooltips, state shading; Celluloid same controls, Ardour launcher and Record button | Tracked bottom-config has Foot/Firefox only; Dec 17 and 21 journals, Ardour host report. Capture recent installed additions separately. |
| Terminal / files | Foot scrollback and navigation, mouse wheel, full/region screenshots, clipboard, Thunar, MIME defaults | docs/user-guide/sway-desktop.md, configs/live/mimeapps.list; verify Foot config and graphical file management |
| Calendar | Sable Calendar v0.6.2, click clock opens/toggles, note persistence, unsaved-change handling | Dec 15 journal; capture source/recipe without notes |
| Playback | PipeWire/WirePlumber audio, HDMI/hardware audio selection, mpv, Celluloid 0.29, media controls and app icon | Dec 17 journal; reproduce dependencies and portable integrations |
| DVD extraction | `~/.rip`, private FFmpeg/DVD libraries, title helper, custom naming, optical permissions | Dec 17 journal; capture recipes and scripts, only offer with an applicable drive |
| Record | `.screencap`, sable-screencap-control, region capture, audio, output, timer and stop, projector icons | Dec 21 journal; capture source; verify duration default, graceful stop, output and single worker |
| Audio production | Ardour 9.11 and launcher, JACK/LV2/PipeWire interfaces | Dec 18 host work, not yet captured in BLFS journal; verify installed executable, source and dependencies |
| Networking | wifi-connect CLI, Ethernet, WG split tunnel, actual relay-reachability status, VPN/LAN indicator text and hover messages, LAN/SSH, watchdog, recovery, .vpn-stop/.vpn-start | Nov 26, Dec 1, Dec 19, Dec 21 journal; newer control source not yet archived. Unique peer keys/credentials/configuration on each target. |
| Admin | sable-desktop-deploy, Git sync, research open/close/guard, validated tar/ACL support, backup procedures | scripts/admin/, tools/git-sync/, tools/maintenance/, docs/administration/CHEATSHEET.md; role-selective |
| Optional engineering/research | QEMU/KVM, ROCm/llama.cpp, scientific Python and Rubin workloads, GoGoMusic | Existing host work; don't replicate collection authority, model files, research data or Z890-only compute settings unintentionally. |

This table is an initial reconciliation, not an exhaustive installed-host list. The running host may contain undocumented scripts, profiles and buttons. Planned features including Thermal Guardian, graphical wifi-connect, interactive Foot scrollbar, Bluetooth work, Polkit and SableNet Observatory are not parity requirements. BOINC policy is host-specific; do not infer it is a canonical baseline component.

## Phase A — read-only inventory

From each target user's existing checkout (start on Z890):

    python3 tools/workstation-sync/audit.py

To keep a private local report:

    umask 077
    python3 tools/workstation-sync/audit.py > "$HOME/workstation-audit-$(hostname).txt"

The report includes host/kernel, known executables, hashes of explicit files (including the screen-recording GUI and Ardour controller), Waybar module names, service states, capability counts and local script basenames. See the [canonical audit checkpoint](canonical-audit-2026-12-21.md). It does not print file contents, credentials, IP addresses or logs or connect to the network. Names can still reveal private workflow details; inspect before sharing, do not commit raw reports. Run without sudo. Missing PATH entries, inaccessible files, JSONC/included modules and unavailable service managers require manual review. Do not mistake file hash equality or a process state for test results.

## Phase B — assemble the reviewed portable kit

1. Inspect actual canonical output, reconcile against this inventory and the source repository. Capture only reviewed scripts, licensed icons, configuration fragments and package recipes (no personal files/notes, history, private keys, WireGuard profiles, host IDs, device-specific paths, backups, recordings or model weights).
2. Give each feature an ID, target scope, dependency list, source revision/hash, installation instructions, test steps and rollback. Detect differences rather than blindly overwrite. Each target may decline or lack hardware. Preserve existing Sway outputs/device settings and networking.
3. Extend the existing [fleet desktop deployment](../../docs/engineering/fleet-desktop-deployment.md) utility for approved modules. It currently extracts and installs only selected Sway bindings, upper Waybar workspace modules/CSS and workspace/window/network controllers; it does not install the whole newer workstation. Do not run the old profile installer indiscriminately; it overwrites target configs and defaults to the historical pepper username.
4. Plan/dry-run, back up selected target files, install in bounded groups, test locally after session restart, verify retry/idempotence/rollback, and record each target's results. Deploy only after operator review.
5. Later use the same explicit feature manifest as input for the optional ISO installer. No generation is required to complete this workstation project.

## Phase C — confirmation

Check each applicable group above using actual operations: workspace create/rename/delete, two-workspace app launch/hide/restore, VPN and LAN indicator text/colors/hover details and any actual installed click behavior, thermometer icon/summary/hover and click sensor menu (fresh snapshot), audio selection/mute, screenshot and clipboard, calendar open/save/dismiss, local media playback, DVD (if supported), short Record recording and graceful stop, independent network indicator and deliberate VPN stop/monitored start under approved conditions, graphical restart/reboot, and rollback. Do not deliberately disrupt active research or remote sessions; test networking with local access and user approval. Preserve logs privately and record sanitized conclusions and source hashes.

## Optional provisioning engine evaluation — WS-ANSIBLE-001 (approved 2026-12-21)

Evaluate Ansible as a tool for reproducible role-based workstation staging and provisioning, inspired by [IppSec/parrot-build](https://github.com/IppSec/parrot-build). It is a candidate engine, not an approved dependency or replacement for the current deployment utility. Reuse the feature manifest, available SSH access, Python, explicit source/recipe and rollback policies. Account for LFS/BLFS package builds; do not assume apt/dnf or blindly capture an entire host. Begin with a harmless role on an isolated guest; test check/diff coverage, explicit privileged boundaries, secret handling, idempotence (second application no unintended changes), failure/rollback and configuration parity. Compare results to the existing selective deployment tool. Future users may choose/share reviewed workstation profiles without distributing private host state or a new ISO.

## Canonical private source staging — WS-SYNC-002

From the canonical Z890 checkout as the desktop user:

    python3 tools/workstation-sync/capture.py

The script makes a new mode-0700 capture directory under the user's home, copies allowlisted readable text configurations/controllers and known local icon assets into private non-executable files, hashes them, records original modes and compares mapped paths against the checked-out Git commit. Candidate WG unit fragments are inspected without changing any services. Unreadable, binary, symlinked or unexpected sources are reported for review; do not work around safeguards by using sudo. The resulting candidate files may contain machine-specific paths, private network information or credentials embedded in script/config text. **Never commit or upload the entire staging directory.** Review/redact every item first. The printed report includes only asset names, sizes, hashes, modes and statuses; review names before sharing. This is preparation for source reconciliation, not installation. Personal notes, movies, credential stores, private keys, VPN profiles, caches and backup files are never intentionally gathered.

Next: review the captured inventory, select portable sources, compare the same read-only audit on the secondary hosts, then implement and test approved deployment modules. The deployable portable kit cannot be certified before comparing the actual inventories and reviewing the newer host-only assets.

## Current fleet scope

Pavilion is the first target for everyday desktop synchronization. Preserve working desktop-specific HDMI wake on Z890 and Pavilion without propagating its binding to laptops. Ardour and its audio-production group are strictly excluded from all secondary deployment for now, including Pavilion and EliteBook; any later EliteBook adoption must be authorized separately. See [profile scope](profiles/desktop/README.md) and [available-scripts objective](../available-scripts/README.md).
