#!/usr/bin/env bash
# Compile and run arrays.c.
# Usage: ./08-arrays/run.sh   (works from any directory)
set -euo pipefail

LESSON_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="$LESSON_DIR/build"

mkdir -p "$BUILD_DIR"

# -Wall -Wextra: show common mistakes; -std=c17: use the C17 standard.
gcc -Wall -Wextra -std=c17 -o "$BUILD_DIR/arrays" "$LESSON_DIR/arrays.c"

"$BUILD_DIR/arrays"
