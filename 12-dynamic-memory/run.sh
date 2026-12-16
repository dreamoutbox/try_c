#!/usr/bin/env bash
# Compile and run heap.c.
# Usage: ./12-dynamic-memory/run.sh   (works from any directory)
set -euo pipefail

LESSON_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="$LESSON_DIR/build"

mkdir -p "$BUILD_DIR"

# -Wall -Wextra: show common mistakes; -std=c17: use the C17 standard.
gcc -Wall -Wextra -std=c17 -o "$BUILD_DIR/heap" "$LESSON_DIR/heap.c"

"$BUILD_DIR/heap"
