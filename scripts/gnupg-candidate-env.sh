#!/usr/bin/env bash
# Source within a dedicated Bash subshell.
# Usage: source scripts/gnupg-candidate-env.sh /path/to/review

if [[ "${BASH_SOURCE[0]}" == "$0" ]]; then
    echo "This helper must be sourced, not executed." >&2
    exit 2
fi

sable_gnupg_candidate_env() {
    local root stage

    if [[ $# -ne 1 ]]; then
        echo "Expected one candidate review directory." >&2
        return 2
    fi

    root=$(realpath -e -- "$1") || return 1

    for stage in stage-libgpg-error stage-libgcrypt stage-gnutls; do
        test -d "$root/$stage/usr/lib" || return 1
        test -d "$root/$stage/usr/include" || return 1
    done

    test -x "$root/stage-libgpg-error/usr/bin/gpgrt-config" || return 1
    test -x "$root/candidate-tools/gpgrt-config" || return 1
    test -d "$root/candidate-sdk/lib/pkgconfig" || return 1

    export SABLE_GPGRT_CONFIG="$root/stage-libgpg-error/usr/bin/gpgrt-config"
    export SABLE_GPGRT_LIBDIR="$root/candidate-sdk/lib"
    export GPGRT_CONFIG="$root/candidate-tools/gpgrt-config"

    export PATH="$root/candidate-tools:$PATH"

    unset PKG_CONFIG_LIBDIR PKG_CONFIG_SYSROOT_DIR

    export PKG_CONFIG_PATH="$root/candidate-sdk/lib/pkgconfig:/usr/lib64/pkgconfig:/usr/lib/pkgconfig"

    export CPPFLAGS="-I$root/stage-libgpg-error/usr/include -I$root/stage-libgcrypt/usr/include -I$root/stage-gnutls/usr/include"

    export LDFLAGS="-L$root/stage-libgpg-error/usr/lib -L$root/stage-libgcrypt/usr/lib -L$root/stage-gnutls/usr/lib"

    export LD_LIBRARY_PATH="$root/stage-libgpg-error/usr/lib:$root/stage-libgcrypt/usr/lib:$root/stage-gnutls/usr/lib"
}

sable_gnupg_candidate_env "$@"
