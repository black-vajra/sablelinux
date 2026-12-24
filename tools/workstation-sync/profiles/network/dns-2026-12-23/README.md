# SableLinux DNS Privacy Reference

Validated engineering approach: December 23, 2026.

This reference supports stationary and portable DNS policies.

The original implementation was validated across four
physical SableLinux installations.

Machine-specific deployment parameters have subsequently
been externalized for public source distribution.

The parameterized revision has passed syntax validation
but requires a fresh functional regression test before
release or production redeployment.

## Invocation

Stationary policy:

    sudo bash deploy-dns home EXPECTED_HOST LOCAL_DNS_GATEWAY

Portable policy:

    sudo bash deploy-dns portable EXPECTED_HOST

Supply actual infrastructure parameters privately.

The deployment includes configuration backups, expected
host validation, encrypted transport verification and
automatic rollback.

Existing validated policies should not be overwritten blindly.

Automatic network-profile selection and encrypted transport
fallback remain future engineering objectives.

Private deployment records are not public release artifacts.
