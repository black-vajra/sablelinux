#!/usr/bin/env bash
set -euo pipefail
export LC_ALL=C
unset TAR_OPTIONS
umask 077

TAR="${1:-/usr/bin/tar}"

test -x "$TAR"

TEST=$(mktemp -d /var/tmp/tar-acl-regression.XXXXXX)
trap 'rm -rf -- "$TEST"' EXIT

mkdir -p "$TEST/source/tree" "$TEST/restored"

setfacl -m \
    u:65534:r-x,g:65534:r-x,d:u:65534:r-x,d:g:65534:r-x \
    "$TEST/source/tree"

printf 'SableLinux archive regression\n' \
    > "$TEST/source/tree/payload"

setfacl -m u:65534:rw-,g:65534:r-- \
    "$TEST/source/tree/payload"

mkdir "$TEST/source/tree/no-default"
setfacl -k "$TEST/source/tree/no-default"

python3 - "$TEST/source/tree" <<'PY'
import os
import sys

root = sys.argv[1]
os.setxattr(root, "user.sable_test", b"directory metadata")
os.setxattr(root + "/payload", "user.sable_test", b"file metadata")
PY

printf '\n=== ARCHIVE CREATION ===\n'

"$TAR" --acls --xattrs --format=pax \
    -cpf "$TEST/regression.tar" \
    -C "$TEST/source" tree \
    2>"$TEST/create.stderr"

cat "$TEST/create.stderr"
test ! -s "$TEST/create.stderr"

echo "PASS: Archive created without warnings"

printf '\n=== ARCHIVE RESTORATION ===\n'

"$TAR" --acls --xattrs \
    -xpf "$TEST/regression.tar" \
    -C "$TEST/restored" \
    2>"$TEST/restore.stderr"

cat "$TEST/restore.stderr"
test ! -s "$TEST/restore.stderr"

echo "PASS: Archive restored without warnings"

printf '\n=== ACL AND METADATA COMPARISON ===\n'

for ITEM in tree tree/payload tree/no-default
do
    getfacl -cpn "$TEST/source/$ITEM" \
        > "$TEST/original.acl"

    getfacl -cpn "$TEST/restored/$ITEM" \
        > "$TEST/restored.acl"

    diff -u "$TEST/original.acl" "$TEST/restored.acl"

    test "$(stat -c '%a:%u:%g' "$TEST/source/$ITEM")" = \
         "$(stat -c '%a:%u:%g' "$TEST/restored/$ITEM")"

    echo "PASS: ACL, permissions and ownership: $ITEM"
done

cmp "$TEST/source/tree/payload" \
    "$TEST/restored/tree/payload"

echo "PASS: File contents identical"

printf '\n=== EXTENDED ATTRIBUTE COMPARISON ===\n'

python3 - "$TEST" <<'PY'
import os
import sys

root = sys.argv[1]

for item in ("tree", "tree/payload"):
    original = os.getxattr(
        root + "/source/" + item, "user.sable_test"
    )
    restored = os.getxattr(
        root + "/restored/" + item, "user.sable_test"
    )

    assert original == restored, item
    print("PASS: Extended attributes:", item)
PY

echo "PASS: All archive regression tests"
