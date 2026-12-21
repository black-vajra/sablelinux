#!/usr/bin/env python3
"""Private candidate-source staging; never deploys or publishes files."""
import hashlib
import json
import os
from pathlib import Path
import stat
import subprocess
import tempfile

HOME = Path.home()
REPO = Path(__file__).resolve().parents[2]
MAX_BYTES = 8 * 1024 * 1024
FILES = {
    "~/.config/sway/config": "configs/desktop/sway/config",
    "~/.config/waybar/config": "configs/desktop/waybar/config",
    "~/.config/waybar/style.css": "configs/desktop/waybar/style.css",
    "~/.config/waybar/bottom-config": "configs/desktop/waybar/bottom-config",
    "~/.config/waybar/bottom-style.css": "configs/desktop/waybar/bottom-style.css",
    "~/.config/fuzzel/fuzzel.ini": "configs/desktop/fuzzel/fuzzel.ini",
    "~/.config/foot/foot.ini": None,
    "~/.config/mako/config": None,
    "~/.config/mimeapps.list": "configs/live/mimeapps.list",
    "~/.local/bin/sable-window-control": "configs/desktop/waybar/sable-window-control",
    "~/.local/bin/sable-workspace-control": "configs/desktop/waybar/sable-workspace-control",
    "~/.local/bin/sable-workspace-label": "configs/desktop/waybar/sable-workspace-label",
    "~/.local/bin/sable-network-status": "configs/desktop/waybar/sable-network-status",
    "~/.local/bin/sable-power-menu": "configs/desktop/waybar/sable-power-menu",
    "~/.local/bin/sable-sensors": "configs/desktop/waybar/sable-sensors",
    "~/.local/bin/sable-desktop-deploy": "scripts/admin/sable-desktop-deploy",
    "~/.local/bin/sable-calendar": None,
    "~/.local/bin/sable-ardour-control": None,
    "~/.local/bin/sable-screencap-control": None,
    "~/.local/bin/sable-screencap-gui": None,
    "~/.local/bin/.screencap": None,
    "~/.rip": None,
    "~/.local/bin/sable-vpn-watchdog": None,
    "~/.local/bin/sable-wg-notice": None,
    "~/.local/bin/.vpn-start": None,
    "~/.local/bin/.vpn-stop": None,
    "/usr/local/sbin/sable-wg-recovery": None,
    "/usr/local/bin/wifi-connect": None,
}
def run(args):
    try:
        p = subprocess.run(args, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL,
                           check=False, timeout=8)
        return p.stdout if p.returncode == 0 else None
    except (OSError, subprocess.TimeoutExpired):
        return None

def digest(data):
    return hashlib.sha256(data).hexdigest()

def private_write(path, data):
    path.parent.mkdir(parents=True, exist_ok=True, mode=0o700)
    with path.open("xb") as f:
        f.write(data)
    path.chmod(0o600)

def capture(stage, source, dest, mapping=None, image=False, commit=None):
    row = {"source": str(source), "staged": dest.as_posix(), "repo_path": mapping}
    try:
        if source.is_symlink():
            raise ValueError("SYMLINK_REVIEW")
        meta = source.lstat()
        if not stat.S_ISREG(meta.st_mode):
            raise ValueError("NOT_REGULAR")
        if meta.st_size > MAX_BYTES:
            raise ValueError("TOO_LARGE")
        # Read exact selected files; no recursive copy or execution.
        with source.open("rb") as f:
            data = f.read(MAX_BYTES + 1)
        if len(data) > MAX_BYTES:
            raise ValueError("TOO_LARGE")
        row.update(mode=f"{stat.S_IMODE(meta.st_mode):04o}", bytes=len(data), sha256=digest(data))
        if image and source.suffix.lower() == ".png":
            if not data.startswith(b"\x89PNG\r\n\x1a\n"):
                raise ValueError("NOT_PNG")
        else:
            if b"\x00" in data:
                raise ValueError("BINARY_RECIPE_REQUIRED")
            try:
                data.decode("utf-8")
            except UnicodeError:
                raise ValueError("NON_UTF8_REVIEW")
        old = run(["git", "-C", str(REPO), "show", f"{commit}:{mapping}"]) if mapping and commit else None
        row["git_status"] = "MATCH" if old == data else ("DIFFERENT" if old is not None else "UNMAPPED")
        private_write(stage / dest, data)
        row["status"] = "CAPTURED_PRIVATE"
    except FileNotFoundError:
        row["status"] = "ABSENT"
    except OSError:
        row["status"] = "UNREADABLE_OR_WRITE_FAILED"
    except ValueError as exc:
        row["status"] = str(exc)
    return row

def main():
    if os.geteuid() == 0:
        raise SystemExit("Run as the normal desktop user, not root.")
    os.umask(0o077)
    commit_bytes = run(["git", "-C", str(REPO), "rev-parse", "--verify", "HEAD"])
    if not commit_bytes:
        raise SystemExit("Cannot establish repository revision.")
    commit = commit_bytes.decode().strip()
    stage = Path(tempfile.mkdtemp(prefix="sable-workstation-capture-", dir=HOME))
    rows = []
    for name, mapping in FILES.items():
        if name.startswith("~/"):
            source = HOME / name[2:]
            dest = Path("home") / name[2:]
        else:
            source = Path(name)
            dest = Path("system") / name.lstrip("/")
        rows.append(capture(stage, source, dest, mapping, commit=commit))

    # Only known local icon directory, immediate files, recognized PNG/SVG.
    icons = HOME / ".local/share/icons/sable"
    if icons.is_dir() and not icons.is_symlink():
        for p in sorted(icons.iterdir()):
            if p.suffix.lower() in (".png", ".svg"):
                rows.append(capture(stage, p, Path("home/.local/share/icons/sable") / p.name,
                                    image=True, commit=commit))

    # Actual user and system service fragments, no private WG profiles.
    for scope, unit in (("system", "sable-wg-recovery.service"),
                        ("user", "sable-vpn-watchdog.service")):
        cmd = ["systemctl"] + (["--user"] if scope == "user" else [])
        raw = run(cmd + ["show", "--property=FragmentPath", "--value", "--", unit])
        fragment = raw.decode(errors="replace").strip() if raw else ""
        if fragment and Path(fragment).is_absolute() and "\n" not in fragment:
            rows.append(capture(stage, Path(fragment), Path("units") / scope / unit, commit=commit))
        else:
            rows.append({"source": f"{scope}: {unit}", "status": "FRAGMENT_UNAVAILABLE"})
        drop = run(cmd + ["show", "--property=DropInPaths", "--value", "--", unit])
        if drop and drop.strip():
            rows.append({"source": f"{scope}: {unit}", "status": "DROP_INS_REQUIRE_LOCAL_REVIEW"})

    private_write(stage / "manifest.json", (json.dumps(
        {"format": 1, "git_commit": commit, "assets": rows}, indent=2) + "\n").encode())
    print("=== PRIVATE CANONICAL ASSET STAGING ===")
    print("Repository commit:", commit)
    print("Staging directory:", stage)
    for row in rows:
        name = row.get("staged", row["source"])
        print(f"{row['status']:26s} {name}  {row.get('git_status', '')}"
              f"  {row.get('sha256', '')}")
    print("Captured:", sum(r["status"] == "CAPTURED_PRIVATE" for r in rows))
    print("Review manifest.json and captured contents LOCALLY before promotion.")
    print("Do not upload or commit the private staging directory.")
    print("No deployed files, service states, or Git working tree were modified.")

if __name__ == "__main__":
    main()
