# C Source File Naming Conventions

**Date:** 2026-12-16

## Summary
C does not care what a source file is called; the compiler only looks for a
function named `main()`. `main.c` is a convention, not a rule. We adopted it
for every lesson in this repo and split the channel lesson into several files.

## Key points
- Tutorials and single-file programs are often named after the topic
  (`hello.c`); real projects use `main.c` or `src/main.c` for the entry point.
- Multi-program projects name files after the binary (e.g. `curl.c`).
- Libraries have no `main()`; just `.c` / `.h` files grouped by topic.
- Each `.c` is paired with a same-named `.h` declaring its public API;
  headers use include guards (`#ifndef X_H`) or `#pragma once`.
- Use lowercase `snake_case` names. Keep `main.c` small: set up and delegate.
- Typical layout: `src/`, `include/`, `tests/`, `Makefile`/`CMakeLists.txt`,
  `build/`.

## Code / commands
```bash
gcc -Wall -Wextra -std=c17 -pthread -o build/channel main.c channel.c
```
