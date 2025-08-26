#define AOC_IMPLEMENTATION
#include "src/aoc.h"
#include <stdio.h>

int main() {
    Arena arena = arena_create(1 << 20);  /* 1MB arena */
    
    /* Test the aoc_split_values function */
    const char *test_string = "apple banana cherry date elderberry";
    long count;
    char **values = aoc_split_values(&arena, test_string, &count);
    
    printf("Original string: '%s'\n", test_string);
    printf("Split into %ld values:\n", count);
    
    for (long i = 0; i < count; i++) {
        printf("  %ld: '%s'\n", i, values[i]);
    }
    
    /* Test with extra spaces */
    const char *test_string2 = "  one   two    three  ";
    char **values2 = aoc_split_values(&arena, test_string2, &count);
    
    printf("\nOriginal string: '%s'\n", test_string2);
    printf("Split into %ld values:\n", count);
    
    for (long i = 0; i < count; i++) {
        printf("  %ld: '%s'\n", i, values2[i]);
    }
    
    arena_destroy(&arena);
    return 0;
}
