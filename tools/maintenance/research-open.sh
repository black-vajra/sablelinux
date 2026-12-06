#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
source "$SCRIPT_DIR/research-storage-common.sh"
research_load_config

abort() {
    echo "ERROR: $*" >&2
    exit 1
}

if findmnt --mountpoint "$MOUNTPOINT" >/dev/null; then
    CURRENT=$(findmnt -n -o UUID --mountpoint "$MOUNTPOINT")
    [[ "$CURRENT" == "$FS_UUID" ]] \
        || abort "Unexpected filesystem at $MOUNTPOINT"

    echo "Research volume already mounted."
    exit 0
fi

[[ -b "$DEVICE" ]] \
    || abort "Research device unavailable"

if [[ ! -b "$TARGET" ]]; then
    sudo cryptsetup open "$DEVICE" "$MAPPER"
fi

BACKING=$(sudo cryptsetup status "$MAPPER" |
    awk '$1 == "device:" {print $2}')

[[ "$(readlink -f "$BACKING")" == "$(readlink -f "$DEVICE")" ]] \
    || abort "Unexpected mapper backing device"

ACTUAL_UUID=$(sudo blkid -s UUID -o value "$TARGET")

[[ "$ACTUAL_UUID" == "$FS_UUID" ]] \
    || abort "Filesystem UUID mismatch"

sudo mkdir -p "$MOUNTPOINT"

[[ -z "$(sudo ls -A "$MOUNTPOINT")" ]] \
    || abort "Underlying mountpoint is not empty"

sudo mount -t ext4 "$TARGET" "$MOUNTPOINT"

findmnt --mountpoint "$MOUNTPOINT"
df -h "$MOUNTPOINT"

echo "Research volume ready."
