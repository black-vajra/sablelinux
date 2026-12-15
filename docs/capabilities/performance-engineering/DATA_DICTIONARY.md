# Performance Measurement Data Dictionary

Version: 0.1

| Metric | Unit | Scope | Source |
|---|---|---|---|
| run.elapsed | s | Run | Monotonic clock |
| run.exit_status | integer | Run | Process termination |
| process.cpu.user | s | Process | Process accounting |
| process.cpu.system | s | Process | Process accounting |
| process.rss.current | byte | Process | procfs |
| process.rss.peak | byte | Process | Process accounting |
| process.threads | count | Process | procfs |
| process.io.read | byte | Process | procfs |
| process.io.write | byte | Process | procfs |
| system.cpu.busy | percent | System | procfs counter deltas |
| system.memory.available | byte | System | procfs |
| gpu.vram.total | byte | Device | AMDGPU sysfs |
| gpu.vram.used | byte | Device | AMDGPU sysfs |
| gpu.gtt.used | byte | Device | AMDGPU sysfs |
| gpu.busy | percent | Device | AMDGPU sysfs |
| gpu.memory.busy | percent | Device | AMDGPU sysfs |
| gpu.temperature.edge | degC | Device | hwmon |
| gpu.temperature.junction | degC | Device | hwmon |
| gpu.temperature.memory | degC | Device | hwmon |
| gpu.power.average | W | Device | hwmon |
| gpu.clock.core | Hz | Device | hwmon |
| gpu.clock.memory | Hz | Device | hwmon |
| gpu.fan.speed | rpm | Device | hwmon |
| gpu.energy.estimated | J | Device | Integrated power samples |
| inference.prompt.rate | token/s | Run | Application |
| inference.generation.rate | token/s | Run | Application |
| inference.prompt.tokens | token | Run | Application |
| inference.generated.tokens | token | Run | Application |
| inference.context.requested | token | Run | Configuration |
| inference.context.allocated | token | Run | Application |
| inference.context.memory | byte | Run | Application |
| inference.model.memory | byte | Run | Application |
| inference.compute.memory | byte | Run | Application |

## Conventions

Store memory in bytes.
Store time durations in seconds.
Store absolute timestamps in UTC.
Store clocks in Hz and power in watts.

Convert Linux kB memory counters using their KiB semantics.
Convert hwmon millidegrees Celsius and microwatts.
Preserve original source units in evidence.

Unavailable measurements are not zero.
Invalid samples require an explicit quality indication.
Device-wide measurements are not process attribution.
Derived metrics identify their calculation method.

Observed RSS peak and kernel-reported high-water marks
must remain distinguishable.

Energy integration is an estimate, not a direct
measurement of total system energy consumption.
