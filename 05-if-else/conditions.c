/*
 * Lesson 05: if / else and switch
 */
#include <stdio.h>

/* enum gives names to a closed set of values instead of magic numbers. */
enum Color { COLOR_RED, COLOR_GREEN, COLOR_BLUE };

/* Return a letter grade for a score. Guard clauses keep nesting flat. */
static char grade_for(int score)
{
    if (score >= 90) return 'A';
    if (score >= 80) return 'B';
    if (score >= 70) return 'C';
    return 'F';
}

static const char *color_name(enum Color color)
{
    /* switch compares one integer/enum against constant cases. */
    switch (color) {
    case COLOR_RED:
        return "red";
    case COLOR_GREEN:
        return "green";
    case COLOR_BLUE:
        return "blue";
    }
    /* Reached only for invalid values. */
    return "unknown";
}

int main(void)
{
    int temperature = 24;

    /* Any non-zero value is true; zero is false. */
    if (temperature > 30) {
        printf("Hot\n");
    } else if (temperature > 20) {
        printf("Warm\n");
    } else {
        printf("Cold\n");
    }

    /* Ternary operator: fine for one simple choice. */
    printf("%s\n", temperature % 2 == 0 ? "even" : "odd");

    int scores[] = {95, 83, 71, 40};
    for (int i = 0; i < 4; i++) {
        printf("score %d -> grade %c\n", scores[i], grade_for(scores[i]));
    }

    printf("color: %s\n", color_name(COLOR_GREEN));

    /* switch cases "fall through" without break: a common source of bugs,
     * but handy for grouping cases. */
    int day = 6;
    switch (day) {
    case 6:
    case 7:
        printf("weekend\n");
        break;
    default:
        printf("weekday\n");
        break;
    }

    /* Classic pitfall: = assigns, == compares. -Wall warns about
     * `if (x = 5)`. */
    return 0;
}
