#!/bin/sh
# Optional Sway utility; no automatic installation or hardware assumption.
set -eu
if [ "$#" -ne 1 ]; then
    printf 'Usage: %s OUTPUT_NAME\n' "${0##*/}" >&2
    printf 'Find names with: swaymsg -t get_outputs\n' >&2
    exit 2
fi
case "$1" in
    ''|*[!a-zA-Z0-9_.:-]*)
        printf 'Invalid output identifier.\n' >&2
        exit 2
        ;;
esac
if [ -z "${SWAYSOCK:-}" ] || ! command -v swaymsg >/dev/null 2>&1; then
    printf 'Run in an active Sway session.\n' >&2
    exit 1
fi
# Input is one restricted identifier, not an arbitrary Sway command.
exec swaymsg output "$1" power on
