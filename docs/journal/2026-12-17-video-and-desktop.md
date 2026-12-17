# DVD extraction, graphical playback and Sway task controls

2026-12-17 · Z890 SableLinux · LFS 12.4 systemd · kernel 6.16.1-sable-portable-test1

The host demonstrated a complete path from a DVD to a locally playable MP4 and a workspace-aware graphical player. This entry records host results. Reproduction on a clean ISO installation remains open. See the [release inventory and installer objectives](../architecture/2026-12-17-release-inventory.md).

## DVD to MP4

- The optical drive appeared as /dev/sr0 with /dev/cdrom pointing to it. The inserted DVD was UDF. The device belonged to root:cdrom and the initial user read check failed. Access subsequently passed. Preserve discovery and a readable-device check instead of assuming sr0 or running the encoder as root. Capture the exact access fix before packaging.
- System FFmpeg 7.1 had libx264, AAC and deinterlacing filters but lacked the DVD demuxer. HandBrakeCLI and lsdvd were absent. The rip path used a private FFmpeg 7.1.6 under ~/.local/opt/sable-rip, libdvdread 6.1.3, libdvdnav 6.1.1 and a C title helper. Keep this separate from the system playback stack.
- The scan reported 16 titles. Title 1 was longest at 4,545 seconds with 28 chapters. The generated disc-label/title MP4 played in mpv on workspace 2. The custom naming interface is `~/.rip Grinch` for `~/Videos/Grinch.mp4`. The observed Celluloid title was the automatically named file. Retest both naming paths, spaces, existing output, no media, permissions and interrupted encodes on a clean install. Check title choice separately for episodic discs.
- Keep user media, disc keys and caches out of Git and release images. Review redistribution of the selected codec and DVD components before publishing.

## SABLE-VIDEO-001 through 006 · Player

Standalone mpv 0.39.0 played the file. Its build lacked Lua and rejected the OSC option. The uosc experiment could not provide the desired standalone graphical interface. Retain mpv as a working fallback. The proposed Celluloid-backed ~/.play shortcut has no recorded acceptance result.

| Component | Build evidence and decisions |
| --- | --- |
| libmpv | mpv 0.39.0 library build, pkg-config 2.3.0, cplayer disabled. Wayland and OpenGL enabled. Used PulseAudio output with native PipeWire, DRM and GBM backends disabled during header troubleshooting. |
| GTK 4.18.6 | Graphene 1.10.8, HarfBuzz 10.2.0 GLib header repair and DRM header checks. GTK verification passed at 003. |
| AppStream 1.0.6 | xmlb 0.3.23, libxslt 1.1.43 and itstool 2.0.7. Missing DocBook stylesheets led to a local subdir_done() in docs/meson.build. Disabled GIR, VAPI, API docs and stemming. CLI and pkg-config passed. |
| libadwaita 1.7.6 | sassc available. Disabled introspection, VAPI, examples and tests. Framework checkpoint 004 passed. |
| Celluloid 0.29 | epoxy 1.5.11. Debian 0.29-3 source and patch series recovered from the 20251115T000000Z snapshot after mirror 404s. SHA-256 checked against the downloaded .dsc. Signature verification was not established. |
| Desktop integration | Removed a stray standalone -I before -I/usr/include/libdrm in generated build.ninja. Installed desktop-file-utils 0.28 for update-desktop-database, then repeated Meson install without recompilation. /usr/bin/celluloid --version and both GSettings schemas passed at 005. |

Release work: identify the producer of the malformed include flag, replace generated-file edits with a reproducible fix, record trusted source hashes and patches, and repeat from a clean build directory. Test standalone launch, file chooser, close/menu, sound, seek, fullscreen, MP4, MKV and AVI with documented sample codecs. Only the MP4 window and task controls have direct session evidence here.

## SABLE-VIDEO-007/008 and SABLE-UI-023 · Desktop

Sway reported `io.github.celluloid_player.Celluloid`. The GSettings namespace uses `io.github.celluloid-player.Celluloid` with a hyphen. Use the Sway identifier for matching. Never persist a numeric window ID across launches.

- ~/.local/bin/sable-window-control reads tiled and floating Sway nodes. It tracks scratchpad ownership by workspace in per-session runtime JSON under a lock, normalizes numbered workspace names and cleans up stale entries.
- Left click launches when absent, hides visible local windows or restores hidden ones. Right click focuses or restores one window, launching when absent. Restore returns windows to tiling. The isolated button test passed. Check independent launches on two desktops during release testing.
- ~/.config/waybar/bottom-config adds custom/video after Foot and Firefox. Its one-second JSON status feeds ~/.config/waybar/bottom-style.css. Keep labels fixed at Foot, Firefox and Celluloid. Put workspace and visible/hidden counts in hover tooltips. Keep CSS state classes for shading.
- Branding uses the installed full-color Celluloid SVG converted with ImageMagick to a transparent 64 px PNG under ~/.local/share/icons/sable/celluloid.png, displayed at 20 px with Firefox-style spacing. Inspect rendering on fresh installations.
- The first reload lost the bottom bar. The cause was not established. Restoring backups and starting the lower process recovered it. A temporary test bar isolated the button. Permanent changes used a targeted lower-bar restart, log check and rollback. Preserve the upper bar. Verify visibility and interaction after restart and login.

Capture reviewed copies of the helper source, rip script, player build recipes, controller, Waybar files, icon generation and session startup from Z890. Replace absolute home paths with per-user installation templates. Exclude backups, logs, personal configuration and media. This journal does not archive those host files.
