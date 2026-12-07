#!/usr/bin/env python3

"""Configuration and argument validation for sable-git-sync."""

import argparse
import json
import re
import uuid
from pathlib import Path


VERSION = "0.2.0"


def require(condition, message):
    if not condition:
        raise ValueError(message)


def unique_keys(pairs):
    result = {}
    for key, value in pairs:
        require(key not in result, f"Duplicate key: {key}")
        result[key] = value
    return result


def load_config(path):
    with open(path, encoding="utf-8") as stream:
        cfg = json.load(stream, object_pairs_hook=unique_keys)

    require(isinstance(cfg, dict), "Invalid configuration object")
    require(cfg["schema_version"] == 1, "Unsupported schema")
    require(cfg["utility_version"] == VERSION, "Version mismatch")
    require(cfg["mountpoint"] == "/mnt/one", "Unexpected mountpoint")

    hosts = cfg["hosts"]
    repos = cfg["repositories"]

    require(
        set(hosts) == {"SableLinux", "pots"},
        "Unexpected host configuration"
    )

    for name, host in hosts.items():
        require(
            re.fullmatch(r"[a-z_][a-z0-9_-]*", host["user"]),
            f"Invalid username: {name}"
        )

        for key in ("uid", "gid"):
            require(
                type(host[key]) is int and host[key] > 0,
                f"Invalid numeric identity: {name}/{key}"
            )

        require(
            host["home"] == f'/home/{host["user"]}',
            f"Invalid home directory: {name}"
        )

        uuid.UUID(host["filesystem_uuid"])

        destination = host["destination"]

        require(
            destination in hosts and destination != name,
            f"Invalid destination: {name}"
        )

    require(
        len({h["filesystem_uuid"] for h in hosts.values()}) == len(hosts),
        "Duplicate filesystem identities"
    )

    require(bool(repos), "No configured repositories")

    require(
        cfg["default_repository"] in repos,
        "Unknown default repository"
    )

    for name, repo in repos.items():
        require(
            re.fullmatch(r"[a-z][a-z0-9-]*", name),
            f"Invalid repository selector: {name}"
        )

        require(
            re.fullmatch(r"[A-Za-z0-9][A-Za-z0-9._-]*",
                         repo["directory"]),
            f"Invalid repository directory: {name}"
        )

        require(
            repo["branch"] in {"main", "development"},
            f"Unsupported branch: {name}"
        )

        require(
            re.fullmatch(
                r"black-vajra/[A-Za-z0-9][A-Za-z0-9._-]*",
                repo["remote"]
            ),
            f"Unexpected repository namespace: {name}"
        )

    require(
        len({r["directory"] for r in repos.values()}) == len(repos),
        "Duplicate repository directories"
    )

    require(
        len({r["remote"] for r in repos.values()}) == len(repos),
        "Duplicate repository remotes"
    )

    return cfg


def remote_matches(url, expected):
    return url in {
        f"git@github.com:{expected}.git",
        f"https://github.com/{expected}.git"
    }


def parse_args(cfg, argv=None):
    parser = argparse.ArgumentParser(prog="sable-git-sync")

    parser.add_argument(
        "repository",
        nargs="?",
        choices=sorted(cfg["repositories"])
    )

    parser.add_argument("--all", action="store_true")
    parser.add_argument("--list", action="store_true")
    parser.add_argument("--dry-run", action="store_true")

    parser.add_argument(
        "--version",
        action="version",
        version=VERSION
    )

    args = parser.parse_args(argv)

    if args.all and args.repository:
        parser.error("--all cannot accompany a repository selector")

    if args.list and (args.all or args.repository or args.dry_run):
        parser.error("--list must be used independently")

    if args.list:
        selected = []
    elif args.all:
        selected = list(cfg["repositories"])
    else:
        selected = [
            args.repository or cfg["default_repository"]
        ]

    return args, selected


def main():
    path = Path(__file__).resolve().with_name("git-sync.json")
    cfg = load_config(path)
    args, selected = parse_args(cfg)

    if args.list:
        for name, repo in cfg["repositories"].items():
            print(f'{name:12} {repo["branch"]:12} {repo["remote"]}')
        return

    print(f"Selected: {', '.join(selected)}")
    print(f"Dry run: {args.dry_run}")
    print("CONFIGURATION ONLY: Synchronization not implemented.")


if __name__ == "__main__":
    main()
