#!/usr/bin/env python3
"""Read-only workstation inventory; no network, sudo, service changes or installs."""
import hashlib
import json
import os
import re
from pathlib import Path
import shutil
import stat
import subprocess

HOME = Path.home()
COMMANDS = {
    "desktop": "sway swaymsg waybar fuzzel mako swaylock swayidle foot firefox thunar grim slurp wl-copy wl-paste notify-send",
    "audio_video": "pipewire wireplumber pactl mpv celluloid ffmpeg ffprobe wf-recorder ardour9 ardour9-lua lv2ls",
    "network": "ip ss ssh sshd wg wg-quick wifi-connect wpa_supplicant udhcpc resolvectl",
    "engineering": "git python3 gcc rsync tar getfacl cryptsetup sensors qemu-system-x86_64 llama-server llama-cli rocminfo boincmgr boinccmd sable-git-sync-v2",
}
FILES = [
    "~/.config/sway/config", "~/.config/waybar/config", "~/.config/waybar/style.css",
    "~/.config/waybar/bottom-config", "~/.config/waybar/bottom-style.css",
    "~/.config/foot/foot.ini", "~/.config/fuzzel/fuzzel.ini",
    "~/.config/mako/config", "~/.config/mimeapps.list",
    "~/.local/bin/sable-window-control", "~/.local/bin/sable-workspace-control",
    "~/.local/bin/sable-workspace-label", "~/.local/bin/sable-network-status",
    "~/.local/bin/sable-power-menu", "~/.local/bin/sable-sensors",
    "~/.local/bin/sable-calendar", "~/.local/bin/sable-screencap-control",
    "~/.local/bin/sable-screencap-gui", "~/.local/bin/sable-ardour-control",
    "~/.local/bin/.screencap", "~/.screencap", "~/.rip", "~/.play",
    "~/.local/bin/sable-vpn-watchdog", "~/.local/bin/sable-wg-notice",
    "~/.local/bin/.vpn-stop", "~/.local/bin/.vpn-start", "~/.vpn-stop", "~/.vpn-start",
    "~/.local/bin/sable-desktop-deploy", "/usr/local/bin/wifi-connect",
    "/usr/local/sbin/sable-wg-recovery", "/usr/local/bin/sable-git-sync-v2",
    "/usr/local/sbin/wpa_supplicant", "/usr/local/sbin/wpa_passphrase",
]
SYSTEM_UNITS = ["systemd-networkd.service", "systemd-resolved.service", "sshd.service", "boinc-client.service"]
USER_UNITS = ["pipewire.service", "wireplumber.service", "pipewire-pulse.service"]
UNIT_PATTERNS = ["wg-quick@*.service", "*sable*wg*.service", "*sable*vpn*.service"]

def run(args):
    try:
        p = subprocess.run(args, text=True, capture_output=True, timeout=6, check=False)
        return p.returncode, p.stdout
    except (OSError, subprocess.TimeoutExpired):
        return None, ""

def inspect_file(name):
    path = HOME / name[2:] if name.startswith("~/") else Path(name)
    try:
        meta = path.lstat()
        if stat.S_ISLNK(meta.st_mode):
            return "SYMLINK (review target locally)"
        if not stat.S_ISREG(meta.st_mode):
            return "OTHER (not a regular file)"
        if meta.st_size > 8 * 1024 * 1024:
            return f"PRESENT size={meta.st_size} (hash omitted)"
        # No source/config contents are printed.
        digest = hashlib.sha256(path.read_bytes()).hexdigest()
        return f"PRESENT mode={stat.S_IMODE(meta.st_mode):04o} size={meta.st_size} sha256={digest}"
    except FileNotFoundError:
        return "ABSENT"
    except OSError:
        return "UNREADABLE"

