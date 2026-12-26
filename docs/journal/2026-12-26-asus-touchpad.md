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

## Successful hardware validation

Date: 2026-12-26

Status: COMPLETE

Kernel: 6.16.1-sable-asus-touchpad-test1
Candidate: 20261226T181223Z-3bf2b56-linux-6.16.1-asus-touchpad-test1

### Build and validation

- ASUS-TP-017: Canonical preparation PASS.
- ASUS-TP-018B: Kernel compilation PASS.
- ASUS-TP-020: Three artifacts and 76 module files verified.
- ASUS-TP-022: QEMU/KVM kernel smoke test PASS.
- QEMU evidence: /srv/sablelinux/testing/kernel-smoke-Ef0u4yEQ
- ASUS-TP-024 through 026: Transfer, checksum verification
  and non-destructive installation PASS.
- ASUS-TP-027: Physical hardware boot and operation PASS.
- ASUS-TP-028: Candidate promoted to default boot entry.
- ASUS-TP-029: Persistent boot verification PASS.

### Verified hardware operation

Both Intel Sunrise Point-LP I2C controllers now bind
to intel-lpss:

    0000:00:15.0 [8086:9d60]
    0000:00:15.1 [8086:9d61]

Registered input devices:

    Elan Touchpad
    Atmel

Physical touchscreen and touchpad operation confirmed.

Both devices remained registered following a normal reboot.

The experimental i8042.nopnp parameter is unnecessary
and absent from the validated kernel command line.

### Deployment

Canonical artifacts were transferred from Z890 using
the established sable-asus-lan SSH alias (port 2269).

Candidate kernel:

    /boot/sablelinux-asus-touchpad-test1/vmlinuz

Candidate modules:

    /lib/modules/6.16.1-sable-asus-touchpad-test1/

Independent EFI loader:

    /boot/efi/EFI/SableLinux-ASUS-TP/GRUBX64.EFI

Persistent EFI configuration:

    BootCurrent: 0000
    BootOrder: 0000,0001

Original Beta1 fallback preserved and checksum verified:

    /boot/sablelinux-test/vmlinuz
    /boot/efi/EFI/BOOT/BOOTX64.EFI

### Repository improvements

- 3bf2b56: Intel LPSS and ELAN I2C kernel profile.
- 1133311: ASUS candidate support in QEMU smoke harness.
- 6705e3a: Harden BusyBox validation against premature
  pipeline termination.

### Future release integration

The ASUS touchpad recovery objective is complete.

Retain this configuration in future portable kernel
profiles and evaluate its integration into the unified
release kernel alongside validated Realtek support.

Full release-image regression and broader hardware
validation remain separate release engineering tasks.

### Kernel artifact SHA256

```
f162c669d60ec66a00486063c1a63cac7cf6b5b77471c91eabfcfa504363bd84  config-6.16.1-sable-asus-touchpad-test1
c7785cb8b46f4ff23b3d99c0d3fe73afb78fc17c86612e18f6c4995ca7945d59  System.map-6.16.1-sable-asus-touchpad-test1
6f637390196d6daf49185949f86c302dc81ca6c9dd61c96536f96df7f506fb72  vmlinuz-6.16.1-sable-asus-touchpad-test1
```

### Transfer package SHA256

```
29c3a11952947235fdba8d1e92430929ac6262fff42b0559cff0807fdec12c2d  6.16.1-sable-asus-touchpad-test1.tar.gz
```

### EFI loader SHA256

```
cd1346fed7bc810c4edbb0484930850aeb2edf26353bbb91f61309376c40db02  asus-touchpad-test.efi
```

### Validated standalone GRUB configuration

```
set default=0
set timeout=0

menuentry "SableLinux ASUS Touchpad Test" {
    search --no-floppy --file --set=root /sablelinux-asus-touchpad-test1/vmlinuz
    linux /sablelinux-asus-touchpad-test1/vmlinuz root=PARTUUID=a19c36d5-6074-442f-9a53-8383bf98f67b rootfstype=ext4 rootwait ro
}
```
