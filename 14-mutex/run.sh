#!/usr/bin/env bash
# Compile and run mutex.c.
# Usage: ./14-mutex/run.sh   (works from any directory)
set -euo pipefail

LESSON_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="$LESSON_DIR/build"

mkdir -p "$BUILD_DIR"

# -Wall -Wextra: show common mistakes; -std=c17: use the C17 standard.
# -pthread: enable POSIX threads (compile and link flag).
gcc -Wall -Wextra -std=c17 -D_DEFAULT_SOURCE -pthread -o "$BUILD_DIR/mutex" "$LESSON_DIR/mutex.c"

"$BUILD_DIR/mutex"
