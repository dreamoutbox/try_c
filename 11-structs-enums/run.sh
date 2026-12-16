#!/usr/bin/env bash
# Compile and run structs.c.
# Usage: ./11-structs-enums/run.sh   (works from any directory)
set -euo pipefail

LESSON_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="$LESSON_DIR/build"

mkdir -p "$BUILD_DIR"

# -Wall -Wextra: show common mistakes; -std=c17: use the C17 standard.
gcc -Wall -Wextra -std=c17 -o "$BUILD_DIR/structs" "$LESSON_DIR/structs.c"

"$BUILD_DIR/structs"
