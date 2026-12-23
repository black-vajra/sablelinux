# SableLinux Thermal Monitoring and Thermal Guardian

Established: December 23, 2026
Status: Planned; diagnostic investigation completed.
Canonical engineering authority: Z890 SableLinux.

## Objective

Provide reliable, hardware-aware temperature and cooling
telemetry across all supported SableLinux installations.

Establish a shared sensor collection infrastructure for
the native Thermal Monitor interface and the independent
Thermal Guardian service.

## Phase 1 — Kernel provenance

- Recover exact running kernel configurations.
- Validate kernel images against canonical artifacts.
- Preserve configuration and source manifests.
- Identify motherboard monitoring controller models.
- Verify physical fan connections where necessary.

## Phase 2 — Kernel monitoring support

Evaluate the following configuration options:

- CONFIG_HWMON
- CONFIG_SENSORS_CORETEMP
- CONFIG_SENSORS_IT87
- CONFIG_SENSORS_NCT6683
- CONFIG_SENSORS_NCT6775
- CONFIG_GIGABYTE_WMI
- CONFIG_IKCONFIG
- CONFIG_IKCONFIG_PROC

Enable additional drivers only after verifying hardware
compatibility and kernel configuration dependencies.

Produce a separately versioned thermal test kernel
through the canonical build pipeline.

Retain the existing working boot configurations.

Validate in QEMU before physical hardware testing.

## Phase 3 — Sensor validation

- CPU package temperature.
- Individual CPU core temperatures.
- Motherboard temperature channels.
- CPU cooler speed.
- Case intake and exhaust fan speeds.
- GPU temperature, junction and memory temperature.
- GPU fan telemetry and power consumption.
- Storage and wireless temperatures where supported.

Map motherboard fan headers to physical fans using
verified observations, not guessed sensor names.

Distinguish missing telemetry from genuine zero values.

## Phase 4 — Native graphical Thermal Monitor

Develop an original GTK application integrated with
the upper Waybar thermal indicator.

Presentation requirements:

- Compact dark interface with SableLinux purple accents.
- Live temperature values.
- Fan speed visualization and RPM values.
- Hardware-aware sensor discovery.
- Explicit status when telemetry is unavailable.
- Click-away and Escape dismissal.
- Consistent appearance across desktops and laptops.

No hardcoded machine-specific sensor inventory.

## Phase 5 — Thermal Guardian

Develop a monitoring service independent of the GUI.

- Shared read-only sensor collection.
- Hardware-appropriate configurable thresholds.
- Persistent event logging.
- Sensor availability and validity checks.
- Warning and critical-state handling.
- Explicitly authorized protective actions.
- Tested failure behavior.
- No unrestricted AI administrative authority.

Automatic fan overrides and protective shutdown
policies require separate engineering validation.

## Acceptance criteria

- Reproducible canonical kernel builds.
- Verified sensor discovery on supported hardware.
- Reliable distinction between unavailable and zero data.
- Validated native graphical interface.
- Independent protective monitoring.
- Documented machine-specific hardware limitations.
- Versioned source, manifests and regression tests.

## Workstation scope

1. Canonical Z890 desktop.
2. HP Pavilion desktop.
3. HP EliteBook laptop.
4. ASUS laptop.

Thermal development is deferred until workstation
synchronization has been completed.

## Implementation checkpoint — December 23, 2026

The native graphical thermal monitor has been deployed on
Z890 and Pavilion.

The interface independently discovers available hardware
telemetry and explicitly reports unavailable measurements.

Graphical presentation is complete for the current prototype.
Kernel sensor-driver coverage remains an outstanding objective.
