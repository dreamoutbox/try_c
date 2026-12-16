#!/usr/bin/env bash
# Compile and run conditions.c.
# Usage: ./05-if-else/run.sh   (works from any directory)
set -euo pipefail

LESSON_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="$LESSON_DIR/build"

mkdir -p "$BUILD_DIR"

# -Wall -Wextra: show common mistakes; -std=c17: use the C17 standard.
gcc -Wall -Wextra -std=c17 -o "$BUILD_DIR/conditions" "$LESSON_DIR/conditions.c"

"$BUILD_DIR/conditions"
