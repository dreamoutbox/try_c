# Why thread functions take `void *`

**Date:** 2026-12-16

## Summary
`consumer(void *arg)` in `16-channel/main.c` uses `void *` because
`pthread_create` demands one fixed function signature for every thread, and C
has no generics. `void *` is C's "pointer to anything"; the function casts it
back to the real type (`struct ConsumerArgs *`) on the first line.

## Key points
- `pthread_create` is declared as taking `void *(*start)(void *)`. It is
  library code compiled once, so it cannot know your struct types.
- `void *` means "address of something, type unknown". Any object pointer
  converts to it and back without a cast in C.
- Declaring `void *consumer(struct ConsumerArgs *args)` would be a different
  function type. Passing it to `pthread_create` is undefined behavior
  (gcc warns about incompatible pointer types).
- The cast back is safe only if you passed the matching type:
  `&args[i]` goes in, `struct ConsumerArgs *` comes out.
- Safe pattern: assign immediately, `struct ConsumerArgs *args = arg;`
  (no explicit cast needed in C).
- The return type is `void *` for the same reason; `NULL` means "no result".
- Lifetime: the pointed-to data must outlive the thread. That is why
  `args[]` lives in `main` until after `pthread_join`.
- Same idea elsewhere: `qsort` comparators, `malloc` return value, callbacks
  with a `user_data` pointer.
- Downside: the compiler cannot type-check it. A wrong cast compiles and
  then misbehaves at runtime.

## Code / commands
```c
/* Required shape for any thread function */
static void *consumer(void *arg)
{
    struct ConsumerArgs *args = arg; /* recover the real type */
    ...
}

pthread_create(&consumers[i], NULL, consumer, &args[i]);
```

## Open questions / next steps
- Add a function-pointer lesson to explain the `void *(*start)(void *)` syntax.
