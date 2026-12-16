/*
 * Lesson 04: Reading input
 *
 * scanf is easy but fragile. fgets + parsing is the safer habit:
 * fgets never writes past the buffer size you give it.
 */
#include <stdio.h>
#include <stdlib.h> /* strtol */

#define LINE_SIZE 64

int main(void)
{
    char line[LINE_SIZE];

    printf("What is your name? ");
    /* fgets returns NULL on end-of-input (Ctrl+D or empty pipe). */
    if (fgets(line, sizeof line, stdin) == NULL) {
        printf("\nNo input given.\n");
        return 1;
    }
    /* fgets keeps the trailing newline; strip it by finding it. */
    for (int i = 0; line[i] != '\0'; i++) {
        if (line[i] == '\n') {
            line[i] = '\0';
            break;
        }
    }
    printf("Hello, %s!\n", line);

    printf("Enter a whole number: ");
    if (fgets(line, sizeof line, stdin) == NULL) {
        printf("\nNo input given.\n");
        return 1;
    }

    /* strtol converts text to a number and tells us where it stopped,
     * so we can detect input like "abc". */
    char *end = NULL;
    long number = strtol(line, &end, 10);
    if (end == line) {
        printf("That was not a number.\n");
        return 1;
    }
    printf("%ld doubled is %ld\n", number, number * 2);

    return 0;
}
