#!/usr/bin/env bash
# Compile and run semaphore.c.
# Usage: ./15-semaphore/run.sh   (works from any directory)
set -euo pipefail

LESSON_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="$LESSON_DIR/build"

mkdir -p "$BUILD_DIR"

# -Wall -Wextra: show common mistakes; -std=c17: use the C17 standard.
# -pthread: enable POSIX threads (compile and link flag).
gcc -Wall -Wextra -std=c17 -D_DEFAULT_SOURCE -pthread -o "$BUILD_DIR/semaphore" "$LESSON_DIR/semaphore.c"

"$BUILD_DIR/semaphore"
