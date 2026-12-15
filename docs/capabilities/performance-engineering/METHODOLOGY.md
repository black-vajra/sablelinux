# Performance Measurement Methodology

## Experimental controls

Define the independent variable before execution.
Hold other relevant configuration parameters constant.
Record exact artifact and environment provenance.
Distinguish cold starts from warm starts.
Record warm-up runs separately.

Use five repetitions for initial characterization.
Increase repetitions for stronger statistical inference.
Randomize or interleave configurations where appropriate
to reduce systematic thermal and ordering effects.

## Sampling

Initial target interval: one second.
Record actual monotonic elapsed timestamps.
Preserve initial and final observations.

Missing or delayed observations must remain identifiable.
Do not interpolate missing data silently.

Counter-based utilization requires interval deltas.
Sampled maxima are not guaranteed true execution maxima.

## Statistical reporting

Report sample size, successful and failed run counts,
mean, median, standard deviation, minimum and maximum.

Report percentiles and confidence intervals only with
appropriate methods and adequate observations.

Do not pool incompatible configurations.

Distinguish descriptive statistics from conclusions
about statistically significant differences.

## Historical evidence

Import existing observations with historical provenance.
Do not reconstruct telemetry that was never recorded.
Preserve original logs and checksums.

## Measurement overhead

Compare instrumented and uninstrumented workloads.
Document sampling overhead and measurement limitations.

## Resource recovery

Record pre-execution and post-execution resource state.
Use bounded recovery intervals.
Record residual process observations.
Account for unrelated system and device activity.

## Correctness

Performance does not establish correctness.
Associate workload-specific correctness validations
with each applicable execution.
