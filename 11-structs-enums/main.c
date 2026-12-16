/*
 * Lesson 11: Structs and enums
 *
 * struct groups related values into one type.
 * enum names a closed set of integer constants.
 */
#include <stdio.h>
#include <string.h>

enum Species { SPECIES_DOG, SPECIES_CAT, SPECIES_BIRD };

struct Pet {
    char name[20];
    int age;
    enum Species species;
};

static const char *species_name(enum Species species)
{
    switch (species) {
    case SPECIES_DOG:
        return "dog";
    case SPECIES_CAT:
        return "cat";
    case SPECIES_BIRD:
        return "bird";
    }
    return "unknown";
}

/* Passing a struct by value copies all of it. Pass a pointer to avoid
 * the copy (and to modify the original). const says "read only". */
static void print_pet(const struct Pet *pet)
{
    /* pet->age is shorthand for (*pet).age */
    printf("%s, a %d year old %s\n", pet->name, pet->age,
           species_name(pet->species));
}

static void birthday(struct Pet *pet)
{
    pet->age++;
}

int main(void)
{
    /* Designated initializers name the fields: clearer than positions. */
    struct Pet rex = {.name = "Rex", .age = 3, .species = SPECIES_DOG};
    print_pet(&rex);
    birthday(&rex);
    print_pet(&rex);

    /* Assigning a struct copies it. Arrays inside are copied too. */
    struct Pet copy = rex;
    strcpy(copy.name, "Rex Jr");
    print_pet(&copy);
    print_pet(&rex);

    /* Array of structs */
    struct Pet shelter[2] = {
        {.name = "Tom", .age = 5, .species = SPECIES_CAT},
        {.name = "Tweety", .age = 1, .species = SPECIES_BIRD},
    };
    for (int i = 0; i < 2; i++) {
        print_pet(&shelter[i]);
    }

    return 0;
}
