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


## 2026-12-21 · Recipe recovery and Pavilion migration checkpoint

Canonical Z890 (kernel 6.16.1-sable-portable-test1) retained the original build cache and ten historical Celluloid logs. Celluloid 0.29, executable SHA256 `715e3e8a9821daf1b56a4ede62c9ec606023310448d9135ea51bf02826c75836`, was verified by local version and linkage inspection. The Pavilion (sable-hp, kernel 6.16.1-sable-beta1-test1) has the compiler, Meson, Ninja, gettext, GLib/GIO 2.87.3, HarfBuzz 10.2.0, epoxy 1.5.10, Wayland 1.23.1, DRM 2.4.124 and EGL/GLES 25.0.1; pkg-config and shared-library inventory did not find GTK4, libadwaita, libmpv, Graphene, AppStream or libxmlb. libxslt was also not detected by pkg-config. Standalone mpv is present. Canonical epoxy is 1.5.11. Treat GTK4/Celluloid as an optional package group, not a prerequisite for the core desktop. Defer compilation while the Pavilion movie transfer is in progress; no packages or services changed during this audit.

### Retained source archive inventory

Observed SHA256 from the canonical cache (`~/.cache/sable-builds`). Filenames are normalized; these are local artifact identity records, not upstream authenticity attestations. The three Celluloid Debian source files were retained together in the player build subdirectory; mpv archive was at the cache root. All others were under the celluloid subdirectory.

```text
db4439db6a33de3ca1041473501610844ddf1b72ae23016c05242c681c380b4d AppStream-1.0.6.tar.xz
4401d4e231d842c2de8242395a74a395ca468cd96f5f610d822df33594898a70 desktop-file-utils-0.28.tar.xz
a37bb0e78a419dcbeaa9c7027bcff52f5ec2367c25ec859da31dfde2928f279a graphene-1.10.8.tar.xz
e1817c650ddc3261f9a8345b3b22a26a5d80af154630dedc03cc7becefffd0fa gtk-4.18.6.tar.xz
620e3468faec2ea8685d32c46a58469b850ef63040b3565cde05959825b48227 harfbuzz-10.2.0.tar.xz
511f67bf4b51aa77f17c45adbff533242b50f1e370fe49a5706b6341902fac87 iso-codes-v4.18.0.tar.gz
6b9a7cd29a12bb95598f5750e8763cee78836a1a207f85b74d8b3275b27e87ca itstool-2.0.7.tar.bz2
5eacc5550f0bdbba6a1568aebf25a3d88f5ee07d6b558becc6fd9487579c9a29 libadwaita-1.7.6.tar.xz
11f0bb3709a4f20285507419d7618f3877a425c0131ea8df40fe6196129df15d libsass-3.6.6.tar.gz
ab86eb2073592448a4e0263ab56e222de092c0a3964b66a8d696cac071c8ee3c libxmlb-0.3.23.tar.xz
5a3d6b383ca5afc235b171118e90f5ff6aa27e9fea3303065231a6d403f0183a libxslt-1.1.43.tar.xz
528d4e6561b62d48d30da0ba5a9f7cf34a568131db334a8500699fb21e6b78c9 celluloid_0.29-3.debian.tar.xz
ba096527401dd2b33c69ac29992a13c14b7335b227e95063850ba31c69ad27d1 celluloid_0.29-3.dsc
c4fa8e21647f39253709bad1939fe3d376abd07e05c2c02fb235c23375aa810a celluloid_0.29.orig.tar.gz
608dc9002b45a91d11ed59e352469ecc05e4f58fc1259fc9a9f5b8f0f8348a03 sassc-3.6.2.tar.gz
2ca92437affb62c2b559b4419ea4785c70d023590500e8a52e95ea3ab4554683 mpv-0.39.0.tar.gz
```

### Recovered explicit Meson options

All nine saved configurations used prefix=/usr and buildtype=release. HarfBuzz explicitly used libdir=/usr/lib64; all others used libdir=lib. Preserve that distinction until a clean build establishes a consistent library layout.

