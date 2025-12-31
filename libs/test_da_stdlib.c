#include <stdio.h>
#include "aoc_ds.h"


typedef struct {
    int *items;
    size_t count;
    size_t capacity;
} IntArray;

int main() {
    IntArray arr = {0};

    size_t i;
    int it;
    for (i = 0; i < 10; i++) {
        do {
            do {
                if (((&arr)->count + 1) > ((&arr))->capacity) {
                    if (((&arr))->capacity == 0) {
                        ((&arr))->capacity = 256;
                    }
                    while (((&arr)->count + 1) > ((&arr))->capacity) {
                        ((&arr))->capacity *= 2;
                    }
                    ((&arr))->items = realloc(
                        ((&arr))->items, ((&arr))->capacity * sizeof(*((&arr))->items));
                    (__builtin_expect(
                         !(((&arr))->items != __null && "No more ram for you"), 0)
                         ? __assert_rtn(
                             __func__, "test_da_stdlib.c", 17,
                             "((&arr))->items != NULL && \"No more ram for you\"")
                         : (void)0);
                }
            } while (0);
            (&arr)->items[(&arr)->count++] = (i * i);
        } while (0);
    }
    // aoc_da_remove_unordered(&arr, 0);
    // int items[10];

    aoc_da_foreach(i, it, &arr) {
        printf("i: %zu, value: %d\n", i, it);
    }
    
    int item;
    do {
        (__builtin_expect(!((0) < ((&arr))->count), 0)
             ? __assert_rtn(__func__, "test_da_stdlib.c", 47,
                            "(0) < ((&arr))->count")
             : (void)0);
        (item) = ((&arr))->items[(0)];
        memmove(&((&arr))->items[(0)], &(((&arr))->items[(0) + 1]),
                sizeof(((&arr))->items[(0)]) * (--((&arr))->count - (0)));
    } while (0);
    // aoc_da_shift(&arr, item);
    
    printf("item shifted %d\n", item);

    do {
        (__builtin_expect(!((2) < (&arr)->count), 0)
             ? __assert_rtn(__func__, "test_da_stdlib.c", 60,
                            "(2) < (&arr)->count")
             : (void)0);
        item = (&arr)->items[(2)];
        memmove(&(&arr)->items[(2)], &((&arr)->items[(2) + 1]),
                sizeof((&arr)->items[(2)]) * (--(&arr)->count - (2)));
    } while (0);

    printf("item removed at 2 %d\n", item);

      aoc_da_foreach(i, it, &arr) {
        printf("i: %zu, value: %d\n", i, it);
    }

    // aoc_da_insertn(&arr, 2, 5, &arena);
    do {
        do {
            (__builtin_expect(!(((2)) < ((&arr))->count), 0)
                 ? __assert_rtn(__func__, "test_da_stdlib.c", 77,
                                "((2)) < ((&arr))->count")
                 : (void)0);
            do {
                if ((((&arr))->count + (1)) > (((&arr)))->capacity) {
                    if ((((&arr)))->capacity == 0) {
                        (((&arr)))->capacity = 256;
                    }
                    while ((((&arr))->count + (1)) > (((&arr)))->capacity) {
                        (((&arr)))->capacity *= 2;
                    }
                    (((&arr)))->items =
                        realloc((((&arr)))->items,
                                (((&arr)))->capacity * sizeof(*(((&arr)))->items));
                    (__builtin_expect(
                         !((((&arr)))->items != __null && "No more ram for you"), 0)
                         ? __assert_rtn(
                             __func__, "test_da_stdlib.c", 77,
                             "(((&arr)))->items != NULL && \"No more ram for you\"")
                         : (void)0);
                }
            } while (0);
            memmove(&((&arr))->items[((2)) + (1)], &((&arr))->items[((2))],
                    sizeof(*((&arr))->items) * (((&arr))->count - ((2))));
            ((&arr))->count += (1);
        } while (0);
        (&arr)->items[(2)] = (99);
    } while (0);
    aoc_da_foreach(i, it, &arr) {
        printf("i: %zu, value: %d\n", i, it);
    }

    return 0;
}
