#!/bin/bash
set -euo pipefail

SRC="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
DEST=/usr/local/lib/sable-git-sync-v0.2.0
CLI=/usr/local/bin/sable-git-sync-v2

if test "$(id -u)" = 0; then
    echo "Run as the ordinary administrative user." >&2
    exit 1
fi

for directory in \
    / /usr /usr/local /usr/local/bin /usr/local/lib
do
    test ! -L "$directory"
    test "$(stat -c '%a:%u:%g' "$directory")" = "755:0:0"
done

(
    cd "$SRC"
    sha256sum -c SHA256SUMS
)

sudo -v

if sudo test -e "$DEST"; then
    test ! -L "$DEST"
    test "$(stat -c '%a:%u:%g' "$DEST")" = "755:0:0"
fi

sudo install -d -o root -g root -m 755 "$DEST"

for file in "$SRC"/candidate/sync_*.py; do
    sudo install -o root -g root -m 644 \
        "$file" "$DEST/"
done

sudo install -o root -g root -m 644 \
    "$SRC/candidate/git-sync.json" \
    "$DEST/git-sync.json"

TMP="$(mktemp -d)"
trap 'rm -f -- "$TMP/program" "$TMP/launcher"; rmdir -- "$TMP"' EXIT

python3 - "$SRC/candidate/sable-git-sync-v2" "$TMP/program" <<'PY'
import sys
from pathlib import Path

source = Path(sys.argv[1]).read_text()

old = "validate_config_file(config_path, os.getuid())"
new = "validate_config_file(config_path, 0)"

assert source.count(old) == 1

source = source.replace(old, new, 1)

compile(source, sys.argv[2], "exec")

Path(sys.argv[2]).write_text(source)
PY

sudo install -o root -g root -m 644 \
    "$TMP/program" "$DEST/sable-git-sync-v2"

cat > "$TMP/launcher" <<'LAUNCHER'
#!/bin/bash
set -euo pipefail

for argument in "$@"; do
    case "$argument" in
        --dry-run|--version|--list|--recover-status)
            exec /usr/bin/python3 -E -s -B \
                /usr/local/lib/sable-git-sync-v0.2.0/sable-git-sync-v2 \
                "$@"
            ;;
    esac
done

echo "FAIL: Production write mode is not yet authorized." >&2
exit 1
LAUNCHER

sudo install -o root -g root -m 755 \
    "$TMP/launcher" "$CLI"

printf '\n=== INSTALLED MODULE VERIFICATION ===\n'

for file in "$SRC"/candidate/sync_*.py; do
    cmp "$file" "$DEST/$(basename "$file")"
done

cmp "$SRC/candidate/git-sync.json" "$DEST/git-sync.json"
cmp "$TMP/program" "$DEST/sable-git-sync-v2"
cmp "$TMP/launcher" "$CLI"

"$CLI" --version
"$CLI" --list
"$CLI" --recover-status

echo "PASS: Read-only installation completed."
