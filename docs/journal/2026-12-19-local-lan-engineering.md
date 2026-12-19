# Local LAN Engineering Capability

Date: 2026-12-19
Validation ID: SABLE-LAN-SSH-001
Status: PASS

## Objective

Enable direct LAN-based engineering access from the HP Pavilion
SableLinux installation to the canonical Z890 build host without
requiring WireGuard, a remote bastion, or Google Cloud Shell.

## Implementation

- Established direct Ethernet connectivity between both hosts.
- Verified routing through the physical LAN interface.
- Confirmed that the canonical SSH daemon listens on TCP port 2269.
- Independently verified the Z890 ED25519 host fingerprint.
- Authorized the Pavilion's existing ED25519 public key.
- Established the local SSH alias sable-z890.
- Enabled strict SSH host identity verification.
- Configured explicit key selection and connection keepalives.

## Address Management

Router-side DHCP reservations are the preferred method of maintaining
stable LAN addresses without introducing host-specific static network
configuration into SableLinux.

Reservation persistence across DHCP renewals remains to be validated.

## Acceptance Results

| Test | Result |
|---|---|
| Direct LAN routing | PASS |
| ICMP connectivity | PASS |
| Packet loss | 0% |
| Mean round-trip latency | 1.33 ms |
| SSH host identity verification | PASS |
| Public-key authentication | PASS |
| Noninteractive SSH execution | PASS |
| VPN-independent access | PASS |

## Operational Interface

From the Pavilion:

    ssh sable-z890

Noninteractive acceptance test:

    ssh -o BatchMode=yes sable-z890 \
        'hostname; echo "$SSH_CONNECTION"'

Expected canonical hostname: SableLinux.

## Engineering Policy

The Pavilion serves as a secondary engineering terminal.
The Z890 remains the sole canonical build and release authority.

Remote commands, repository operations, builds, and validation
performed through this connection execute on the Z890.

Site-specific IP addresses, MAC addresses, and authentication
material are intentionally excluded from the repository.

No kernel, package, firewall, or SSH daemon modifications were
required.
