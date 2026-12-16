# man page sections (the `3` in `man 3 printf`)

**Date:** 2026-12-16

## Summary
The number in `man 3 pthread_create` is the manual section. Man pages are
grouped into numbered sections, and one name can exist in several of them.
The number picks which one you get. For C functions you almost always want
section 3.

## Key points
- Syntax: `man [section] name`. Without a section, man shows the first match
  in its search order (usually lowest number first).
- Notation `name(3)` in docs and page headers means "name in section 3".
  The header `pthread_create(3)` shows which section you are reading.
- Common sections:

| Section | Contents | Example |
|---|---|---|
| 1 | user commands / executables | `man 1 ls`, `man 1 gcc` |
| 2 | system calls (kernel API) | `man 2 read`, `man 2 fork` |
| 3 | C library functions | `man 3 printf`, `man 3 malloc` |
| 4 | devices / special files | `man 4 null` |
| 5 | file formats, config files | `man 5 passwd` |
| 6 | games | rarely used |
| 7 | overviews, conventions | `man 7 pthreads`, `man 7 signal` |
| 8 | admin commands | `man 8 mount` |

- Same name, different sections (why the number matters):
  - `printf(1)` is the shell command; `printf(3)` is the C function.
  - `read(2)` is the system call; `read(1p)` is the POSIX shell utility.
  - `man printf` alone gives the shell command, not the C function.
- Section 3 has suffixes: `3p` = POSIX spec version of the page
  (from `manpages-posix-dev`), e.g. `man 3p pthread_create`.
- Section 2 vs 3: a syscall enters the kernel (`write`); a library function
  runs in user space and may call syscalls (`printf` calls `write`).
- Section 7 pages are the best starting point for a topic
  (`man 7 pthreads` lists every pthread function).

## Code / commands
```bash
man 3 printf              # C function (not the shell command)
man 1 printf              # shell command
man -f printf             # list every section containing "printf"
man -k thread             # search by keyword (same as apropos)
man -a printf             # show all matching pages, one after another
man 7 pthreads            # topic overview
./scripts/man-to-md.sh printf 3   # save as man/printf.md
```
