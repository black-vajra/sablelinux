# Workstation Synchronization — December 23, 2026

## Canonical engineering checkpoint

Canonical host: Z890 SableLinux.

Previous desktop source checkpoint: 4faf72a.

The canonical desktop source repository was committed
and pushed to the development branch.

The Pavilion repository was established from a verified
canonical Git bundle. The desktop source manifest passed
integrity verification.

## Pavilion desktop migration

Completed and operator-verified:

- Native GTK Applications popup.
- Native GTK Layout popup.
- Dynamic individual-window taskbar.
- Focus, hiding and restoration controls.
- Compact 26-pixel lower Waybar.
- Existing upper Waybar preserved.
- Applications icon assets verified by checksum.
- Applications popup compiled natively on Pavilion.
- Ardour favorite and dispatcher action excluded.
- Layout popup executable matched the canonical hash.
- Taskbar scripts matched the canonical hashes.

All previously installed desktop applications remain
available.

The default tabbed workspace configuration remains
pending on Pavilion.

Automated VPN recovery remains excluded.

## Thermal monitoring investigation

Investigated both running installations.

Z890:
- Intel Core Ultra 5 245K.
- Gigabyte Z890 AORUS ELITE X ICE.
- BIOS F19.
- Kernel 6.16.1-sable-portable-test1.
- ACPI, AMDGPU and wireless sensors available.
- CPU package and individual core temperatures absent.
- Motherboard fan telemetry absent.
- AMDGPU fan telemetry reports zero RPM and zero PWM.
- Physical GPU fan operation requires further verification.

Pavilion:
- Intel Core i3-8100.
- HP motherboard 843B.
- Kernel 6.16.1-sable-beta1-test1.
- Only ACPI thermal readings available.
- CPU package and individual core temperatures absent.
- Motherboard fan telemetry absent.

Both processors advertise digital thermal sensing
capabilities.

Neither installation contains the inspected monitoring
drivers as discoverable modules or recorded built-ins.

Historical kernel configurations dating to July 2026
explicitly disable coretemp, IT87, NCT6683, NCT6775
and Gigabyte WMI support.

The preserved canonical Pavilion beta1 configuration
confirms these omissions.

Exact Pavilion boot-image hash comparison was not
completed. Exact running Z890 configuration recovery
also remains pending.

The evidence indicates a shared kernel monitoring
configuration deficiency. Physical fan wiring and
GPU telemetry remain separate unresolved questions.

No kernel, firmware, fan control or boot configuration
changes were performed during this investigation.

## Deferred development

Thermal monitoring improvements have been promoted
to a dedicated engineering objective.

See docs/objectives/thermal-monitoring.md.

## Remaining workstation synchronization

- Establish tabbed workspace layout as Pavilion default.
- Validate remaining desktop application functionality.
- Deploy Chattie as a remote inference client.
- Retain Z890 as the sole inference compute host.
- Begin EliteBook and ASUS desktop migrations.
- Evaluate Ardour individually on both laptops.

No local inference engine or model weights are required
on the secondary workstations.
