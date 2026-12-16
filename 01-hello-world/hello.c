/*
 * Lesson 01: Hello, World
 *
 * Goal: understand the smallest complete C program.
 */

/* #include copies a header into this file before compiling.
 * stdio.h declares printf, which prints text to the terminal. */
#include <stdio.h>

/* Every C program starts running at main().
 * int       -> main returns a number to the operating system.
 * void      -> main takes no arguments here.
 * Returning 0 means "success"; any other value means "error". */
int main(void)
{
    /* printf prints a string. "\n" is a newline; without it the
     * shell prompt would appear on the same line. */
    printf("Hello, World!\n");

    /* printf can insert values using format specifiers:
     *   %s string, %d integer, %f floating point */
    printf("My name is %s and I am learning C %d.\n", "dreamoutbox", 99);

    return 0;
}
