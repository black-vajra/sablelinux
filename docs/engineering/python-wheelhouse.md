# Reproducible Python Wheelhouse Architecture

Established December 7, 2026 UTC.

## Objective

Reconstruct scientific Python environments from
versioned manifests and preserved binary artifacts
without requiring an external package index.

## Architecture

1. Extract historical dependency versions.
2. Resolve compatible native binary wheels.
3. Generate SHA256-locked requirements.
4. Preserve selected wheels outside Git.
5. Record wheelhouse checksums in Git.
6. Install into an isolated Python environment.
7. Validate dependency consistency.
8. Execute functional scientific tests.
9. Independently reconstruct the environment.
10. Compare installed package manifests.

## Initial validated profile

Rubin Live on canonical Z890 SableLinux.

- Python 3.13.7
- glibc 2.42
- SQLite 3.47.0
- GCC 15.2.0
- pip 25.2
- 38 locked scientific dependencies
- 38 binary wheels
- Approximately 214 MiB wheelhouse
- Approximately 878 MiB installed environment

All historical scientific dependency versions
were retained.

## Artifact locations

Versioned profile:

    tools/python-runtime/profiles/rubin-live/

Current local binary artifact storage:

    ~/rubin-live/wheelhouse/

Binary wheels must not be committed to Git.

## Reconstruction

From the canonical repository:

    tools/python-runtime/reconstruct.sh \
        tools/python-runtime/profiles/rubin-live \
        "$HOME/rubin-live/wheelhouse" \
        "$HOME/rubin-live-reconstructed"

The destination must not already exist.

The Python interpreter and bundled pip must be
compatible with the recorded runtime profile.

## Validation evidence

Z890-MIG-004B.01:
Native dependency resolution passed.

Z890-MIG-004B.02:
Hash-locked acquisition, offline installation,
dependency consistency and module imports passed.

Z890-MIG-004B.03:
Synthetic scientific functional tests passed.

Z890-MIG-004B.04:
Independent reconstruction without package index
or pip cache passed. Installed package manifests
were identical.

## Security and limitations

Hashes establish artifact identity, not upstream
trustworthiness.

Package-level reproducibility does not establish
bit-for-bit filesystem reproducibility.

The wheelhouse contains third-party binary code.
Review provenance before approving release inputs.

Independent artifact backup, platform portability,
application-level validation and release integration
remain outstanding.

## Repository reconstruction tool validation

Z890-MIG-004B.06 completed December 7, 2026 UTC.

Validated repository revision:
0e18c0943cde810894ee57208cff9e2492b49e64

Acceptance results:

- Repository-driven offline reconstruction: PASS.
- Versioned wheelhouse checksum verification: PASS.
- Installed package manifest comparison: PASS.
- All 13 critical module imports: PASS.
- Existing destination overwrite protection: PASS.
- Dependency consistency: PASS.
- Disposable environment cleanup: PASS.
- Original operational environment: PASS.
- Original Kubuntu source protection: PASS.

The reconstruction tool is validated for the
recorded Rubin Live runtime profile on Z890
SableLinux.

Broader platform validation and independent
wheelhouse backup remain outstanding.
