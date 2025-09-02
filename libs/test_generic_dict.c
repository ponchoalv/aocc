#include "aoc.h"
#include <stddef.h>
#define DICT_GENERIC_IMPLEMENTATION
#include "dict_generic.h"

int main(void) {
    Dict d = dictCreate(DictVec2Ops, DictSizeTOps);

    if (!d) {
        fprintf(stderr, "Failed to create dictionary\n");
        return 1;
    }

    dictSet(d, &(AOC_Vec2){1, 2}, &(size_t){42});
    dictSet(d, &(AOC_Vec2){5, 2}, &(size_t){52});

    size_t *some_point = (size_t *) dictGet(d, &(AOC_Vec2){1, 2});
    if (some_point) {
        printf("Value for (1,2): %zu\n",  *(size_t*)some_point);
    }

    dictDelete(d, &(AOC_Vec2){1, 2});

    size_t *found = (size_t *) dictGet(d, &(AOC_Vec2){1, 2});

    if (found) {
        printf("Value for (1,2) after deletion: %zu\n", *(size_t*)found);
    } else {
        printf("Value for (1,2) after deletion: NULL\n");
    }

    dictSet(d, &(AOC_Vec2){1, 2}, &(size_t){42});

    found = (size_t *) dictGet(d, &(AOC_Vec2){1, 2});

    if (found) {
        printf("Value for (1,2) after deletion: %zu\n", *found);
    } else {
        printf("Value for (1,2) after deletion:sdas NULL\n");
    }

    dictDestroy(d);

    return 0;
}
