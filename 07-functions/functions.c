/*
 * Lesson 07: Functions
 *
 * Functions split a program into named, reusable pieces.
 */
#include <stdio.h>

/* Prototype (declaration): tells the compiler a function exists before
 * its definition, so main() can call it even though it is defined below. */
static int factorial(int n);

/* Parameters: (a, b). Return type: int. */
static int add(int a, int b)
{
    return a + b;
}

/* void: returns nothing. */
static void greet(const char *name)
{
    printf("Hello, %s!\n", name);
}

/* C passes arguments BY VALUE: the function gets copies, so changing
 * them does not affect the caller. */
static void try_to_change(int value)
{
    value = 999;
    printf("inside try_to_change: %d\n", value);
}

/* To modify the caller's variable, pass its address (a pointer). */
static void really_change(int *value)
{
    *value = 999;
}

/* Recursion: a function calling itself, needs a base case. */
static int factorial(int n)
{
    if (n <= 1) {
        return 1;
    }
    return n * factorial(n - 1);
}

int main(void)
{
    greet("C learner");
    printf("add(2, 3) = %d\n", add(2, 3));
    printf("factorial(5) = %d\n", factorial(5));

    int x = 1;
    try_to_change(x);
    printf("after try_to_change: %d\n", x);
    really_change(&x);
    printf("after really_change: %d\n", x);

    return 0;
}
