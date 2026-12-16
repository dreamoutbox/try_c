#!/usr/bin/env bash
# Compile and run main.c.
# Usage: ./03-math-operators/run.sh   (works from any directory)
set -euo pipefail

LESSON_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="$LESSON_DIR/build"

mkdir -p "$BUILD_DIR"

# -Wall -Wextra: show common mistakes; -std=c17: use the C17 standard.
# -lm links the math library (needed for sqrt, pow, ...).
gcc -Wall -Wextra -std=c17 -o "$BUILD_DIR/math" "$LESSON_DIR/main.c" -lm

"$BUILD_DIR/math"
