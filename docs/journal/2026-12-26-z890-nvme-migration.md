# 2026-12-26 — Z890 NVMe Migration and GPU Recovery

## GPU recovery

Following installation of a new T-FORCE NVMe drive,
the AMD Radeon RX 9060 XT disappeared from PCIe enumeration
under both Kubuntu and SableLinux.

Cold-power reset did not resolve the failure.

Physical GPU reseating and power-connection inspection
restored PCIe enumeration and HDMI operation.

Verified:
- Radeon RX 9060 XT at PCI address 03:00.0.
- HDMI/DP audio controller at 03:00.1.
- amdgpu driver binding.
- Both DRM graphics and render devices.
- Sway HDMI-A-2 display operation.

Probable cause: physical seating or auxiliary power connection.
Exact cause remains unconfirmed.

The motherboard GPU release mechanism is reported damaged.
No BIOS, kernel, firmware or driver modifications were necessary.

## Canonical storage migration

Source:
- PNY CS900 500GB SATA SSD.
- Capacity: 500107862016 bytes.

Destination:
- T-FORCE TM8FFE512G NVMe.
- Capacity: 512110190592 bytes.

Kubuntu provided the offline cloning environment.

The original disk and its partitions were write-protected.
The destination was verified by model and exact capacity.

A destination signature-check command reported an invalid
option and did not abort as intended. Device identity and
capacity checks had independently passed.

The complete disk was cloned using dd.

Results:
- 500107862016 bytes copied.
- Copy duration: 1817.13 seconds.
- Average throughput: approximately 275 MB/s.
- Byte-for-byte comparison: PASS.
- Backup GPT relocation: PASS.
- GPT integrity validation: PASS.

The original SATA SSD was physically disconnected.

The cloned NVMe independently booted SableLinux without
modification of the existing filesystem UUIDs or bootloader.

## Online filesystem expansion

The final root partition was extended without rebooting.

- Original root partition: 463.3 GiB.
- Expanded root partition: 474.4 GiB.
- Original starting sector: 5244928, preserved.
- New ending sector: 1000213168.
- GPT partition identifiers preserved.
- Kernel geometry refreshed using partx.
- Mounted ext4 root expanded using resize2fs.
- Final filesystem capacity: approximately 466 GiB.
- Used: 168 GiB.
- Available: 275 GiB.
- Utilization: 38 percent.

GPT validation reported no problems, with advisory
alignment warnings retained in the engineering evidence.

## Post-migration acceptance

- Independent NVMe boot: PASS.
- ROOT, BOOT and EFI mounting from new NVMe: PASS.
- Encrypted research storage: PASS.
- Kubuntu storage preserved.
- Zero failed systemd system services.
- Zero failed systemd user services.
- Rubin/Fink briefing timers scheduled.
- Sky and meteorology acquisition services successful.
- Cumulative Rubin collector executing at inspection.
- Pavilion SSH LAN access: PASS.
- Pavilion unattended user manager: PASS.
- Orville metadata collection: PASS at 22:05:15 EST.

## Preservation decision

Retain the original PNY SATA SSD disconnected and unchanged
as a December 26, 2026 physical engineering archive and
independent recovery medium.

Do not reconnect and mount both copies without addressing
their duplicate filesystem and partition identifiers.

Any future reuse through a USB-to-SATA adapter requires
separate operator authorization.

## Outstanding follow-up

- Create and verify a fresh offline Partclone backup.
- Reconcile the Outstanding Objectives register.
- Continue portable kernel consolidation.
- Continue reproducible ISO and installer engineering.

Public release remains deferred.
