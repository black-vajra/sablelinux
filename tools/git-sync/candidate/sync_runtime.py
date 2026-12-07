#!/usr/bin/env python3

"""Runtime identity and filesystem safeguards."""

import json
import os
import socket
import subprocess
import sys
from pathlib import Path

from sync_config import load_config, parse_args, require


def mount_info(path):
    result = subprocess.run(
        [
            "findmnt",
            "--json",
            "--mountpoint", str(path),
            "--output", "TARGET,SOURCE,UUID,FSTYPE,OPTIONS"
        ],
        capture_output=True,
        text=True
    )

    require(
        result.returncode == 0,
        f"Required filesystem not mounted: {path}"
    )

    mounts = json.loads(result.stdout)["filesystems"]

    require(len(mounts) == 1, f"Ambiguous mount: {path}")

    mount = mounts[0]

    require(
        mount["target"] == str(path),
        f"Unexpected mount target: {path}"
    )

    return mount


def validate_mount(path, expected_uuid, writable):
    mount = mount_info(path)

    require(
        mount["uuid"] == expected_uuid,
        f"Filesystem UUID mismatch: {path}"
    )

    require(
        mount["fstype"] == "ext4",
        f"Unexpected filesystem type: {path}"
    )

    options = set(mount["options"].split(","))

    if writable:
        require(
            "rw" in options and "ro" not in options,
            f"Destination filesystem is read-only: {path}"
        )

    return mount


def validate_runtime(cfg, dry_run=False):
    hostname = socket.gethostname()

    require(hostname in cfg["hosts"], "Unsupported hostname")

    host = cfg["hosts"][hostname]
    destination = cfg["hosts"][host["destination"]]

    require(os.getuid() == host["uid"], "Source UID mismatch")
    require(os.geteuid() == host["uid"], "Effective UID mismatch")
    require(os.getgid() == host["gid"], "Source GID mismatch")
    require(os.getegid() == host["gid"], "Effective GID mismatch")

    require(
        os.environ.get("HOME") == host["home"],
        "Source home directory mismatch"
    )

    source_mount = validate_mount(
        "/", host["filesystem_uuid"], True
    )

    destination_mount = validate_mount(
        cfg["mountpoint"],
        destination["filesystem_uuid"],
        not dry_run
    )

    return host, destination, source_mount, destination_mount


def main():
    config_path = Path(__file__).resolve().with_name("git-sync.json")
    cfg = load_config(config_path)
    args, selected = parse_args(cfg)

    if args.list:
        for name in cfg["repositories"]:
            print(name)
        return

    host, destination, source, target = validate_runtime(
        cfg, args.dry_run
    )

    print(f'PASS: Source identity: {host["user"]}')
    print(f'PASS: Destination identity: {destination["user"]}')
    print(f'PASS: Source filesystem: {source["uuid"]}')
    print(f'PASS: Destination filesystem: {target["uuid"]}')
    print(f'Destination options: {target["options"]}')
    print(f'Selected repositories: {", ".join(selected)}')
    print(f'Dry run: {args.dry_run}')
    print("PASS: Runtime safeguards satisfied.")
    print("VALIDATION ONLY: No synchronization performed.")


if __name__ == "__main__":
    try:
        main()
    except (ValueError, KeyError, TypeError, OSError) as exc:
        print(f"FAIL: {exc}", file=sys.stderr)
        sys.exit(1)
