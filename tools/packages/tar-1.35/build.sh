#!/usr/bin/env bash
set -euo pipefail
export LC_ALL=C
unset TAR_OPTIONS
umask 022

if [[ $# -ne 2 ]]; then
    echo "Usage: $0 SOURCE_ARCHIVE BUILD_PARENT" >&2
    exit 2
fi

if [[ "$(id -u)" -eq 0 ]]; then
    echo "Refusing to compile as root" >&2
    exit 1
fi

HERE=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
ARCHIVE=$(realpath "$1")

mkdir -p "$2"
PARENT=$(realpath "$2")
BUILD=$(mktemp -d "$PARENT/tar-1.35.XXXXXX")

echo "Build directory: $BUILD"

cd "$BUILD"
cp "$ARCHIVE" tar-1.35.tar.xz

sha256sum -c "$HERE/SHA256SUMS.source"

printf '%s  %s\n' \
    bcbe7ce7f2caa9cc9196e051efcbd304de1865a3b1ea7740c15f91fc94e7c6bc \
    "$HERE/tar-1.35-libacl-2.4.0.patch" |
    sha256sum -c -

tar -xf tar-1.35.tar.xz
cd tar-1.35

git apply --check "$HERE/tar-1.35-libacl-2.4.0.patch"
git apply "$HERE/tar-1.35-libacl-2.4.0.patch"

{
    date -u
    uname -a
    gcc --version
    make --version
    ld --version
    pkg-config --modversion libacl
    sha256sum "$HERE/build.sh"
    sha256sum "$HERE/test-tar-acl.sh"
    git -C "$HERE" rev-parse HEAD
} > "$BUILD/build-metadata.txt"

echo "=== CONFIGURE ==="

if ! CONFIG_SITE=/dev/null ./configure --prefix=/usr \
    > "$BUILD/configure.log" 2>&1
then
    tail -n 60 "$BUILD/configure.log"
    exit 1
fi

echo "=== COMPILE ==="

if ! make -j4 > "$BUILD/make.log" 2>&1; then
    tail -n 60 "$BUILD/make.log"
    exit 1
fi

ldd ./src/tar | tee "$BUILD/linkage.log"
grep -q 'libacl.so.1' "$BUILD/linkage.log"

echo "=== ACL/XATTR REGRESSION ==="

bash "$HERE/test-tar-acl.sh" "$PWD/src/tar" |
    tee "$BUILD/regression.log"

echo "=== UPSTREAM TEST SUITE ==="

if ! make -j4 check > "$BUILD/check.log" 2>&1; then
    tail -n 60 "$BUILD/check.log"
    exit 1
fi

tail -n 12 "$BUILD/check.log"

sha256sum ./src/tar > "$BUILD/SHA256SUMS.candidate"

echo "PASS: Validated candidate: $PWD/src/tar"
echo "No installation performed."