| Component | Explicit options beyond common prefix, libdir, buildtype |
| --- | --- |
| HarfBuzz 10.2.0 | glib=enabled, freetype=enabled, introspection=disabled, tests=disabled, docs=disabled |
| libxmlb 0.3.23 | gtkdoc=false, introspection=false |
| Graphene 1.10.8 | introspection=disabled |
| desktop-file-utils 0.28 | none |
| GTK 4.18.6 | wayland-backend=true, introspection=disabled, vulkan=disabled, media-gstreamer=disabled, build-demos=false, build-examples=false, build-tests=false, build-testsuite=false, documentation=false |
| libadwaita 1.7.6 | introspection=disabled, vapi=false, tests=false, examples=false |
| Celluloid 0.29 | none |
| AppStream 1.0.6 | apidocs=false, stemming=false, gir=false, vapi=false |
| mpv 0.39.0 shared library | libmpv=true, cplayer=false, gl=enabled, wayland=enabled, pipewire=disabled, pulse=enabled, drm=disabled, gbm=disabled |

These are recovered command-line settings, not full clean-build recipes. Source authentication, the Debian patch series/application, missing dependency acquisition (including epoxy provenance), HarfBuzz repair, AppStream documentation change, stray include flag root cause, non-Meson component options and complete clean build/tests remain open. Do not ship generated build trees as release inputs.

### WS-SYNC-002 · Pavilion controller deployment

The canonical repository profile controller was installed on the Pavilion after Python syntax validation and backup. Both source and destination SHA256 matched `2b6b08809cee221f6937bcc4d87a1a4447cf1351ac028cbf95f6220a12715767`. Interactive launch/hide/restore/focus and cross-workspace tests remain pending. Existing Pavilion HDMI-A-1 wake shortcut, terminal theme and upper Waybar preserved. Ardour explicitly excluded from this secondary workstation.


## 2026-12-22 · Pavilion native Celluloid build and pkg-config defect resolution

WS-SYNC-008I–L: operator supplied completed target logs for libxslt 1.1.43, itstool 2.0.7 (Python syntax warnings, version command succeeded), AppStream 1.0.6, libsass 3.6.6 and sassc 3.6.2 (version strings report na as on canonical), iso-codes 4.18.0, libadwaita 1.7.6, and shared mpv 0.39.0 (libmpv 2.3.0). Source archives were checked against recovered canonical SHA256 values. Builds used recovered options, new work directories and no network Meson wraps. Shared libmpv staged inventory contained only library, headers and pkg-config metadata; post-install standalone mpv SHA256 remained unchanged, and libmpv linkage resolved. Celluloid source hash checked against the canonical cache; Debian patch 01_use-appstreamcli.patch applied. Initial configuration passed all dependency checks (including epoxy 1.5.11 observed at this checkpoint) but preflight found the same standalone -I immediately before -I/usr/include/libdrm previously seen on Z890.

### Root cause of malformed compiler flag on Pavilion

A recursive pkg-config dependency audit of 60 packages identified jack.pc at /usr/lib/pkgconfig/jack.pc as the originating malformed metadata, propagated through libmpv to Celluloid. Observed original fields: exec_prefix empty, libdir=/lib, includedir=/include, Libs: -L -ljack, Cflags: -I. The mpv.pc itself was correctly formed. Target headers and /usr/lib/libjack.so were verified before a narrowly scoped metadata repair. A candidate was tested with isolated PKG_CONFIG_PATH, compilation/linkage and a program calling jack_get_version_string(), which reported 3.0.0.0 (using PipeWire 1.2.7). The retained pkg-config Version: 1.9.21 is the original metadata value, not verified standalone JACK runtime provenance.

Corrected fields:

```pkgconfig
prefix=/usr
exec_prefix=${prefix}
libdir=${exec_prefix}/lib
includedir=${prefix}/include
Libs: -L${libdir} -ljack
Cflags: -I${includedir}
```

Original metadata backed up before installation; no JACK library, audio service or other package changed in the repair. Resolved libmpv flags no longer contained a standalone -I. Regenerated Celluloid Meson build in a separate build-fixed directory; compiler command regression check PASS, 100/100 build steps linked, installation and post-install schema/icon/desktop cache updates succeeded without editing generated build files. Celluloid 0.29 version, both GSettings schemas and all runtime dependencies verified. Pavilion executable SHA256 `715e3e8a9821daf1b56a4ede62c9ec606023310448d9135ea51bf02826c75836` exactly matches the December 21 canonical executable. This demonstrates identical output for this executable in these two builds, not full package/ISO reproducibility.

The previous canonical workaround is superseded as a recommended method by this verified dependency-metadata repair; inspect the canonical jack.pc and actual provider before applying a corresponding change there. Root cause of how the original malformed file was generated remains open. Reconcile JACK/PipeWire compatibility provider package provenance and version, correct canonical generation recipe, package/test the metadata regression, and exercise real playback and desktop integration before release qualification. No canonical host modification or desktop acceptance is claimed by this secondary-host build checkpoint.
