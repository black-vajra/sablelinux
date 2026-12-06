#!/usr/bin/env bash
# Shared configuration parser for encrypted research storage.

research_abort() {
    echo "ERROR: $*" >&2
    exit 1
}

research_load_config() {
    local conf=/etc/sablelinux/research-storage.conf
    local line key value
    local -A settings=()

    [[ -f "$conf" && -r "$conf" && ! -L "$conf" ]] \
        || research_abort "Invalid or missing configuration: $conf"

    [[ "$(stat -c '%u:%g:%a' "$conf")" == "0:0:644" ]] \
        || research_abort "Unexpected configuration ownership or mode"

    while IFS= read -r line || [[ -n "$line" ]]; do
        case "$line" in
            ''|\#*) continue ;;
        esac

        [[ "$line" == *=* ]] \
            || research_abort "Malformed configuration entry"

        key=${line%%=*}
        value=${line#*=}

        case "$key" in
            LUKS_UUID|FS_UUID|MAPPER|MOUNTPOINT) ;;
            *) research_abort "Unknown configuration key: $key" ;;
        esac

        [[ ! ${settings[$key]+present} ]] \
            || research_abort "Duplicate configuration key: $key"

        settings[$key]=$value
    done < "$conf"

    LUKS_UUID=${settings[LUKS_UUID]:-}
    FS_UUID=${settings[FS_UUID]:-}
    MAPPER=${settings[MAPPER]:-}
    MOUNTPOINT=${settings[MOUNTPOINT]:-}

    local uuid_pattern
    uuid_pattern='^[0-9a-fA-F]{8}-[0-9a-fA-F]{4}-[0-9a-fA-F]{4}-[0-9a-fA-F]{4}-[0-9a-fA-F]{12}$'

    [[ "$LUKS_UUID" =~ $uuid_pattern ]] \
        || research_abort "Invalid LUKS UUID"

    [[ "$FS_UUID" =~ $uuid_pattern ]] \
        || research_abort "Invalid filesystem UUID"

    [[ "$MAPPER" =~ ^[a-zA-Z0-9_][a-zA-Z0-9_-]*$ ]] \
        || research_abort "Invalid mapper name"

    [[ "$MOUNTPOINT" == /srv/research ]] \
        || research_abort "Unsupported research mountpoint"

    DEVICE="/dev/disk/by-uuid/$LUKS_UUID"
    TARGET="/dev/mapper/$MAPPER"
}
