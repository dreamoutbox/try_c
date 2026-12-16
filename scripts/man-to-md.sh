#!/usr/bin/env bash
# Save a man page as a readable markdown file at <project-root>/man/<name>.md,
# so it can be opened in the editor instead of scrolled in the terminal.
#
# Usage:
#   ./scripts/man-to-md.sh pthread_create
#   ./scripts/man-to-md.sh printf 3        # pick a section (3 = C library)
# Requires: man-db and manpages-dev (see scripts/setup.sh).
set -euo pipefail

if [ $# -lt 1 ] || [ $# -gt 2 ]; then
    echo "Usage: $0 <function-name> [section]" >&2
    exit 1
fi

NAME="$1"
SECTION="${2:-}"

# Reject names like "../x" so the output always stays inside man/.
if [[ ! "$NAME" =~ ^[A-Za-z0-9_.+-]+$ ]]; then
    echo "Invalid name: $NAME" >&2
    exit 1
fi

PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
OUT_DIR="$PROJECT_ROOT/man"
OUT_FILE="$OUT_DIR/$NAME.md"

# Default to section 3 (C library) first, then fall back to any section,
# because most C learning lookups are library functions.
if [ -n "$SECTION" ]; then
    SECTIONS=("$SECTION")
else
    SECTIONS=(3 2 "")
fi

mkdir -p "$OUT_DIR"

for section in "${SECTIONS[@]}"; do
    # MANWIDTH fixes the line width; col -bx strips backspace bold/underline.
    if text="$(MANWIDTH=80 man -P cat ${section:+"$section"} "$NAME" 2>/dev/null | col -bx)" \
        && [ -n "$text" ]; then
        {
            echo "# man ${section:+($section) }$NAME"
            echo
            echo '```text'
            echo "$text"
            echo '```'
        } > "$OUT_FILE"
        echo "Wrote $OUT_FILE"
        exit 0
    fi
done

echo "No manual entry for '$NAME'. Try: man -k $NAME" >&2
exit 1
