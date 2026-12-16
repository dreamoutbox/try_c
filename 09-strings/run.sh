#!/usr/bin/env bash
# Compile and run strings.c.
# Usage: ./09-strings/run.sh   (works from any directory)
set -euo pipefail

LESSON_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="$LESSON_DIR/build"

mkdir -p "$BUILD_DIR"

# -Wall -Wextra: show common mistakes; -std=c17: use the C17 standard.
gcc -Wall -Wextra -std=c17 -o "$BUILD_DIR/strings" "$LESSON_DIR/strings.c"

"$BUILD_DIR/strings"
