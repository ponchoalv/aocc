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
  you need to define PCH_REALLOC and PCH_FREE (even though you don't want to
free within the arena):

  for example: (A it will be the arena struct you defined), let's say you have

arena_realloc
and a free (if you don't care about freeing within the arena you could pass
((void)0), but should be defined)

  #define ARENA_IMPLEMENTATION
  #include "arena.h"

  #define PCH_REALLOC(A, P, N) arena_realloc(A, P, N, sizeof(void *))
  #define PCH_FREE(A, P) ((void)0)

  #define PCH_DS_IMPLEMENTATION
  #include "pch_ds.h"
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
#define arrinit pch_arrinit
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
#define arrreplace pch_arrreplace
#define arrforeach pch_arrforeach
#define arrcap pch_arr_capacity
#define arrsetcap pch_arrsetcap
#define arrlen pch_arr_count
#endif

/* Dynamic Array Implementation took it from https://github.com/tsoding/nob.h */
#ifndef PCH_INIT_CAP
#define PCH_INIT_CAP 1
#endif

#if defined(PCH_REALLOC) && !defined(PCH_FREE) ||                              \
    !defined(PCH_REALLOC) && defined(PCH_FREE)
#error "You must define both PCH_REALLOC and PCH_FREE, or neither."
#endif
#if !defined(PCH_REALLOC) && !defined(PCH_FREE)
#include <stdlib.h>
#define PCH_REALLOC(A, P, N) realloc(P, N)
#define PCH_FREE(A, P) free(P)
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

#define pch_arrinit(da, arena_ptr) (pch_arrmres(da, PCH_INIT_CAP, (arena_ptr)))

/* Append an item to a dynamic array */
#define pch_arrpush(da, item)                                                  \
  do {                                                                         \
    pch_arrmres((da), pch_arr_count(da) + 1, pch_arr_arena(da));               \
    (da)[PCH_DS_HDR(da)->count++] = (item);                                    \
  } while (0)

#define pch_arrfree(da)                                                        \
  ((void)((da) ? PCH_FREE(pch_arr_arena(da), PCH_DS_HDR(da)) : (void)0),       \
   (da) = NULL)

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

#define pch_arrdelui(da, idx)                                                  \
  do {                                                                         \
    size_t j = (idx);                                                          \
    assert(j < pch_arr_count(da));                                             \
    (da)[j] = (da)[--PCH_DS_HDR(da)->count];                                   \
  } while (0)

#define pch_arrinsn(da, idx, len)                                              \
  (assert((idx) < pch_arr_count(da)),                                          \
   pch_arrmres((da), pch_arr_count(da) + (len), pch_arr_arena(da)),            \
   memmove(&(da)[(idx) + (len)], &(da)[(idx)],                                 \
           sizeof(*(da)) * (pch_arr_count(da) - (idx))),                       \
   PCH_DS_HDR(da)->count += (len))

#define pch_arrinsat(da, idx, item)                                            \
  (pch_arrinsn((da), (idx), 1), (da)[(idx)] = (item),                          \
   ((idx) + 1 == pch_arr_count(da) ? (da)[(idx)] : (da)[(idx + 1)]))

#define pch_arrdeli(da, idx, item)                                             \
  do {                                                                         \
    assert((idx) < pch_arr_count(da));                                         \
    item = (da)[(idx)];                                                        \
    memmove(&(da)[(idx)], &((da)[(idx) + 1]),                                  \
            sizeof((da)[(idx)]) * (--PCH_DS_HDR(da)->count - (idx)));          \
  } while (0)

#define pch_arrshift(da, item) pch_arrdeli((da), 0, (item))

#define pch_arrmres(da, len, arena_ptr)                                        \
  ((da) = pch_ds_grow((da), sizeof(*(da)), (len), (arena_ptr)))

#define pch_arrsetcap(da, cap)                                                 \
  ((da) = pch_ds_grow((da), sizeof(*(da)), (cap), pch_arr_arena(da)))

#define pch_arrreplace(da, idx, item, old_item)                                \
  (assert((idx) < pch_arr_count(da)), ((old_item) = (da)[(idx)]),              \
   (da)[(idx)] = (item), old_item)

#define pch_arrforeach(idx, it, da)                                            \
  for ((idx) = 0, (it) = *((da) + (idx)); (idx) < pch_arr_count(da);           \
       (idx)++, (it) = *((da) + (idx)))

#endif /* INCLUDE_PCH_DS_H_ */

#ifdef PCH_DS_IMPLEMENTATION

void *pch_ds_grow(void *da, size_t item_size, size_t needed, void *arena_ptr) {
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

  h = PCH_REALLOC(arena_ptr, da ? PCH_DS_HDR(da) : NULL, total_size);
  assert(h != NULL && "No more ram for you");

  {
    pch_ds_hdr *hdr = (pch_ds_hdr *)h;
    hdr->capacity = cap;
    if (!da) {
      hdr->count = 0;
      hdr->arena = arena_ptr;
    }

    /* 6. Return the pointer to the DATA (skipping the header metadata) */
    return (void *)(hdr + 1);
  }
}

#endif /* PCH_IMPLEMENTATION */
