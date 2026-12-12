#!/bin/bash
set -euo pipefail

ROOT=/srv/research
EXPECTED_UUID=294a83a5-a19a-48d3-806b-a8f640e8a8f9
EXPECTED_GID=3000

fail() {
    printf 'FAIL: %s\n' "$*" >&2
    exit 1
}

if (( $# != 1 )); then
    fail "Usage: $0 SHARED_DATA_DIRECTORY"
fi

mountpoint -q "$ROOT" ||
    fail "Research filesystem is not mounted."

RECORDS=$(findmnt -n -o TARGET --mountpoint "$ROOT") ||
    fail "Cannot inspect research mount."

test "$RECORDS" = "$ROOT" ||
    fail "Ambiguous research mount configuration."

UUID=$(findmnt -n -o UUID --mountpoint "$ROOT")

test "$UUID" = "$EXPECTED_UUID" ||
    fail "Unexpected research filesystem UUID."

OPTIONS=$(findmnt -n -o OPTIONS --mountpoint "$ROOT")

case ",$OPTIONS," in
    *,ro,*) fail "Research filesystem is read-only." ;;
    *,rw,*) ;;
    *) fail "Research filesystem is not writable." ;;
esac

id -G | tr ' ' '\n' | grep -qx "$EXPECTED_GID" ||
    fail "Executing user lacks research group membership."

TARGET=$(realpath -e -- "$1") ||
    fail "Requested data directory does not exist."

case "$TARGET" in
    "$ROOT"/*) ;;
    *) fail "Requested directory is outside research storage." ;;
esac

test -d "$TARGET" ||
    fail "Requested path is not a directory."

TARGET_UUID=$(findmnt -n -o UUID --target "$TARGET")

test "$TARGET_UUID" = "$EXPECTED_UUID" ||
    fail "Requested directory is on an unexpected filesystem."

TARGET_OPTIONS=$(findmnt -n -o OPTIONS --target "$TARGET") ||
    fail "Cannot inspect requested directory mount."

case ",$TARGET_OPTIONS," in
    *,ro,*) fail "Requested directory mount is read-only." ;;
    *,rw,*) ;;
    *) fail "Requested directory mount is not writable." ;;
esac

test -r "$TARGET" &&
test -w "$TARGET" &&
test -x "$TARGET" ||
    fail "Insufficient data directory access."

printf 'PASS: Research storage guard: %s\n' "$TARGET"
