/*
 * Lesson 12: Dynamic memory (the heap)
 *
 * Local variables live on the stack and vanish when the function ends.
 * When you need a size known only at runtime, or data that outlives a
 * function, ask the heap with malloc and give it back with free.
 */
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int count = 5;

    /* malloc returns uninitialized bytes, or NULL on failure.
     * calloc zero-fills. Always check the result. */
    int *numbers = malloc((size_t)count * sizeof *numbers);
    if (numbers == NULL) {
        fprintf(stderr, "out of memory\n");
        return 1;
    }

    for (int i = 0; i < count; i++) {
        numbers[i] = (i + 1) * 10;
    }

    /* Grow the block. realloc may move it, so keep the old pointer until
     * you know it succeeded. */
    int bigger_count = 8;
    int *bigger = realloc(numbers, (size_t)bigger_count * sizeof *bigger);
    if (bigger == NULL) {
        free(numbers);
        return 1;
    }
    numbers = bigger;
    for (int i = count; i < bigger_count; i++) {
        numbers[i] = (i + 1) * 10;
    }

    for (int i = 0; i < bigger_count; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");

    /* Every malloc needs exactly one free. Forgetting = memory leak.
     * Using memory after free = undefined behavior. Setting the pointer
     * to NULL afterwards makes accidental reuse easier to catch.
     *
     * Try: valgrind --leak-check=full ./build/heap
     * then comment out free() and run it again. */
    free(numbers);
    numbers = NULL;

    return 0;
}
