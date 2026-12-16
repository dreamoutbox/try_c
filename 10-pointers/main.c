/*
 * Lesson 10: Pointers
 *
 * A pointer is a variable that stores a memory address.
 */
#include <stdio.h>

static void swap(int *left, int *right)
{
    int saved = *left;
    *left = *right;
    *right = saved;
}

int main(void)
{
    int value = 42;

    /* &value = "address of value". int * = "pointer to int". */
    int *pointer = &value;

    printf("value = %d\n", value);
    printf("address of value = %p\n", (void *)&value);
    printf("pointer holds    = %p\n", (void *)pointer);

    /* *pointer = "the thing it points to" (dereference). */
    printf("*pointer = %d\n", *pointer);
    *pointer = 100;
    printf("value after *pointer = 100: %d\n", value);

    /* A pointer that points to nothing should be NULL. Dereferencing
     * NULL crashes, so check before use. */
    int *nothing = NULL;
    if (nothing == NULL) {
        printf("nothing is NULL, so we do not dereference it\n");
    }

    /* Swap through pointers */
    int a = 1;
    int b = 2;
    swap(&a, &b);
    printf("after swap: a=%d b=%d\n", a, b);

    /* Arrays and pointers: pointer arithmetic moves by whole elements.
     * array[i] is the same as *(array + i). */
    int numbers[3] = {10, 20, 30};
    int *walker = numbers;
    for (int i = 0; i < 3; i++) {
        printf("*(walker + %d) = %d\n", i, *(walker + i));
    }

    return 0;
}
