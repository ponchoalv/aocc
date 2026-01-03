/* Foreach over Dynamic Arrays. Example: */
/* ```c

#define STB_DS_IMPLEMENTATION
#include "../../../libs/stb_ds.h"

 int  *xs = NULL;
 int val;
 size_t i;
 arrpush(xs, 69);
 arrpush(xs, 420);
 arrpush(xs, 1337);

  if want to use a custom arena add it to the struct
  first define PCH_REALLOC:

  for example: (A it will be the arena struct you defined), let's say you have
arena_realloc

  #define PCH_REALLOC(A, P, N) arena_realloc(A, P, N,
  sizeof(*(P)),__alignof__(*(P)))
  and then:

  arrinit(xs, &arena);
  arrforeach(i, val, xs) {
    printf("the val at index %zu is %d", i, val);
}
*/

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
#define arrlast pch_arrlast
#define arrpop pch_arrpop
#define arrdelui pch_arrdelui
#define arrinsn pch_arrinsn
#define arrinsat pch_arrinsat
#define arrdeli pch_arrdeli
#define arrshift pch_arrshift
#define arrforeach pch_arrforeach
#define arrlen pch_arr_count
#define arrinit pch_arrinit
#endif

/* Dynamic Array Implementation took it from https://github.com/tsoding/nob.h */
#ifndef PCH_INIT_CAP
#define PCH_INIT_CAP 256
#endif

#ifndef PCH_REALLOC
#include <stdlib.h>
#define PCH_REALLOC(A, P, N) realloc(P, N)
#endif

/* STB like header stuff */

typedef struct {
  void *arena;
  size_t count;
  size_t capacity;
} pch_ds_hdr;

#define PCH_DS_HDR(ptr) ((pch_ds_hdr *)(ptr) - 1)
#define pch_arr_count(a) ((a) ? PCH_DS_HDR(a)->count : 0)
#define pch_arr_capacity(a) ((a) ? PCH_DS_HDR(a)->capacity : 0)
#define pch_arr_arena(a) ((a) ? PCH_DS_HDR(a)->arena : NULL)

/* end of STB like header stuff */

/* init dynamic array with arena */

#define pch_arrinit(a, arena_ptr)                                              \
  do {                                                                         \
    pch_arrmres(a, PCH_INIT_CAP);                                              \
    PCH_DS_HDR(a)->arena = (arena_ptr);                                        \
  } while (0)

/* Append an item to a dynamic array */
#define pch_arrpush(da, item)                                                  \
  do {                                                                         \
    pch_arrmres((da), pch_arr_count(da) + 1);                                  \
    (da)[PCH_DS_HDR(da)->count++] = (item);                                    \
  } while (0)

#define pch_arrfree(da)                                                        \
  ((void)((da) ? free(PCH_DS_HDR(da)) : (void)0), (da) = NULL)

/* Append several items to a dynamic array */
#define pch_arrpushn(da, new_items, new_items_count)                           \
  do {                                                                         \
    pch_arrmres((da), pch_arr_count(da) + (new_items_count));                  \
    memcpy((da) + pch_arr_count(da), (new_items),                              \
           (new_items_count) * sizeof(*(da)));                                 \
    PCH_DS_HDR(da)->count += (new_items_count);                                \
  } while (0)

#define pch_arrlast(da)                                                        \
  (da)[(assert(pch_arr_count(da) > 0), pch_arr_count(da) - 1)]

#define pch_arrpop(da)                                                         \
  (da)[(assert(pch_arr_count(da) > 0), --PCH_DS_HDR(da)->count)]

#define pch_arrdelui(da, i)                                                    \
  do {                                                                         \
    size_t j = (i);                                                            \
    assert(j < pch_arr_count(da));                                             \
    (da)[j] = (da)[--PCH_DS_HDR(da)->count];                                   \
  } while (0)

#define pch_arrinsn(da, idx, n)                                                \
  do {                                                                         \
    assert((idx) < pch_arr_count(da));                                         \
    pch_arrmres((da), pch_arr_count(da) + (n));                                \
    memmove(&(da)[(idx) + (n)], &(da)[(idx)],                                  \
            sizeof(*(da)) * (pch_arr_count(da) - (idx)));                      \
    PCH_DS_HDR(da)->count += (n);                                              \
  } while (0)

#define pch_arrinsat(da, idx, item)                                            \
  do {                                                                         \
    pch_arrinsn((da), (idx), 1);                                               \
    (da)[(idx)] = (item);                                                      \
  } while (0)

#define pch_arrdeli(da, idx, item)                                             \
  do {                                                                         \
    assert((idx) < pch_arr_count(da));                                         \
    item = (da)[(idx)];                                                        \
    memmove(&(da)[(idx)], &((da)[(idx) + 1]),                                  \
            sizeof((da)[(idx)]) * (--PCH_DS_HDR(da)->count - (idx)));          \
  } while (0)

#define pch_arrshift(da, item) pch_arrdeli((da), 0, (item))

#define pch_arrmres(a, n) ((a) = pch_ds_grow((a), sizeof(*(a)), (n)))

#define pch_arrforeach(i, it, da)                                              \
  for ((i) = 0, (it) = *((da) + (i)); (i) < pch_arr_count(da);                 \
       (i)++, (it) = *((da) + (i)))

#endif /* INCLUDE_PCH_DS_H_ */

#ifdef PCH_DS_IMPLEMENTATION
void *pch_ds_grow(void *da, size_t item_size, size_t needed) {
  size_t cap = pch_arr_capacity(da);
  size_t total_size;
  void *h;

  if (needed <= cap)
    return da;

  /* Calculate new capacity */
  cap = cap == 0 ? PCH_INIT_CAP : cap;
  while (cap < needed)
    cap *= 2;

  /* Calculate total size: Header + Data */
  total_size = sizeof(pch_ds_hdr) + (cap * item_size);

  h = PCH_REALLOC(pch_arr_arena(da), da ? PCH_DS_HDR(da) : NULL, total_size);
  assert(h != NULL && "No more ram for you");
  h = (char *)h + sizeof(pch_ds_hdr);

  if (!da) {
    PCH_DS_HDR(h)->count = 0;
    PCH_DS_HDR(h)->arena = NULL; /* Default to heap if not initialized */
  }

  PCH_DS_HDR(h)->capacity = cap;

  /* I move it +1 because the 0 is the header metadata
   * we cast it to void * so the user do get warnings when trying to use it
   */
  return h;
}

#endif /* PCH_IMPLEMENTATION */
