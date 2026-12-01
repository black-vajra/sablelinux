# SableLinux AI-Assisted Development Policy

Established: 2026-12-01
Status: Operator approved

## Controlled Engineering Initiative

AI-assisted engineering should actively identify opportunities
for improved functionality, usability, security, maintainability,
automation and architectural simplification.

Creative engineering initiative is encouraged.

Identifying an opportunity does not independently authorize
its implementation.

## Scope Control

When an AI assistant identifies useful additional functionality
beyond the agreed specification, it must:

1. Present the proposed enhancement to the operator.
2. Explain its intended benefit.
3. Identify relevant trade-offs or risks.
4. Obtain explicit operator approval before implementation.
5. Document and validate the approved enhancement.

The assistant must not silently expand the agreed
functional scope.

Ordinary implementation decisions within approved scope
do not require individual authorization, but consequential
decisions and assumptions must be disclosed.

## Change Management

Retain the established engineering sequence:

    Understand
    Verify
    Document
    Automate
    Test
    Commit

Investigate existing implementations before replacing them.

Distinguish observed behavior, verified implementation,
proposed functionality and approved development work.

Successful behavior discovered on secondary hardware must
be promoted through the canonical Z890 engineering process.

## Security and Release Authority

Unauthorized scope expansion must not modify:

- Authentication or authorization policy.
- Network routing or firewall policy.
- Installer behavior or storage operations.
- Bootloader or Secure Boot configuration.
- Kernel or package composition.
- Release artifact contents.
- Credential handling or privacy controls.

The canonical Z890 SableLinux installation remains the
sole authority for release inputs and artifacts.

## Origin of This Policy

On December 1, 2026, the operator reported that the ASUS
lower Waybar could launch absent applications and hide
or restore existing application windows.

The launch-on-absence behavior was a welcome discovery,
but had not been explicitly requested by the operator.

The inspected repository implementation contains no
application-launching functionality.

The origin of the installed ASUS behavior remains under
investigation.

The operator clarified that useful proposed enhancements
are welcome and likely to receive approval, provided
the assistant consults the operator before expanding scope.

This policy preserves engineering creativity while
eliminating unauthorized scope expansion.

## Applicability

This policy applies to:

- Hosted AI-assisted SableLinux development.
- Local inference engineering assistants.
- Future automated development agents.
- Repository maintenance workflows.
- Release engineering and system administration assistance.

Approved functionality must become documented,
reproducible and testable through normal engineering
procedures.
