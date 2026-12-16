/*
 * Lesson 06: Loops
 */
#include <stdio.h>

int main(void)
{
    /* for: use when you know the number of iterations.
     * Parts: init; condition; step */
    printf("for: ");
    for (int i = 1; i <= 5; i++) {
        printf("%d ", i);
    }
    printf("\n");

    /* while: checks the condition BEFORE each pass. */
    int n = 1;
    printf("while (powers of 2 below 100): ");
    while (n < 100) {
        printf("%d ", n);
        n *= 2;
    }
    printf("\n");

    /* do-while: body runs at least once, condition checked AFTER. */
    int tries = 0;
    do {
        tries++;
    } while (tries < 3);
    printf("do-while ran %d times\n", tries);

    /* break leaves the loop; continue skips to the next iteration. */
    printf("odd numbers until 9: ");
    for (int i = 1; i < 100; i++) {
        if (i % 2 == 0) {
            continue;
        }
        if (i > 9) {
            break;
        }
        printf("%d ", i);
    }
    printf("\n");

    /* Nested loops: multiplication table */
    printf("\nMultiplication table:\n");
    for (int row = 1; row <= 4; row++) {
        for (int col = 1; col <= 4; col++) {
            printf("%4d", row * col);
        }
        printf("\n");
    }

    /* Sum 1..100 */
    int sum = 0;
    for (int i = 1; i <= 100; i++) {
        sum += i;
    }
    printf("\nsum 1..100 = %d\n", sum);

    return 0;
}
