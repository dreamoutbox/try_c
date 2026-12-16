/*
 * Lesson 02: Variables and types
 *
 * C is statically typed: every variable has a type fixed at compile time.
 * The type decides how many bytes it uses and how those bytes are read.
 */
#include <stdbool.h> /* bool, true, false (C17 has no built-in bool) */
#include <stdint.h>  /* fixed-size integers like int32_t */
#include <stdio.h>

int main(void)
{
    /* Integers */
    int age = 30;
    long big = 3000000000L;      /* 'int' is often 32 bits; use long for larger */
    unsigned int count = 42u;    /* unsigned: never negative, bigger positive range */
    int32_t exact = -7;          /* exactly 32 bits on every platform */

    /* Floating point: numbers with fractions. They are approximate! */
    float small_pi = 3.14159f;   /* ~7 digits of precision */
    double pi = 3.14159265358979; /* ~15 digits; the default choice */

    /* Single character: really a small integer holding a character code */
    char letter = 'A';

    /* Boolean */
    bool is_learning = true;

    /* Always initialize variables. An uninitialized local holds garbage. */

    printf("int: %d\n", age);
    printf("long: %ld\n", big);
    printf("unsigned: %u\n", count);
    printf("int32_t: %d\n", exact);
    printf("float: %f\n", small_pi);
    printf("double: %.10f\n", pi);
    printf("char as character: %c, as number: %d\n", letter, letter);
    printf("bool: %d\n", is_learning); /* prints 1 for true */

    /* sizeof tells you how many bytes a type uses. Its result type is
     * size_t, printed with %zu. */
    printf("\nSizes in bytes:\n");
    printf("char=%zu int=%zu long=%zu float=%zu double=%zu\n",
           sizeof(char), sizeof(int), sizeof(long), sizeof(float), sizeof(double));

    /* const: the compiler refuses any later change. Prefer it by default. */
    const int days_in_week = 7;
    printf("days in week: %d\n", days_in_week);

    /* Type conversion: int / int drops the fraction. */
    int a = 7;
    int b = 2;
    printf("\n7 / 2 = %d (integer division)\n", a / b);
    printf("7 / 2.0 = %f (one side is double)\n", a / 2.0);
    printf("(double)7 / 2 = %f (explicit cast)\n", (double)a / b);

    return 0;
}
