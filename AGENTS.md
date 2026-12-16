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
    ├── <name>.c            # heavily commented example code
    └── run.sh              # compiles into ./build/ and runs the lesson
```

Current lessons:

- `01-hello-world/` - `hello.c`, `run.sh`
- `02-variables-types/` - `types.c`, `run.sh`
- `03-math-operators/` - `math.c`, `run.sh` (links `-lm`)
- `04-input/` - `input.c`, `run.sh` (reads stdin)
- `05-if-else/` - `conditions.c`, `run.sh` (if/else, switch, enum)
- `06-loops/` - `loops.c`, `run.sh`
- `07-functions/` - `functions.c`, `run.sh`
- `08-arrays/` - `arrays.c`, `run.sh`
- `09-strings/` - `strings.c`, `run.sh`
- `10-pointers/` - `pointers.c`, `run.sh`
- `11-structs-enums/` - `structs.c`, `run.sh`
- `12-dynamic-memory/` - `heap.c`, `run.sh` (malloc/free, try valgrind)
- `13-threads/` - `threads.c`, `run.sh` (pthreads basics: create, join, results, links `-pthread`)
- `14-mutex/` - `mutex.c`, `run.sh` (data race vs mutex)
- `15-semaphore/` - `semaphore.c`, `run.sh` (counting semaphore, signaling)
- `16-channel/` - `channel.c`, `run.sh` (channel built from mutex + condition variables)

## Conventions

- Each lesson is self-contained: a `.c` file plus a `run.sh`.
- `run.sh` must work from any directory and write binaries to the lesson's `build/` (git-ignored).
- Compile with `gcc -Wall -Wextra -std=c17`.
- Comments explain why, aimed at a beginner.
- Update the lesson list above when adding a lesson.
