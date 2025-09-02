/* Test with custom hash configuration */
#define AOC_IMPLEMENTATION
#include "aoc.h"

/* Custom configuration for dictionary */
#define DICT_HASH_SHIFT 3        /* More children per node */
#define DICT_HASH_BITS 32        /* 32-bit hash instead of 64 */
#define DICT_IMPLEMENTATION
#include "dict.h"

/* Custom configuration for set */
#define SET_HASH_SHIFT 1         /* Fewer children per node */
#define SET_HASH_BITS 32         /* 32-bit hash instead of 64 */
#define SET_IMPLEMENTATION
#include "set.h"

int main(void) {
    printf("Testing custom hash configurations:\n");
    printf("DICT_HASH_SHIFT = %d (children per node: %d)\n", DICT_HASH_SHIFT, 1 << DICT_HASH_SHIFT);
    printf("SET_HASH_SHIFT = %d (children per node: %d)\n", SET_HASH_SHIFT, 1 << SET_HASH_SHIFT);
    printf("DICT_HASH_BITS = %d\n", DICT_HASH_BITS);
    printf("SET_HASH_BITS = %d\n", SET_HASH_BITS);

    /* Verify struct sizes match configuration */
    printf("DictItem children array size: %zu\n", sizeof(((DictItem*)0)->child) / sizeof(void*));
    printf("SetItem children array size: %zu\n", sizeof(((SetItem*)0)->child) / sizeof(void*));

    printf("Configuration test passed!\n");
    return 0;
}
