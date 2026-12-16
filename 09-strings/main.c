/*
 * Lesson 09: Strings
 *
 * C has no string type. A string is a char array ending with '\0'
 * (the "null terminator"). "Hi" occupies 3 bytes: 'H', 'i', '\0'.
 */
#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    char greeting[] = "Hello";
    printf("%s has length %zu but occupies %zu bytes\n", greeting,
           strlen(greeting), sizeof greeting);

    /* Walk a string until the terminator. */
    for (int i = 0; greeting[i] != '\0'; i++) {
        printf("%c-", greeting[i]);
    }
    printf("\n");

    /* A string literal is read-only; use const char * for it. */
    const char *literal = "read only";
    printf("%s\n", literal);

    /* Compare with strcmp (0 means equal). == would compare addresses. */
    printf("strcmp equal: %d\n", strcmp("abc", "abc") == 0);

    /* Copy/concatenate into a buffer. snprintf is the safe general tool:
     * it never writes more than the size you give. */
    char buffer[32];
    snprintf(buffer, sizeof buffer, "%s, %s!", greeting, "World");
    printf("%s\n", buffer);

    strncat(buffer, " :)", sizeof buffer - strlen(buffer) - 1);
    printf("%s\n", buffer);

    /* Modify characters in place */
    for (int i = 0; buffer[i] != '\0'; i++) {
        buffer[i] = (char)toupper((unsigned char)buffer[i]);
    }
    printf("%s\n", buffer);

    /* Search */
    const char *found = strchr(buffer, 'W');
    if (found != NULL) {
        printf("found 'W' at index %ld\n", (long)(found - buffer));
    }

    return 0;
}
