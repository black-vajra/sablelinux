# ASUS Touchpad Recovery — 2026-12-26

## Hardware

- ASUS Q503UA
- Hostname: sable-asus
- Running kernel: 6.16.1-sable-beta1-test1

## Historical investigation

Repository records and the May 10, 2026 liveroot archive
were examined. Earlier successful touchpad operation
could not be conclusively established.

## Verified findings

- Atmel USB touchscreen (03eb:8a78) works independently.
- ELAN0100 ACPI device is active (status 15).
- ACPI path: \_SB_.PCI0.I2C1.ETPD
- Legacy ETD0108 PS/2 device is inactive (status 0).
- i8042.nopnp exposed AUX ports but did not detect a touchpad.
- Intel Sunrise Point-LP I2C controllers 8086:9d60
  and 8086:9d61 had no bound drivers.
- Required Intel LPSS, Sunrise Point pinctrl and
  native ELAN I2C drivers were absent from Beta1.

## Implementation

Added canonical kernel profile:

    asus-touchpad-test1

The profile inherits Beta1 and enables:

    CONFIG_X86_INTEL_LPSS=y
    CONFIG_MFD_INTEL_LPSS=y
    CONFIG_MFD_INTEL_LPSS_PCI=y
    CONFIG_PINCTRL_INTEL=y
    CONFIG_PINCTRL_SUNRISEPOINT=y
    CONFIG_MOUSE_ELAN_I2C=y
    CONFIG_MOUSE_ELAN_I2C_I2C=y

Existing DesignWare platform I2C, GPIO ACPI,
HID multitouch and I2C HID ACPI support retained.

No upstream kernel source patches required.

## Validation

- ASUS-TP-012: script implementation and syntax PASS
- ASUS-TP-013: real-Kconfig regression PASS
- ASUS-TP-014: configuration delta audit PASS
- ASUS-TP-015: Beta1 and Realtek regressions PASS
- ASUS-TP-016: Realtek configuration comparison PASS

Beta1 configuration SHA256:

    32211e6e369574710ed74a0d7deaa0ccecf74d6448d3e3eb8a80ef7fcfa27383

Realtek configuration SHA256:

    f76ad4d6fb8aad68fd20123307e387f3b8abe49f4e83de2f36cccc05fd739138

ASUS candidate configuration SHA256:

    f162c669d60ec66a00486063c1a63cac7cf6b5b77471c91eabfcfa504363bd84

## Outstanding validation

- Canonical kernel preparation and compilation
- QEMU boot regression
- Non-destructive ASUS candidate deployment
- Intel LPSS PCI driver binding
- ELAN I2C device enumeration
- Touchpad event generation
- Sway touchpad functionality
- Existing touchscreen, wireless and audio regression

Physical touchpad recovery remains unverified.
The existing bootable kernel must be preserved.
