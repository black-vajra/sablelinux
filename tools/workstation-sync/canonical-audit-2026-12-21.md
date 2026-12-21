# Canonical workstation inventory checkpoint — 2026-12-21

WS-SYNC-001, Phase A. Source: operator-supplied Z890 SableLinux audit v0.1 output, kernel 6.16.1-sable-portable-test1. Repository comparison baseline: 8dda6eb21e9548e5677b5f3e6dce056733c72ca4. Evidence establishes file presence, module configuration and sampled service states only; it does not certify every interaction.

## Installed features confirmed

- All 15 listed desktop and 11 audio/video commands present, including Thunar, Fuzzel/Mako, screenshot/clipboard tools, Celluloid, wf-recorder and Ardour.
- Upper Waybar: ten desktop selectors, workspace label, Sway mode, clock, VPN, LAN, audio, CPU, memory, temperature, keyboard, battery and power. Both network modules and thermometer module are present.
- Lower Waybar: Foot, Firefox, Celluloid, Ardour and Record.
- Calendar executable, `.screencap`, `.rip`, screen recorder, `.vpn-stop` / `.vpn-start`, VPN notice/watchdog/recovery and deployment utility confirmed present. Newly identified local-only candidates: sable-ardour-control and sable-screencap-gui. Source capture and dependencies still required.
- Network status helper emits actual WG reachable/lost/down and LAN up/down text, state class and explanatory hover tooltip. It tests relay reachability; LAN detection reports local IPv4 presence, not proof of Internet access. Preserve distinct colors/presentation, hover text and any installed click behavior, avoiding host-specific addresses in portable defaults.
- Existing thermometer helper emits per-chip highest measured temperature and detailed escaped hover text; `--menu` opens a fresh sensors snapshot using Fuzzel, not a continuously updated open menu. Preserve icon, periodic refresh, tooltip, duplicate-menu protection and click action. The current top-bar configuration differs from Git: exact deployed icon/action/polling values require capture. This is not Thermal Guardian.
- WireGuard recovery service active, disabled; user watchdog active, static. SSH, networkd/resolved, PipeWire and WirePlumber active. BOINC client installed but inactive/disabled; not a default deployment. No inference runtime or VPN connectivity test was performed by the audit.
- wpa_supplicant is present under /usr/local/sbin but not on ordinary user PATH. Mako user configuration absent; this does not imply notifications absent. ~/.play absent; no need to assume that shortcut exists.

## Tracked vs installed

13 known source mappings compared by SHA256 of repository bytes and supplied host hashes.

- DIFFERENT: `configs/desktop/sway/config`
- DIFFERENT: `configs/desktop/waybar/config`
- MATCH: `configs/desktop/waybar/style.css`
- DIFFERENT: `configs/desktop/waybar/bottom-config`
- DIFFERENT: `configs/desktop/waybar/bottom-style.css`
- MATCH: `configs/desktop/fuzzel/fuzzel.ini`
- DIFFERENT: `configs/desktop/waybar/sable-window-control`
- MATCH: `configs/desktop/waybar/sable-workspace-control`
- MATCH: `configs/desktop/waybar/sable-workspace-label`
- MATCH: `configs/desktop/waybar/sable-network-status`
- MATCH: `configs/desktop/waybar/sable-power-menu`
- MATCH: `configs/desktop/waybar/sable-sensors`
- MATCH: `scripts/admin/sable-desktop-deploy`

Eight exact matches; five differences. Preserve the running workstation and review divergent source rather than overwrite it from Git. Host-only scripts, assets, service units and dependencies must be captured selectively; private settings/credentials, personal data, media, backup copies and logs must not be published.

## Audit limitations corrected in v0.2

The v0.1 DRM glob included connector names; the reported nine entries cannot be read as nine graphics cards. Filter exact card names. Discover loaded service instances as well as unit files; skip uninstantiated WG template instead of treating it as a manager failure. Expand the explicit inventory for newly identified local controllers and known supplicant paths. Missing /usr/local/bin directory listing does not imply missing individual files. No optical block device was observed at this instant; verify attached hardware independently.

Next: inspect actual upper/lower Waybar bindings and module assets, capture changed configurations and reviewed scripts in a private staging directory, compare secondary audits and develop selectively deployable feature modules with tests/rollback. No kernel/ISO generation.

## WS-SYNC-002 — private asset capture acceptance (2026-12-21)

Canonical host capture ran successfully as the ordinary user from commit 2a276304daecc0e47e56d7f3ee15db356c30bfd7. Operator output: 29 private files captured (eight mapped matches, six mapped differences and 15 unmapped assets), three compiled binaries recorded by hash but not copied, one optional Mako configuration absent. No deployed files, services or repository working tree changed. This is capture acceptance, not source review or deployment acceptance.

- Mapped differences: Sway config, upper Waybar config, bottom Waybar config and CSS, MIME defaults and window controller. MIME defaults are the sixth difference beyond the initial 13-file comparison.
- Unmapped candidates: Foot config, Ardour controller, Record controller/CLI, DVD rip script, VPN watchdog/recovery and start/stop scripts, Wi-Fi CLI, Celluloid/projector icons and system/user WG service definitions.
- Compiled helpers requiring reviewed source and build recipes: sable-calendar, sable-screencap-gui and sable-wg-notice. Do not distribute the captured host executables as authoritative source.
- Review the six differences locally against the capture commit before selecting configuration fragments. Review newer scripts, image provenance, dependencies and unit permissions separately. Never publish the private capture in bulk. No kernel/ISO changes.

## WS-SYNC-003 — six-file diff review

All six hashes verified on Z890. Classifications and isolated candidate overlay fragments are recorded in [desktop reconciliation](profiles/desktop/README.md). Reconstructed window controller exact SHA256 match to installed source. HDMI wake binding stays host-specific; generated MIME handler is not portable. Remaining source/build review, icon provenance, target audits and deployment acceptance are open.
