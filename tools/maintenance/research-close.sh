#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
source "$SCRIPT_DIR/research-storage-common.sh"
research_load_config

abort() {
    echo "ERROR: $*" >&2
    exit 1
}

if [[ ! -b "$TARGET" ]]; then
    if findmnt --mountpoint "$MOUNTPOINT" >/dev/null; then
        abort "Unexpected mount at $MOUNTPOINT"
    fi

    echo "Research volume already closed."
    exit 0
fi

BACKING=$(sudo cryptsetup status "$MAPPER" |
    awk '$1 == "device:" {print $2}')

[[ -b "$DEVICE" ]] \
    || abort "Expected research device unavailable"

[[ "$(readlink -f "$BACKING")" == "$(readlink -f "$DEVICE")" ]] \
    || abort "Unexpected mapper backing device"

ACTUAL_UUID=$(sudo blkid -s UUID -o value "$TARGET")

[[ "$ACTUAL_UUID" == "$FS_UUID" ]] \
    || abort "Filesystem UUID mismatch"

if findmnt --mountpoint "$MOUNTPOINT" >/dev/null; then
    CURRENT=$(findmnt -n -o UUID --mountpoint "$MOUNTPOINT")

    [[ "$CURRENT" == "$FS_UUID" ]] \
        || abort "Unexpected mounted filesystem"

    echo "Unmounting research volume..."

    sudo umount "$MOUNTPOINT" \
        || abort "Unmount failed; container remains open"
fi

echo "Closing encrypted research container..."

sudo cryptsetup close "$MAPPER" \
    || abort "Container closure failed"

echo "Research volume safely closed."
