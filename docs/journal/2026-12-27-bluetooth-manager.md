# Z890 Bluetooth Manager — December 27, 2026

## Platform

- Canonical host: Z890 SableLinux
- Kernel: 6.16.1-sable-bluetooth-test1
- BlueZ: 5.85
- PipeWire: 1.2.7
- WirePlumber: 0.5.8
- GTK3: 3.24.43
- Sway: 1.10

## Application

Native C/GTK3 application using BlueZ D-Bus interfaces
and PipeWire audio controls through pactl.

Supported functions include adapter power, discovery,
pairing, connection, disconnection, trust management,
device removal, audio output selection and volume control.

## Desktop integration

- Upper Waybar Bluetooth icon between LAN and audio.
- Distinct off, ready and connected colors.
- Compact floating window with purple border.
- Click-to-toggle behavior.
- Escape and Close dismiss the window.
- Headless JSON status interface.

## Build and installation

From the repository root:

    mkdir -p ~/.local/bin
    tools/desktop/bluetooth/build.sh \
        ~/.local/bin/sable-bluetooth-manager

Status verification:

    ~/.local/bin/sable-bluetooth-manager --status

Authoritative inputs are the C source and build script.
Compiled binaries are excluded from version control.

## Connection policy

Bluetooth service remains enabled.

The validated policy disables automatic adapter power-on
and BlueZ reconnection after link loss. Merge the settings
from configs/bluetooth/manual-connection.conf into the
existing /etc/bluetooth/main.conf Policy section.

Device bonds and trust records are retained.

## Validation

PASS: Native application compilation.
PASS: JSON status interface.
PASS: Controller power-off and BlueZ service restart.
PASS: Existing headphone bond retained.
PASS: Corrected GTK3 styling.
PASS: Compact floating window.
PASS: Upper Waybar integration.
PASS: Operator acceptance of GUI functionality.
PASS: Physical Bluetooth headphone audio playback.

Further validation:
- Confirm manual startup policy after reboot.
- Confirm preferred initial headphone volume of 30 percent.
- A powered radio may still accept remote-initiated connections.

Scope: canonical Z890 only. Secondary workstation
deployment requires independent hardware validation.

No kernel, GRUB or UEFI changes were made during
this application integration checkpoint.

## Build metadata
```text
2026-12-27T19:38:31-05:00
84d96a435f9a3b180591b303551444a7b7c46945
6.16.1-sable-bluetooth-test1
gcc (GCC) 15.2.0
3.24.43
2.87.3
4ff84faa9a43c6a4b5e986e0585b1bb282edaf9c86e2f0a738340595c56af60f  tools/desktop/bluetooth/sable-bluetooth-manager.c
07b2fd5de3c076dbadf0fd6d5cc89dc6bac03d527a029ab3dcdfc8dce30631ba  tools/desktop/bluetooth/build.sh
2d9071ef506123e6610a5dfa9526033c001629f6e52a5df2e688aace552e95e1  /home/sable/.local/bin/sable-bluetooth-manager
```
