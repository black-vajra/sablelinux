# Pavilion wireless and cryptographic validation

Date: 2026-12-25
Canonical authority: Z890 SableLinux
Validation target: HP Pavilion (sable-hp)

## Cryptographic package deployment

Successfully deployed and validated the canonical artifacts:

- GnuPG 2.5.24
- libgpg-error 1.62
- libgcrypt 1.12.5
- GnuTLS 3.8.13

Installed integrity verification: 1490 paths.
Signature, public-key encryption, Camellia256 encryption,
Dirmngr autostart and HTTPS retrieval tests passed.

Pavilion rollback and deployment evidence retained locally at:

~/sable-crypto-candidate.ij4QJ4/deployment-review.ri5MKH

Canonical cryptographic engineering checkpoint: 0762365.

## Realtek kernel validation

Candidate:
20261225T173350Z-4372a0f-linux-6.16.1-realtek-test1

Kernel release:
6.16.1-sable-realtek-test1

Hardware:
Realtek RTL8821CE PCIe wireless adapter (10ec:c821).

- Three kernel artifacts and 81 module files verified.
- Tier 1 QEMU kernel smoke test passed.
- Tier 2 standalone GRUB/OVMF validation passed.
- Physical Pavilion boot and wireless driver binding passed.
- Realtek firmware version 24.11.0 initialized successfully.
- WPA authentication, DHCP and wireless HTTPS passed.
- Default EFI boot selection persisted across reboot.

The existing beta1 kernel and EFI recovery paths were retained.

EFI boot order: 0000,0005,0001.

Verified firmware artifact:
rtw88/rtw8821c_fw.bin

SHA256:
2ef409bc418549fcf294061dd0cae1fc22fd9da79b60524950b25de18732f3f0

Firmware source:
linux-firmware-20261224.tar.xz

## Wireless manager deployment

The existing canonical GTK3 Wi-Fi manager was deployed unchanged.

All six transferred artifacts passed SHA256 verification.

Canonical artifact directory:
~/sable-wifi-canonical-20261225

Pavilion deployment staging:
~/sable-wifi-deploy.yUArbl

Installed components:

- sable-wifi graphical frontend
- sable-wifi-toggle Waybar integration
- sable-wifi-backend
- sable-wifi-dhcp
- sable-wifi-manager.service
- sable-wifi-manager.socket

The private control socket is owned by sable:root, mode 0600.
Socket activation does not constitute automatic authentication.

Waybar custom/lan integration uses the established
sable-wifi-toggle click action.

The operator confirmed successful graphical functionality.

The validated backend uses its existing DHCP implementation.
Today's competing networkd wireless configuration was retired.

## Credential handling and security policy

A persistent authentication profile and automatic authentication
service were introduced during initial hardware testing without
explicit operator authorization.

This policy deviation was corrected.

- The persistent credential file was destroyed and its absence verified.
- Automatic authentication was disabled and the obsolete service retired.
- The final GUI deployment does not save network credentials to disk.
- Connections require explicit user initiation.
- Credential persistence and automatic authentication require
  separate, explicit operator authorization.

No credential files are included in repository evidence.

## Outstanding objectives

- Update LAN indicator tooltip to display wireless address
  and connection information.
- Enable Enter-key activation of Connect and Disconnect.
- Enable Escape-key dismissal of the Wi-Fi manager.
- Validate wireless-only connectivity, DHCP renewal and DNS behavior.
- Review missing signed wireless regulatory database.
- Review missing Realtek Bluetooth and Ethernet firmware.
- Formalize the existing Wi-Fi manager source and deployment
  procedure in the canonical repository.

Preserve the currently validated implementation until these
follow-up changes are separately reviewed and tested.

## Acceptance

Cryptographic deployment: PASS
Canonical kernel build: PASS
QEMU kernel validation: PASS
UEFI validation: PASS
Physical wireless hardware validation: PASS
Wireless HTTPS connectivity: PASS
Default EFI persistence: PASS
Existing Wi-Fi manager deployment: PASS
Graphical functionality: operator-confirmed PASS
