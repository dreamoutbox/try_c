# Learning unfamiliar C APIs (pthread_create / pthread_join)

**Date:** 2026-12-16

## Summary
Lines 56, 60, 65 of `13-threads/main.c` are `pthread_create` / `pthread_join`
calls. You do not memorize C APIs; you learn to read their contract (header,
man page, signature) and confirm it with a small experiment. Examples give the
first foothold, practice builds the reading skill. Internal libraries work the
same way, just with different sources of truth.

## Key points
- Nobody memorizes signatures. Experts know *that* a thing exists and where to
  look up the exact form.
- Examples teach the shape; the contract (man page, header) teaches the rules:
  ownership, lifetime, error codes, thread-safety.

### Reading a signature
```c
int pthread_create(pthread_t *thread, const pthread_attr_t *attr,
                   void *(*start)(void *), void *arg);
```
- `pthread_t *thread`: out-parameter, the function fills it in.
- `const ... *attr`: `const` = read only; `NULL` usually means "defaults".
- `void *(*start)(void *)`: callback; shape is fixed by the API.
- `void *arg`: opaque user data handed to the callback.
- `int` return: almost always `0` = success, else an error code. Check it.
- Naming hints: `*_init/_destroy`, `*_create/_free`, `*_open/_close` come in
  pairs; whoever acquires must release.

### Where to look (public libraries)
- `man 3 pthread_create` (installed by `manpages-dev`/`manpages-posix-dev`).
- The header itself: `/usr/include/pthread.h`, or `grep -rn name /usr/include`.
- POSIX spec online, `cppreference.com` (standard C), vendor docs.
- `man -k keyword` (or `apropos`) to search when you do not know the name.

### Where to look (new or internal libraries)
- Read order: header files (the real contract) -> doc comments -> tests ->
  examples/tools -> callers elsewhere in the codebase -> source.
- Tests and existing callers show real usage and edge cases better than docs.
- `grep -rn "function_name"` across the repo: copy the *pattern* the team
  already uses, then verify why it works.
- Ask the owner, then write down the answer as a comment or doc (fix the gap).
- Write a tiny throwaway program (a "spike") that calls the function and
  prints results. Cheap, and it answers ownership/error questions fast.
- Questions to answer for every function: who allocates? who frees? can it
  return NULL/error? is it thread-safe? does it keep my pointer after return?
  what are the units/ranges?
- Wrap awkward APIs in your own small functions so the sharp edges live in one
  place.
- Add asserts and error checks at the boundary while you are still unsure.

### Tools that teach you faster
- Compile with `-Wall -Wextra` (wrong types and missing returns are caught).
- `valgrind` / `-fsanitize=address,undefined,thread`: reveal wrong guesses.
- `gdb`: step into the call and inspect arguments.
- `ctags` / `clangd` (editor go-to-definition): jump to declarations.
- `nm -D lib.so`, `objdump -T`: list symbols when only a binary exists.
- `ltrace` / `strace`: see which library/system calls a program really makes.

### Practice path
1. Copy a working example, run it.
2. Change one thing, predict the result, run to check.
3. Break it on purpose (remove `join`, pass a bad pointer) and read the error.
4. Re-implement a small piece yourself (we did this with the channel).
5. Read other people's code (small, well-regarded C projects).

## Code / commands
```bash
man 3 pthread_create
man -k thread
grep -rn "pthread_join" /usr/include
gcc -Wall -Wextra -fsanitize=address,undefined -g main.c
```

## Open questions / next steps
- Add a function-pointer lesson (callbacks like `void *(*start)(void *)`).
- Add a gdb lesson.
