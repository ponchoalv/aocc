#define AOC_IMPLEMENTATION
#include "aoc.h"

typedef struct {
    int *items;
    size_t count;
    size_t capacity;
} IntArray;

int main() {
    Arena arena = arena_create(1000 * mega_byte);
    IntArray arr = {0};

    size_t i;
    int it;
    for (i = 0; i < 10; i++) {
        aoc_da_append(&arr, i*i, &arena);
    }

    aoc_da_foreach(i, it, &arr) {
        printf("i: %zu, value: %d\n", i, it);
    }

    arena_destroy(&arena);
    return 0;
}