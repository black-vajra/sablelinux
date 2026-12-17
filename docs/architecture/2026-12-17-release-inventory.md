# Release inventory and installer choices

Engineering objectives adopted 2026-12-17. Implementation pending. [Host journal](../journal/2026-12-17-video-and-desktop.md) · [Starter inventory](release-inventory-seed.tsv)

## Before the next release

Every shipped feature must be traceable to an explicit decision. Inventory the canonical Z890 system, repository, user configuration templates, staging root, live environment and installed target. Host presence alone grants no permission to ship. Review the complete inventory before assembling the release candidate.

1. Enumerate applications and libraries, scripts and dotfiles, helpers, services and timers, firmware and drivers, device access, network tools, desktop entries, icons, schemas, MIME handlers, keybindings, menus, Waybar modules and click behaviors. Include locally compiled and untracked components. Record paths and provenance without copying secrets.
2. Assign stable IDs and dispositions: base, optional, live-only, build-only, excluded or pending review. Record rationale, version, source and checksum, patches, recipe, dependencies, conflicts, file ownership and modes, system versus user scope, defaults, licenses, tests and evidence. Explicitly account for retired and experimental features.
3. Generate build inputs, installer questions and expected file lists from the same reviewed manifest. Resolve shared dependencies once. Record the manifest revision, build environment, resulting hashes, selected IDs and test results. Require review of additions, removals and changed defaults since the preceding release.
4. Block release on unclassified files, missing required assets, unresolved dependencies, leaked host state or unexplained differences. Account explicitly for generated caches and first-boot files. Compare actual live and installed trees to their respective expected lists. Archive the reconciliation report with the ISO checksum.

The TSV is a seed for that audit. Candidate classifications need review. It is incomplete and cannot authorize an ISO build.

## Installer contract

Prepare every offered feature and its runtime dependencies on the installation medium before release. Proposed acceptance baseline: install offline on a clean target without compiling or fetching sources. Keep optional payloads separate from the base target. Show the choices and dependencies before applying them. Record a non-secret selection receipt. If installation fails, identify the failed component, permit retry or rollback and leave no broken launcher.

Example prompt: **Install Celluloid video player?**

- Yes: install the executable, runtime libraries, schemas, desktop entry, icons and per-user Sway/Waybar integration where selected. Refresh caches. Verify launch as a newly created user and play local media. Keep shared dependencies needed by other features.
- No: omit the player-specific payload from the target, including its button, polling command and desktop registration. Verify Foot and Firefox continue working. Offer DVD extraction independently. Selecting playback must not require optical hardware.
- Test base-only, each option alone, combined selections and all supported options together. Boot the installed system without the medium, test a second user and repeat after reboot. Run VM tests and physical checks for optical drives, graphics, audio and Wi-Fi. Keep the test record with the manifest.

## Near-term feature · graphical wifi-connect

Preserve the existing command-line workflow. Inspect the installed script, wireless backend and privilege boundaries on Z890 before implementation. Reuse the existing connection backend so the graphical launcher and CLI agree on connection state.

1. Launch Wi-Fi from the desktop without a terminal. Detect wireless adapters and offer a choice when needed. Display a scanning state, all visible networks, signal and security, plus refresh. Allow manual entry for hidden networks.
2. Select a network. Prompt for a masked password only when required. Treat network names as data, including spaces, quotes and Unicode. Pass credentials through a protected backend interface. Keep passwords out of arguments, logs, shell history, Git and ISO artifacts.
3. Show connecting, authentication, address acquisition and the final connected network. Distinguish association from internet access. Support cancel, retry, wrong credentials, no hardware, blocked radio, empty scans and unsupported authentication. Avoid altering existing profiles on cancellation.
4. Accept only after a normal desktop user can connect to secured and open test networks without typing commands, recover after a failed password and verify the agreed reconnect policy after reboot. Review credential persistence before enabling it.

This is a planned enhancement. No Wi-Fi backend or new graphical toolkit has been selected.
