# SableNet Observatory — DNS Privacy

## Completed

- Router-managed Quad9 DoT for stationary workstations.
- Device-managed strict Quad9 DoT for portable workstations.
- Centralized systemd-resolved stub configuration.
- Actual DNS transport verification.
- Configuration backup and rollback.
- Four-workstation deployment validation.

## Outstanding objectives

### Automatic network profiles

Implement explicit Home, Public Protected and Public
Restricted network policies.

Recognize the trusted home network using verified network
identity rather than IP address or SSID alone.

Portable systems should use router-managed DNS at home
and independently managed encrypted DNS elsewhere.

### Public network compatibility

- Test direct DoT on public networks.
- Evaluate local DoH capability where DoT is unavailable.
- Support captive portal workflows explicitly.
- Prevent silent fallback to plaintext public DNS.
- Validate DNS routing through full-tunnel WireGuard.

### Desktop integration

- Display current DNS privacy status.
- Distinguish router-managed and device-managed encryption.
- Notify the operator of encryption or resolution failures.
- Verify transport periodically rather than relying only
  on configuration state.

### Release engineering

- Remove machine-specific assumptions from deployment tools.
- Support idempotent upgrades and policy transitions.
- Automate DNS regression testing.
- Audit application-specific DNS bypass.
- Integrate validated policies with the canonical build
  and installer pipelines.
