#!/usr/bin/env bash
# Install everything needed to learn C on Debian/Ubuntu.
# Usage: ./scripts/setup.sh
set -euo pipefail

PACKAGES=(
    build-essential   # gcc, g++, make, libc headers
    gdb               # step-through debugger
    valgrind          # memory leak / invalid access detector
    clang             # second compiler with friendlier error messages
    clang-format      # code formatter
    clang-tidy        # static analysis / linter
    cppcheck          # extra static analysis
    cmake             # build system for larger projects
    bear              # generates compile_commands.json for editors
    man-db            # man pages viewer
    manpages-dev      # man pages for C library functions (man 3 printf)
    manpages-posix-dev
)

if ! command -v apt-get >/dev/null 2>&1; then
    echo "This script supports apt-based systems only." >&2
    exit 1
fi

SUDO=""
if [ "$(id -u)" -ne 0 ]; then
    SUDO="sudo"
fi

$SUDO apt-get update
$SUDO apt-get install -y "${PACKAGES[@]}"

echo
echo "Installed versions:"
gcc --version | head -1
clang --version | head -1
gdb --version | head -1
valgrind --version
make --version | head -1
