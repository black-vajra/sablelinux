# SableLinux DNS Privacy Engineering

Date: 2026-12-23

## Engineering validation

Encrypted DNS policies were deployed and validated across
four physical SableLinux installations.

Stationary workstations use a local network DNS forwarder
with encrypted upstream transport.

Portable workstations use strict device-managed DNS over TLS.

## Defects identified

- Historical systemd configuration overrides disabled
  encrypted DNS transport.
- Uplink resolver mode permitted conventional applications
  to bypass the centralized resolver.
- Deployment assumed a backup directory already existed.
- Remote administrative authentication required an
  interactive terminal.
- Configuration drop-in precedence prevented activation
  of the intended portable DNS policy.

## Resolutions

- Centralized systemd-resolved stub configuration.
- Strict encrypted upstream transport.
- DNSSEC validation retained.
- Explicit backup-directory provisioning.
- Corrected configuration precedence.
- Automatic rollback when validation fails.
- Actual DNS transport testing.

Automatic rollback was successfully exercised during
a failed deployment before the corrected policy passed.

## Acceptance

All four physical installations passed encrypted DNS
and application-resolution validation.

Existing network and VPN configurations were preserved.

Independent application-specific DNS bypass remains
outside the current validation scope.

## Privacy policy

Operational host identities, network addresses, trusted
network fingerprints, access configuration and deployment
parameters are maintained outside the public repository.

Automatic network-profile selection and encrypted
transport fallback remain future engineering objectives.