def modules(name):
    path = HOME / ".config" / "waybar" / name
    try:
        if path.stat().st_size > 1024 * 1024:
            return "MANUAL REVIEW (large config)"
        cfg = json.loads(path.read_text())
        bars = cfg if isinstance(cfg, list) else [cfg]
        result = []
        for bar in bars:
            if not isinstance(bar, dict):
                return "MANUAL REVIEW (unexpected config structure)"
            for key in ("modules-left", "modules-center", "modules-right"):
                items = bar.get(key, [])
                if not isinstance(items, list) or not all(isinstance(i, str) for i in items):
                    return "MANUAL REVIEW (unexpected module structure)"
                # Only known-style module identifiers, never configuration values.
                clean = [i for i in items if len(i) <= 100 and all(c.isalnum() or c in "_-/#." for c in i)]
                result.append(f"{key}: " + ", ".join(clean))
        return " | ".join(result)
    except FileNotFoundError:
        return "ABSENT"
    except (OSError, ValueError, UnicodeError):
        return "MANUAL REVIEW (JSONC, include or unreadable config)"

def units(scope, base):
    cmd = ["systemctl"] + (["--user"] if scope == "user" else [])
    _, unit_files = run(cmd + ["list-unit-files", "--no-pager", "--no-legend", *UNIT_PATTERNS])
    _, loaded_units = run(cmd + ["list-units", "--all", "--type=service", "--plain", "--no-pager", "--no-legend", *UNIT_PATTERNS])
    names = set(base)
    for line in (unit_files + "\n" + loaded_units).splitlines():
        fields = line.split()
        if fields and fields[0].endswith(".service") and not fields[0].endswith("@.service"):
            names.add(fields[0])
    for name in sorted(names):
        rc, result = run(cmd + ["show", "-p", "LoadState", "-p", "ActiveState", "-p", "UnitFileState", "--", name])
        # Output only state properties, not ExecStart, paths or logs.
        state = " ".join(line for line in result.splitlines() if line.startswith(("LoadState=", "ActiveState=", "UnitFileState=")))
        print(f"{scope} {name}: {state or 'UNKNOWN (no state returned)'}")

def main():
    print("=== SABLE WORKSTATION AUDIT v0.2 ===")
    print("Kernel:", os.uname().release)
    print("Host:", os.uname().nodename)
    print("Presence and hashes only; no functionality certification.")
    for category, names in COMMANDS.items():
        print(f"\n=== COMMANDS: {category} ===")
        for name in names.split():
            print(f"{name}: {'PRESENT' if shutil.which(name) else 'NOT ON PATH'}")
    print("\n=== EXPLICIT FILE INVENTORY ===")
    for name in FILES:
        print(f"{name}: {inspect_file(name)}")
    print("\n=== WAYBAR MODULES ===")
    for name in ("config", "bottom-config"):
        print(f"{name}: {modules(name)}")
    print("\n=== SERVICE STATES ===")
    units("system", SYSTEM_UNITS)
    units("user", USER_UNITS)
    print("\n=== HARDWARE CAPABILITY COUNTS ===")
    for label, pattern in (("hwmon", "class/hwmon/hwmon*"), ("battery", "class/power_supply/BAT*"),
                           ("optical drive", "class/block/sr*"), ("DRM card", "class/drm/card[0-9]*"),
                           ("wireless interface", "class/net/wl*")):
        candidates = list(Path("/sys").glob(pattern))
        if label == "DRM card":
            candidates = [p for p in candidates if re.fullmatch(r"card[0-9]+", p.name)]
        print(f"{label}: {len(candidates)}")
    print("\n=== REVIEW ONLY: LOCAL SCRIPT NAMES ===")
    for folder in (HOME / ".local/bin", Path("/usr/local/bin"), Path("/usr/local/sbin")):
        try:
            names = sorted(p.name for p in folder.iterdir() if p.is_file() or p.is_symlink())
            print(f"{str(folder).replace(str(HOME), '~', 1)}: " + json.dumps(names, ensure_ascii=True))
        except OSError:
            print(f"{folder}: unavailable")
    print("\nEND — No installations, service changes, network probes, or configuration writes.")

if __name__ == "__main__":
    main()
