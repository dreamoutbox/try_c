/*
 * Lesson 03: Math and operators
 */
#include <math.h> /* sqrt, pow, floor, ... (linked with -lm) */
#include <stdio.h>

int main(void)
{
    int a = 17;
    int b = 5;

    /* Arithmetic */
    printf("a + b = %d\n", a + b);
    printf("a - b = %d\n", a - b);
    printf("a * b = %d\n", a * b);
    printf("a / b = %d (integer division truncates toward zero)\n", a / b);
    printf("a %% b = %d (remainder; write %%%% to print a percent sign)\n", a % b);

    /* Precedence: * / % bind tighter than + -. Use parentheses for clarity. */
    printf("2 + 3 * 4 = %d, (2 + 3) * 4 = %d\n", 2 + 3 * 4, (2 + 3) * 4);

    /* Compound assignment and increment */
    int n = 10;
    n += 5;  /* n = n + 5 */
    n *= 2;  /* n = n * 2 */
    n++;     /* n = n + 1 */
    printf("n = %d\n", n);

    /* Comparison and logical operators produce 0 (false) or 1 (true) */
    printf("a > b: %d, a == b: %d, a != b: %d\n", a > b, a == b, a != b);
    printf("(a > 10) && (b > 10): %d\n", (a > 10) && (b > 10));
    printf("(a > 10) || (b > 10): %d\n", (a > 10) || (b > 10));
    printf("!(a > 10): %d\n", !(a > 10));

    /* Bitwise operators work on the individual bits of integers */
    unsigned int flags = 0x0F; /* 00001111 */
    printf("flags & 0x3 = %u, flags | 0x30 = %u, flags << 1 = %u\n",
           flags & 0x3, flags | 0x30, flags << 1);

    /* math.h works on doubles */
    printf("sqrt(16) = %.2f\n", sqrt(16.0));
    printf("pow(2, 10) = %.0f\n", pow(2.0, 10.0));
    printf("floor(3.7) = %.0f, ceil(3.2) = %.0f, round(3.5) = %.0f\n",
           floor(3.7), ceil(3.2), round(3.5));
    printf("fabs(-4.5) = %.1f\n", fabs(-4.5));

    /* Floats are approximate: never compare them with == */
    double sum = 0.1 + 0.2;
    printf("0.1 + 0.2 == 0.3 ? %d (sum is %.17f)\n", sum == 0.3, sum);
    printf("close enough? %d\n", fabs(sum - 0.3) < 1e-9);

    return 0;
}
