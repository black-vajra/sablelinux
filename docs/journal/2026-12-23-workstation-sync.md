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

## Native controls, multimedia and recovery checkpoint

### Desktop synchronization

Z890 and Pavilion received the native thermal monitor,
CPU monitor, memory monitor and graphical volume control.

The existing Sway and Waybar desktop architecture was retained.

The Pavilion's native Chattie client successfully accessed
the Z890 inference engine through authenticated SSH
port forwarding. No local model or inference runtime was
installed on the Pavilion.

### Multimedia engineering

The standalone MPV 0.39.0 build lacked Lua support and
therefore lacked the graphical on-screen controller.

LuaJIT 2.1 was built in an isolated development prefix.
The upstream commit and MPV Meson options were preserved.

The Z890 exhibited the same malformed JACK pkg-config
metadata previously discovered on the Pavilion.

The original metadata was backed up, corrected, and tested
by compiling and executing a JACK linkage probe.

MPV was successfully rebuilt with Lua and OSC support.
Video playback, GPU rendering and PipeWire audio were
demonstrated. Production MPV and libmpv remained unchanged.

### Sable Media Player

A native GTK3 application embedding libmpv video rendering
was developed and installed.

The initial separate-process launcher was superseded by
a single-window architecture with integrated file selection,
playback controls, volume, seeking, fullscreen and closure.

Terminal-state regression testing passed on the Z890.

Canonical source was transferred to the Pavilion, verified,
compiled natively and installed successfully.

The Pavilion build exposed pkg-config discovery problems:
Rubber Band and Vulkan metadata existed under
/usr/lib64/pkgconfig but were not discovered through the
effective search path.

The application compiled successfully using the public
libmpv interface and the verified shared library.

No production libmpv or graphics libraries were replaced.

Pavilion graphical acceptance remains a separate
operator validation following installation.

### Recovery engineering

The Pavilion was booted from Sable-Live and remotely
administered over authenticated LAN SSH.

Its installed EFI, boot and root partitions were backed up
to the separate encrypted research storage on the Z890.

Partclone was used for ext4 filesystems; EFI was imaged raw.
Partition layout, disk metadata and recovery information
were preserved.

The storage-data partition and live USB were excluded.

The operator confirmed successful backup completion and
subsequent Pavilion SSD boot.

The live image contains Partclone and sfdisk under /usr/sbin,
but administrative PATH discovery requires improvement.

### Kdenlive evaluation

Kdenlive 26.08.3 AppImage was downloaded on the Z890.

Execution remains blocked by missing FUSE support and
the libOpenGL.so.0 compatibility interface.

The production Mesa and ROCm graphics stack was not modified.

### Next workstation

Proceed with ASUS hardware inventory and desktop migration
after synchronizing this engineering checkpoint.
