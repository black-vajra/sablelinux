# SL-SEC-PQC-001 - Post-quantum cryptographic readiness

Discovered: 2026-12-08
Status: OPEN
Priority: Security architecture assessment
Component: Cryptographic inventory, protocol configuration and migration planning

## Objective

Establish the post-quantum cryptographic readiness of SableLinux and
the connected systems used for development, research acquisition,
remote administration and data protection.

The objective is readiness and controlled migration, not indiscriminate
replacement of currently deployed cryptography or premature adoption
of experimental algorithms.

## Engineering context

Cryptographically relevant quantum computing would affect public-key
cryptographic systems differently from symmetric encryption and
hashing. Long-lived confidential data also creates a harvest-now,
decrypt-later exposure where encrypted traffic can be collected today
for possible decryption in the future.

Post-quantum readiness therefore requires more than checking whether
one application advertises a post-quantum algorithm. It requires an
inventory of cryptographic use, protocol negotiation, trust anchors,
signatures, key establishment, storage encryption, and update paths.

NIST finalized the initial FIPS post-quantum standards in 2024:

- FIPS 203: Module-Lattice-Based Key-Encapsulation Mechanism (ML-KEM).
- FIPS 204: Module-Lattice-Based Digital Signature Algorithm (ML-DSA).
- FIPS 205: Stateless Hash-Based Digital Signature Standard (SLH-DSA).

These standards are assessment references. Their presence in a
standard does not establish that a given operating system, application,
peer, certificate authority, boot chain or service supports them.

## Scope of assessment

Inventory and assess, without changing production configuration:

- OpenSSH key exchange, host-key and user-authentication algorithms.
- TLS implementations, negotiated groups, certificate and signature
  algorithms, and application-specific TLS stacks.
- Web browsers and other network clients.
- WireGuard handshake and authentication architecture.
- LUKS/dm-crypt data-at-rest encryption and key-management practices.
- UEFI Secure Boot, bootloader and kernel/module signature chains.
- Package repository metadata and package-signing mechanisms.
- Git transport and repository authentication.
- Backup encryption, remote administration and other long-lived
  confidential communications.
- Cryptographic libraries, providers, build options and application
  dependencies.

Assess both SableLinux and the Kubuntu installations, and identify
shared infrastructure or remote endpoints that constrain migration.

## Required engineering approach

1. Inventory actual installed versions and configurations on each OS.
2. Distinguish algorithm availability from negotiated, operational use.
3. Identify classical public-key dependencies and exposure windows.
4. Identify post-quantum and hybrid capabilities supported by both
   endpoints in each relevant protocol.
5. Review interoperability, performance, fallback and downgrade risks.
6. Establish cryptographic agility and a staged migration strategy.
7. Define repeatable tests and evidence capture for future releases.

Use current primary standards and upstream project documentation when
evaluating implementation status. Record source versions and dates.
Do not infer system readiness from package version alone.

## Safety and change control

Initial work is read-only inventory and protocol observation.

No cryptographic policy changes, key replacement, certificate changes,
SSH configuration changes, WireGuard changes, boot-signing changes,
package rebuilds or algorithm disablement are authorized by this
discovery alone.

Do not deploy experimental post-quantum implementations into
production merely to obtain a post-quantum label. Preserve secure
classical interoperability while evaluating supported hybrid modes.

## Deliverables

- Per-host cryptographic inventory with package versions and sources.
- Protocol capability and actual-negotiation evidence.
- Exposure and dependency register.
- Post-quantum migration and cryptographic-agility architecture.
- Interoperability and regression test plan.
- Documented operational changes, if separately approved.
- Release engineering requirements where the findings affect
  canonical SableLinux build, signing or distribution infrastructure.

## Acceptance criteria

- Actual cryptographic use is inventoried across both operating systems.
- Public-key, symmetric, signature and hash dependencies are
  distinguished correctly.
- Remote peer and trust-chain constraints are documented.
- Supported hybrid/PQ capabilities are verified rather than assumed.
- Migration risks, fallback behavior and rollback procedures are tested.
- Reproducible audit and regression procedures are committed.

## Current disposition

Open for investigation. Begin with read-only audits on Kubuntu and
SableLinux, then reconcile results against current upstream and NIST
documentation.

This is a SableLinux security-development objective. It does not imply
that unrelated research applications or project datasets belong in
the canonical SableLinux distribution.
