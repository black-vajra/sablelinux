#!/usr/bin/env bash
set -euo pipefail

HERE=$(cd "$(dirname "$0")" && pwd)
OUT=${1:?Usage: build.sh OUTPUT_PATH}

TMP=$(mktemp)
trap 'rm -f "$TMP"' EXIT

gcc -O2 -Wall -Wextra \
    "$HERE/sable-bluetooth-manager.c" \
    -o "$TMP" \
    $(pkg-config --cflags --libs gtk+-3.0 gio-2.0) \
    -lm

install -m 755 "$TMP" "$OUT"
sha256sum "$OUT"
