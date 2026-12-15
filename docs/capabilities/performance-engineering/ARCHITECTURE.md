# Performance Engineering Architecture

Capability: BLFS-PERF-001
Proposed application: sable-perf

## Components

1. Foreground workload controller.
2. Native Linux resource collectors.
3. Application-specific metric adapters.
4. Versioned SQLite measurement database.
5. Statistical analysis and export utilities.
6. Reproducible capabilities reports.

## Collection interfaces

Use procfs for system and process accounting.
Use sysfs for device-specific resource measurements.
Use hwmon for available temperature, clock and power data.
Use application output for application-specific measurements.

Device identity must be resolved using stable hardware
identifiers rather than persistent assumptions about
DRM card numbers or hwmon directory indices.

## Execution lifecycle

Validate configuration and storage identity.
Register execution and environment provenance.
Collect initial resource observations.
Launch an explicitly authorized workload.
Collect bounded periodic observations.
Record process termination and final observations.
Perform bounded resource recovery validation.
Preserve evidence and calculate derived metrics.
Commit measurement records transactionally.

Interrupted runs must remain identifiable.

## Storage

Persistent root:
/srv/research/performance

Database destination:
databases/performance.sqlite3

Supporting directories:
evidence, samples, manifests, exports, reports, staging.

Git contains source, methodology, schemas, tests and
selected reproducible reports, not accumulated telemetry.

Existing application evidence is referenced by path
and cryptographic hash.

## Measurement model

Systems identify hardware configurations.
Environments identify software configurations.
Artifacts identify executable and data inputs.
Experiments define controlled workload parameters.
Runs identify individual executions.
Samples retain timestamped raw measurements.
Metrics retain run-level observations and summaries.
Validations record correctness and reliability.
Evidence identifies supporting raw records.

Metric definitions specify canonical units and semantics.
Artifact associations identify actual inputs to each run.

## Implementation

Initial implementation uses Python standard-library
facilities and SQLite.

Application adapters must not require changes to the
common measurement model for each new application.

No persistent monitoring service is required.
