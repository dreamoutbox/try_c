/*
 * Lesson 08: Arrays
 *
 * An array is a fixed number of same-typed values stored side by side.
 */
#include <stdio.h>

#define ROWS 2
#define COLS 3

/* Arrays decay to pointers when passed, so the length must be passed
 * separately: sizeof would give the pointer size here, not the array's. */
static int sum(const int values[], int length)
{
    int total = 0;
    for (int i = 0; i < length; i++) {
        total += values[i];
    }
    return total;
}

int main(void)
{
    int numbers[5] = {10, 20, 30, 40, 50};

    /* Indexes start at 0. The last valid index is length - 1. */
    printf("first = %d, last = %d\n", numbers[0], numbers[4]);

    /* Number of elements = total bytes / bytes per element.
     * Only works where the real array is visible (not inside a function
     * that received it as a parameter). */
    int length = (int)(sizeof numbers / sizeof numbers[0]);
    printf("length = %d, sum = %d\n", length, sum(numbers, length));

    numbers[2] = 99;
    for (int i = 0; i < length; i++) {
        printf("numbers[%d] = %d\n", i, numbers[i]);
    }

    /* Out-of-bounds access (numbers[5]) is NOT checked by C. It is
     * undefined behavior: may crash, may silently corrupt data. */

    /* {0} zero-fills the whole array. */
    int zeros[4] = {0};
    printf("zeros[3] = %d\n", zeros[3]);

    /* 2D array: ROWS arrays of COLS ints. */
    int grid[ROWS][COLS] = {{1, 2, 3}, {4, 5, 6}};
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            printf("%d ", grid[r][c]);
        }
        printf("\n");
    }

    return 0;
}
