#ifndef INCLUDE_PCH_DS_H_
#define INCLUDE_PCH_DS_H_
#include <assert.h>
#include <ctype.h>
#include <string.h>

#ifndef PCH_NO_SHORT_NAMES
#define arrmres pch_arrmres
#define arrfree pch_arrfree
#define arrpush pch_arrpush
#define arrpushn pch_arrpushn
#define arrglast pch_arrglast
#define arrdelui pch_arrdelui
#define arrinsn pch_arrinsn
#define arrinsat pch_arrinsat
#define arrdeli pch_arrdeli
#define arrshift pch_arrshift
#define arrforeach pch_arrforeach
#endif

/* Dynamic Array Implementation took it from https://github.com/tsoding/nob.h */
#ifndef PCH_INIT_CAP
#define PCH_INIT_CAP 256
#endif

#ifndef PCH_REALLOC
#include <stdlib.h>
#define PCH_REALLOC(A, P, N) realloc(P, N * sizeof((*P)))
#endif

#endif /* INCLUDE_PCH_DS_H_ */

/*
 * Everything below here is implementation details
 */

#ifdef PCH_DS_IMPLEMENTATION
#define pch_arrmres(da, expected_capacity)                                     \
  do {                                                                         \
    if ((expected_capacity) > (da)->capacity) {                                \
      if ((da)->capacity == 0) {                                               \
        (da)->capacity = PCH_INIT_CAP;                                         \
      }                                                                        \
      while ((expected_capacity) > (da)->capacity) {                           \
        (da)->capacity *= 2;                                                   \
      }                                                                        \
      (da)->items = PCH_REALLOC((da)->arena, (da)->items, (da)->capacity);     \
      assert((da)->items != NULL && "No more ram for you");                    \
    }                                                                          \
  } while (0)

/* Append an item to a dynamic array */
#define pch_arrpush(da, item)                                                  \
  do {                                                                         \
    pch_arrmres((da), (da)->count + 1);                                        \
    (da)->items[(da)->count++] = (item);                                       \
  } while (0)

#define pch_arrfree(da) free((da).items)

/* Append several items to a dynamic array */
#define pch_arrpushn(da, new_items, new_items_count)                           \
  do {                                                                         \
    pch_arrmres((da), (da)->count + (new_items_count));                        \
    memcpy((da)->items + (da)->count, (new_items),                             \
           (new_items_count) * sizeof(*(da)->items));                          \
    (da)->count += (new_items_count);                                          \
  } while (0)

#define pch_arrglast(da) (da)->items[(assert((da)->count > 0), (da)->count - 1)]

#define pch_arrdelui(da, i)                                                    \
  do {                                                                         \
    size_t j = (i);                                                            \
    assert(j < (da)->count);                                                   \
    (da)->items[j] = (da)->items[--(da)->count];                               \
  } while (0)

#define pch_arrinsn(da, idx, n)                                                \
  do {                                                                         \
    assert((idx) < (da)->count);                                               \
    pch_arrmres((da), (da)->count + (n));                                      \
    memmove(&(da)->items[(idx) + (n)], &(da)->items[(idx)],                    \
            sizeof(*(da)->items) * ((da)->count - (idx)));                     \
    (da)->count += (n);                                                        \
  } while (0)

#define pch_arrinsat(da, idx, item)                                            \
  do {                                                                         \
    pch_arrinsn((da), (idx), 1);                                               \
    (da)->items[(idx)] = (item);                                               \
  } while (0)

#define pch_arrdeli(da, idx, item)                                             \
  do {                                                                         \
    assert((idx) < (da)->count);                                               \
    item = (da)->items[(idx)];                                                 \
    memmove(&(da)->items[(idx)], &((da)->items[(idx) + 1]),                    \
            sizeof((da)->items[(idx)]) * (--(da)->count - (idx)));             \
  } while (0)

#define pch_arrshift(da, item) pch_arrdeli((da), 0, (item))

/* Foreach over Dynamic Arrays. Example: */
/* ```c */
/* typedef struct { */
/*     int *items; */
/*     size_t count; */
/*     size_t capacity; */
/* } Numbers; */

/* Numbers xs = {0}; */

/* arrpush(&xs, 69); */
/* arrpush(&xs, 420); */
/* arrpush(&xs, 1337); */
/*
  if want to use a custom arena add it to the struct
  first define PCH_REALLOC:

  for example: (A it will be the arena struct you defined)
  #define PCH_REALLOC(A, P, N) arena_realloc(A, P, N,
  sizeof(*(P)),__alignof__(*(P)))

  and then add a field arena (pointer) in your struct:

   typedef struct {
       void *arena;
       int *items;
       size_t count;
       size_t capacity;
   } Numbers;
*/

#define pch_arrforeach(i, it, da)                                              \
  for ((i) = 0, (it) = (da)->items[(i)]; (i) < (da)->count;                    \
       (i)++, it = (da)->items[(i)])
#endif /* PCH_IMPLEMENTATION */
