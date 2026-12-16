# try_c

Small, heavily commented C examples for learning the language, from hello
world to threads. Each lesson is self-contained.

## Setup

Installs gcc, make, gdb, valgrind and friends via apt (Debian/Ubuntu):

```bash
./scripts/setup.sh
```

## Running a lesson

Every lesson has a `run.sh` that compiles into the lesson's `build/` folder
and runs the binary. It works from any directory:

```bash
./01-hello-world/run.sh
./10-pointers/run.sh
```

Lesson 04 reads from stdin, so type input or pipe it:

```bash
echo "Alice 30" | ./04-input/run.sh
```

To debug memory use, run the built binary directly:

```bash
valgrind ./12-dynamic-memory/build/heap
```

## Lessons

| # | Folder | Topic |
|---|---|---|
| 01 | `01-hello-world` | printf, program structure |
| 02 | `02-variables-types` | variables and types |
| 03 | `03-math-operators` | arithmetic, `math.h` (links `-lm`) |
| 04 | `04-input` | reading stdin |
| 05 | `05-if-else` | if/else, switch, enum |
| 06 | `06-loops` | for, while, do-while |
| 07 | `07-functions` | functions, pass by value |
| 08 | `08-arrays` | arrays |
| 09 | `09-strings` | strings |
| 10 | `10-pointers` | pointers |
| 11 | `11-structs-enums` | structs and enums |
| 12 | `12-dynamic-memory` | malloc/free |
| 13 | `13-threads` | pthread create/join |
| 14 | `14-mutex` | data race vs mutex |
| 15 | `15-semaphore` | counting semaphore, signaling |
| 16 | `16-channel` | channel built from mutex + condition variables |
| 17 | `17-rwlock` | read-write lock |

## Layout

```
.
├── scripts/        # setup.sh, man-to-md.sh
├── notes/          # study notes on questions that came up
├── man/            # generated man pages (git-ignored)
└── NN-lesson-name/
    ├── main.c      # entry point, commented for beginners
    ├── run.sh      # compile into ./build/ and run
    └── build/      # binaries (git-ignored)
```

## Conventions

- One folder per lesson, numbered in learning order.
- The entry point is always `main.c`; extra code goes in sibling `.c`/`.h`
  files (see `16-channel`).
- `run.sh` must work from any directory and write only to `build/`.
- Compile with `gcc -Wall -Wextra -std=c17`; lessons must build without
  warnings.
- Comments explain why, aimed at a beginner.
- Update the lesson list in `AGENTS.md` and this README when adding a lesson.

## Reading man pages as markdown

Writes `man/<name>.md` instead of scrolling in the terminal. Tries section 3
(C library), then 2 (syscalls), then any:

```bash
./scripts/man-to-md.sh pthread_create
./scripts/man-to-md.sh read 2
```
