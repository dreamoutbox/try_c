# AGENTS.md

Repository for learning C through small, commented examples.

## Structure

```
.
├── AGENTS.md
├── .gitignore
├── scripts/
│   └── setup.sh            # apt-installs the C toolchain
└── NN-lesson-name/         # one folder per lesson, numbered in order
    ├── main.c              # heavily commented example code (entry point)
    └── run.sh              # compiles into ./build/ and runs the lesson
```

Current lessons:

- `01-hello-world/` - `main.c`, `run.sh`
- `02-variables-types/` - `main.c`, `run.sh`
- `03-math-operators/` - `main.c`, `run.sh` (links `-lm`)
- `04-input/` - `main.c`, `run.sh` (reads stdin)
- `05-if-else/` - `main.c`, `run.sh` (if/else, switch, enum)
- `06-loops/` - `main.c`, `run.sh`
- `07-functions/` - `main.c`, `run.sh`
- `08-arrays/` - `main.c`, `run.sh`
- `09-strings/` - `main.c`, `run.sh`
- `10-pointers/` - `main.c`, `run.sh`
- `11-structs-enums/` - `main.c`, `run.sh`
- `12-dynamic-memory/` - `main.c`, `run.sh` (malloc/free, try valgrind)
- `13-threads/` - `main.c`, `run.sh` (pthreads basics: create, join, results, links `-pthread`)
- `14-mutex/` - `main.c`, `run.sh` (data race vs mutex)
- `15-semaphore/` - `main.c`, `run.sh` (counting semaphore, signaling)
- `16-channel/` - `main.c`, `channel.c`, `channel.h`, `run.sh` (channel built from mutex + condition variables)
- `17-rwlock/` - `main.c`, `run.sh` (read-write lock: many readers or one writer)

## Conventions

- Each lesson is self-contained: a `main.c` (the entry point) plus a `run.sh`. Extra code goes in sibling `.c`/`.h` files.
- `run.sh` must work from any directory and write binaries to the lesson's `build/` (git-ignored).
- Compile with `gcc -Wall -Wextra -std=c17`.
- Comments explain why, aimed at a beginner.
- Update the lesson list above when adding a lesson.
