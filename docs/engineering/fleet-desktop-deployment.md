# SableLinux Canonical Fleet Desktop Deployment

Established: 2026-12-01

## Authority

Z890 SableLinux is the canonical development and release
authority. Secondary installations serve as hardware
validation and operational systems.

## Deployment utility

    scripts/admin/sable-desktop-deploy

Install locally on canonical Z890:

    install -m 700 scripts/admin/sable-desktop-deploy \
        ~/.local/bin/sable-desktop-deploy

## Deployment commands

    sable-desktop-deploy sable-asus
    sable-desktop-deploy sable-elite
    sable-desktop-deploy sable-hp

The utility requires a published canonical development
checkpoint and authenticated SSH connectivity.

## Deployment safeguards

- Canonical Git commit verification.
- Artifact extraction directly from Git.
- Strict SSH host verification.
- SHA256 transfer integrity verification.
- Target-specific Sway configuration preservation.
- Integration of twenty workspace keyboard bindings.
- Integration of persistent desktop Waybar modules.
- Python controller syntax validation.
- Headless Sway configuration validation.
- Destination-specific rollback checkpoints.
- Installed file checksum verification.
- Automatic rollback upon detected installation failure.

## Remote Sway validation

Noninteractive SSH sessions may lack XDG_RUNTIME_DIR.
Ordinary Sway validation can also attempt to acquire
the hardware seat already occupied by the active session.

The verified solution uses:

    XDG_RUNTIME_DIR=/run/user/<uid>
    WLR_BACKENDS=headless
    WLR_RENDERER=pixman
    WLR_LIBINPUT_NO_DEVICES=1

This permits configuration validation without disturbing
the running graphical session.

## Activation

Save open work and restart the graphical session locally.
A complete reboot is preferred for initial deployment
acceptance testing.

Do not terminate the graphical session remotely.

## Rollback

Each deployment prints the location of its rollback
checkpoint and the corresponding rollback command.

Rollback restores the backed-up desktop configuration
and controllers. A fresh graphical session is required.

## Initial fleet deployment

Canonical source commit:

    f2e12e08c574ce844ae31096f906b86ddaed7677

Deployment targets:

    Z890        10.0.0.10  Canonical authority
    ASUS        10.0.0.11  Secondary
    EliteBook   10.0.0.9   Secondary
    Pavilion    10.0.0.8   Secondary

The operator reported successful completion of fleet
desktop migration on December 1, 2026.

## Outstanding engineering work

- Automated deployment regression tests.
- Explicit rollback execution testing.
- Failure injection and interrupted deployment testing.
- Fleet-wide installed artifact inventory.
- Explicit lower Waybar binding comparison.
- One-hour display idle policy.
- Active-interface VPN relay outage validation.

The current implementation is operational but has not
completed exhaustive automated failure testing.
