#ifndef AOC_DS_H_
#define AOC_DS_H_
#include <assert.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

/* Dynamic Array Implementation took it from https://github.com/tsoding/nob.h */
#ifndef AOC_DA_INIT_CAP
#define AOC_DA_INIT_CAP 256
#endif

#define aoc_da_reserve(da, expected_capacity)                                  \
  do {                                                                         \
    if ((expected_capacity) > (da)->capacity) {                                \
      if ((da)->capacity == 0) {                                               \
        (da)->capacity = AOC_DA_INIT_CAP;                                      \
      }                                                                        \
      while ((expected_capacity) > (da)->capacity) {                           \
        (da)->capacity *= 2;                                                   \
      }                                                                        \
      (da)->items =                                                            \
          realloc((da)->items, (da)->capacity * sizeof(*(da)->items));         \
      assert((da)->items != NULL && "No more ram for you");                    \
    }                                                                          \
  } while (0)

/* Append an item to a dynamic array */
#define aoc_da_append(da, item)                                                \
  do {                                                                         \
    aoc_da_reserve((da), (da)->count + 1);                                     \
    (da)->items[(da)->count++] = (item);                                       \
  } while (0)

#define aoc_da_free(da) free((da).items)

/* Append several items to a dynamic array */
#define aoc_da_append_many(da, new_items, new_items_count)                     \
  do {                                                                         \
    aoc_da_reserve((da), (da)->count + (new_items_count));                     \
    memcpy((da)->items + (da)->count, (new_items),                             \
           (new_items_count) * sizeof(*(da)->items));                          \
    (da)->count += (new_items_count);                                          \
  } while (0)

#define aoc_da_resize(da, new_size)                                            \
  do {                                                                         \
    aoc_da_reserve((da), (new_size));                                          \
    (da)->count = (new_size);                                                  \
  } while (0)

#define aoc_da_last(da) (da)->items[(assert((da)->count > 0), (da)->count - 1)]

#define aoc_da_remove_unordered(da, i)                                         \
  do {                                                                         \
    size_t j = (i);                                                            \
    assert(j < (da)->count);                                                   \
    (da)->items[j] = (da)->items[--(da)->count];                               \
  } while (0)

#define aoc_da_insertn(da, idx, n)                                             \
  do {                                                                         \
    assert((idx) < (da)->count);                                               \
    aoc_da_reserve((da), (da)->count + (n));                                   \
    memmove(&(da)->items[(idx) + (n)], &(da)->items[(idx)],                    \
            sizeof(*(da)->items) * ((da)->count - (idx)));                     \
    (da)->count += (n);                                                        \
  } while (0)

#define aoc_da_insat(da, idx, item)                                            \
  do {                                                                         \
    aoc_da_insertn((da), (idx), 1);                                            \
    (da)->items[(idx)] = (item);                                               \
  } while (0)

#define aoc_da_delat(da, idx, item)                                            \
  do {                                                                         \
    assert((idx) < (da)->count);                                               \
    item = (da)->items[(idx)];                                                 \
    memmove(&(da)->items[(idx)], &((da)->items[(idx) + 1]),                    \
            sizeof((da)->items[(idx)]) * (--(da)->count - (idx)));             \
  } while (0)

#define aoc_da_shift(da, item) aoc_da_delat((da), 0, (item))

/* Foreach over Dynamic Arrays. Example: */
/* ```c */
/* typedef struct { */
/*     int *items; */
/*     size_t count; */
/*     size_t capacity; */
/* } Numbers; */

/* Numbers xs = {0}; */

/* aoc_da_append(&xs, 69); */
/* aoc_da_append(&xs, 420); */
/* aoc_da_append(&xs, 1337); */
#define aoc_da_foreach(i, it, da)                                              \
  for ((i) = 0, (it) = (da)->items[(i)]; (i) < (da)->count;                    \
       (i)++, it = (da)->items[(i)])

#endif /* AOC_DS_H_ */
