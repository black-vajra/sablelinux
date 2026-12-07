#!/bin/bash
set -euo pipefail
umask 077

if (( $# != 3 )); then
    echo "Usage: $0 PROFILE WHEELHOUSE DESTINATION"
    exit 2
fi

PROFILE=$(realpath -e -- "$1")
WHEELHOUSE=$(realpath -e -- "$2")
DESTINATION=$(realpath -m -- "$3")

test -s "$PROFILE/requirements.lock"
test -s "$PROFILE/SHA256SUMS"
test -s "$PROFILE/installed-packages.txt"

test ! -e "$3"
test ! -L "$3"
test ! -e "$DESTINATION"

printf 'Verifying wheelhouse integrity...\n'

(
    cd "$WHEELHOUSE"
    sha256sum --quiet -c "$PROFILE/SHA256SUMS"
)

printf 'Creating isolated environment...\n'

mkdir -- "$DESTINATION"

python3 -m venv "$DESTINATION"

PYTHON="$DESTINATION/bin/python"

"$PYTHON" -m pip --isolated \
    --disable-pip-version-check \
    install \
    --no-index \
    --no-cache-dir \
    --find-links="$WHEELHOUSE" \
    --only-binary=:all: \
    --require-hashes \
    -r "$PROFILE/requirements.lock"

"$PYTHON" -m pip check

"$PYTHON" -m pip freeze --all \
    > "$DESTINATION/installed-package-manifest.txt"

diff -u \
    "$PROFILE/installed-packages.txt" \
    "$DESTINATION/installed-package-manifest.txt"

echo "PASS: Runtime reconstruction."
