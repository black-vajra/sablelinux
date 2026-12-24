# Multimedia and Desktop Engineering Objectives

## Desktop

- Universal mouse-accessible window closure.
- Individual close controls for active taskbar windows.
- Improve floating-window controls.
- Complete GTK icon theme infrastructure.
- Preserve compact Sway and Waybar desktop presentation.

## Sable Media Player

- Automatic playback control hiding.
- Audio and subtitle track selection.
- Playlist and settings management.
- Native build recipe and regression tests.
- Portable application packaging.

## Multimedia infrastructure

- Finalize LuaJIT-enabled standalone MPV deployment.
- Correct canonical JACK metadata generation.
- Normalize /usr/lib and /usr/lib64 pkg-config discovery.
- Establish native Qt6 and KDE Frameworks profiles.
- Establish native Kdenlive and MLT build recipes.
- Preserve optional professional audio and video profiles.

## Application compatibility

- Investigate FUSE kernel support.
- Establish AppImage runtime compatibility.
- Investigate GLVND compatibility without compromising
  the existing Mesa, Vulkan, Sway and ROCm infrastructure.

## Recovery engineering

- Include appropriate filesystem imaging utilities.
- Provide administrative utility discovery in live sessions.
- Document secure live-session SSH provisioning.
- Automate verified offline installation backups.
- Validate restoration procedures independently.

## Cross-platform validation

- Complete ASUS workstation synchronization.
- Complete EliteBook workstation synchronization.
- Validate remote Chattie access without local inference.
- Evaluate Ardour on both laptops according to resources.

## Kdenlive hardware-rendering optimization

2026-12-24 checkpoint:

- [x] Establish operational Kdenlive installation on Z890.
- [x] Establish application-private GLVND and Mesa runtime.
- [x] Validate AMD VAAPI H264 hardware encoding.
- [x] Validate live GPU encoding during Kdenlive rendering.
- [ ] Complete comparative render performance benchmarks.
- [ ] Investigate parallel MLT timeline processing.
- [ ] Evaluate GPU-assisted source decoding and scaling.
- [ ] Validate HEVC and AV1 hardware encoding.
- [ ] Automate runtime construction and accelerator discovery.
- [ ] Resolve UTF-8 locale warning.

Deployment policy: Z890 only; exclude from WorkstationSync.

Engineering record:
docs/journal/2026-12-24-kdenlive.md
