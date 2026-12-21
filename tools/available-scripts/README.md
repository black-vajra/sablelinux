# Available scripts — next release candidate catalog

Objective AVAIL-SCRIPTS-001, operator-approved 2026-12-21.

This catalog is intended for small, optional utilities users can discover and execute deliberately, without a large installation or automatically enabling a daemon. The final release location, packaging convention and selection interface are pending. The files here are candidates and not automatically deployed or installed by the current installer.

| Candidate | Status | Notes |
|---|---|---|
| wake-display.sh | Source candidate; physical validation pending | Sway only, no privilege escalation. Explicit output name, e.g. HDMI-A-2 on a compatible setup. Existing Z890 and Pavilion wake bindings stay unchanged; no laptop deployment. |
| x, y, z cleanup utilities | Inventory/review pending | Operator mentioned existing cleanup scripts. Identify actual names, scope, source, dependencies, deletion behavior and safe failure before including. No cleanup execution or implementation authorized here. |

Example: `sh wake-display.sh HDMI-A-2`. Inspect actual outputs with `swaymsg -t get_outputs`; do not assume output identifiers. No automatic Sway key binding. This utility powers on a named Sway output, not the whole computer. Validate with a known connected device, and preserve existing working configurations.

Small standalone utilities are distinct from hardware discovery, persistent services such as Thermal Guardian, or advanced optional application profiles. Review provenance, safe behavior, permissions and dependencies; catalog only documented, tested assets and explicit user invocation. Do not automatically run destructive or host-specific operations.
