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
/* Dynamic arrays */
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
#define arrclear pcr_arrclear
#define arrtoslice pch_slice_make
#define arrtoslicer pch_slice_rest
#define slicetoarr pch_slice_dup
#define sliceforeach pch_slice_foreach
#define arrclone pch_arr_clone

/* Ring Buffer */
#define rinit pch_rinit
#define rempty pch_rempty
#define renq pch_renq
#define rdeq pch_rdeq
#define rhead pch_ring_head
#define rtail pch_ring_tail
#define rlen pch_arr_count
#define rsetcap pch_rsetcap
#define rfull pch_rfull
#define rclear pch_rclear
#endif

/* Dynamic Array Implementation took it from https://github.com/tsoding/nob.h */
#ifndef PCH_INIT_CAP
#define PCH_INIT_CAP 1
#endif

/* Must always be a power of 2, me do &MASK instead of modulo for performance */
#ifndef PCH_RING_INIT_CAP
#define PCH_RING_INIT_CAP 1
#endif

#define PCH_MAX_IDX ((size_t)-1)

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

typedef enum { PCH_TYPE_VECTOR = 0, PCH_TYPE_RING, PCH_TYPE_MAP } pch_ds_type;

typedef struct {
  void *arena;
  size_t count;
  size_t capacity;
  pch_ds_type type;
  /* We use a union here to store extra metadata without an indirection */
  union {
    struct {
      size_t head;
      size_t tail;
    } ring;
    struct {
      size_t entries_offset;
      size_t load_factor;
    } map;
  } meta;
} pch_ds_hdr;

typedef struct {
  void *items;
  size_t count;
} pch_slice;

#define PCH_DS_HDR(ptr) ((pch_ds_hdr *)(ptr) - 1)
#define PCH_DS_TYPE(ptr) ((ptr) ? PCH_DS_HDR(ptr)->type : PCH_TYPE_VECTOR)
#define PCH_DS_META_RING(ptr)                                                  \
  (assert(PCH_DS_TYPE(ptr) == PCH_TYPE_RING), (PCH_DS_HDR(ptr)->meta.ring))
#define PCH_DS_META_MAP(ptr)                                                   \
  (assert(PCH_DS_TYPE(ptr) == PCH_TYPE_MAP), (PCH_DS_HDR(ptr)->meta.map))

#define pch_arr_count(a) ((a) ? PCH_DS_HDR(a)->count : 0)
#define pch_arr_capacity(a) ((a) ? PCH_DS_HDR(a)->capacity : PCH_INIT_CAP)
#define pch_ring_capacity(a) ((a) ? PCH_DS_HDR(a)->capacity : PCH_RING_INIT_CAP)
#define pch_arr_arena(a) ((a) ? PCH_DS_HDR(a)->arena : NULL)

/* end of STB like header stuff */

/* init dynamic array with arena */
#define pch_arrinit(da, arena_ptr)                                             \
  (pch_arrmres((da), (PCH_INIT_CAP), (arena_ptr)))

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
  (assert(PCH_DS_TYPE(da) == PCH_TYPE_VECTOR),                                 \
   (da) = pch_ds_grow((da), sizeof(*(da)), (len), (arena_ptr)))

#define pch_arrsetcap(da, cap)                                                 \
  ((da) = pch_ds_grow((da), sizeof(*(da)), (cap), pch_arr_arena(da)))

#define pch_arrreplace(da, idx, item, old_item)                                \
  (assert((idx) < pch_arr_count(da)), ((old_item) = (da)[(idx)]),              \
   (da)[(idx)] = (item), old_item)

#define pch_arrforeach(idx, it, da)                                            \
  for ((idx) = 0, (it) = *((da) + (idx)); (idx) < pch_arr_count(da);           \
       (idx)++, (it) = *((da) + (idx)))

#define pcr_arrclear(da) (PCH_DS_HDR(da)->count = 0)

#define pch_slice_make(da, start, length)                                      \
  pch_slice_from_array((void *)(da), pch_arr_count(da), sizeof(*(da)),         \
                       (start), (length))

#define pch_slice_rest(da, start)                                              \
  pch_slice_from_array((void *)(da), pch_arr_count(da), sizeof(*(da)),         \
                       (start), PCH_MAX_IDX)

#define pch_slice_dup(slice, da, arena)                                        \
  ((da) = pch_slice_to_arr((slice), (da), sizeof(*(da)), (arena)))

#define pch_slice_foreach(i, val, slice, type)                                 \
  for ((i) = 0;                                                                \
       (i) < (slice).count && ((val) = ((type *)(slice).items)[(i)], 1);       \
       ++(i))

#define pch_arr_clone(from, to, arena)                                         \
  ((to) = pch_da_clone((from), (to), sizeof(*(to)), (arena)))

/* Ring Buffers
  #define rinit pch_rinit
  #define rempty pch_rempty
  #define rfull pch_rfull
  #define renqueue pch_renqueue
  #define rdequeue pch_dequeue

  #define PCH_RING_BUFFER_SIZE 256
  #define PCH_RING_BUFFER_MASK (PCH_RING_BUFFER_SIZE - 1)
*/

#define pch_ring_head(a) ((a) ? PCH_DS_META_RING(a).head : 0)
#define pch_ring_tail(a) ((a) ? PCH_DS_META_RING(a).tail : 0)
#define pch_ring_mask(a) (pch_arr_capacity(a) - 1)

#define pch_rmres(da, len, arena_ptr)                                          \
  (assert((da) ? PCH_DS_TYPE(da) == PCH_TYPE_RING : 1),                        \
   ((da) = pch_ring_grow((da), sizeof(*(da)), (len), (arena_ptr))))

#define pch_rinit(da, arena_ptr)                                               \
  (pch_rmres((da), (PCH_RING_INIT_CAP), (arena_ptr)))

#define pch_rsetcap(da, cap) (pch_rmres((da), (cap), (pch_arr_arena(da))))

#define pch_rempty(da) (pch_arr_count(da) == 0)

#define pch_renq(da, item)                                                     \
  (pch_rmres((da), pch_arr_count(da) + 1, pch_arr_arena(da)),                  \
   (PCH_DS_HDR(da)->count++), ((da)[pch_update_ring_tail(da)] = (item)))

#define pch_rdeq(da)                                                           \
  (assert((!pch_rempty(da))), (PCH_DS_HDR(da)->count--),                       \
   ((da)[(pch_update_ring_head(da))]))

#define pch_rfull(da) (pch_arr_count(da) == pch_arr_capacity(da))

#define pch_rclear(da)                                                         \
  ((PCH_DS_HDR(da)->count = 0), (PCH_DS_HDR(da)->meta.ring.tail = 0),          \
   (PCH_DS_HDR(da)->meta.ring.head = 0))

#endif /* INCLUDE_PCH_DS_H_ */

#ifdef PCH_DS_IMPLEMENTATION

size_t pch_next_pow2(size_t n, size_t init) {
  if (n == 0)
    return init;
  n--;
  n |= n >> 1;
  n |= n >> 2;
  n |= n >> 4;
  n |= n >> 8;
  n |= n >> 16;
  if (sizeof(size_t) > 4)
    n |= n >> 32;
  n++;
  return n;
}

void *pch_ds_grow(void *da, size_t item_size, size_t needed, void *arena_ptr) {
  size_t cap = pch_arr_capacity(da);
  size_t total_size;
  void *h;

  if (needed <= cap && da != NULL)
    return da;

  cap = pch_next_pow2(needed, PCH_INIT_CAP);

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
      hdr->type = PCH_TYPE_VECTOR;
    }

    return (void *)(hdr + 1);
  }
}

void *pch_ring_grow(void *ptr, size_t item_size, size_t needed,
                    void *arena_ptr) {
  pch_ds_hdr *new_hdr;
  void *new_raw;
  void *new_ptr;
  pch_ds_hdr *old_ptr;
  size_t old_cap;
  size_t new_cap;
  size_t count;
  size_t head;
  size_t first_part_count;
  size_t total_bytes;

  count = ptr != NULL ? pch_arr_count(ptr) : 0;
  head = ptr != NULL ? pch_ring_head(ptr) : 0;
  old_cap = ptr != NULL ? pch_ring_capacity(ptr) : 0;
  old_ptr = ptr != NULL ? PCH_DS_HDR(ptr) : NULL;

  if (needed <= old_cap && ptr != NULL)
    return ptr;

  new_cap = old_cap == 0 ? PCH_RING_INIT_CAP : old_cap;

  new_cap = (needed < PCH_RING_INIT_CAP) ? PCH_RING_INIT_CAP : needed;
  new_cap = pch_next_pow2(new_cap, PCH_RING_INIT_CAP);

  total_bytes = sizeof(pch_ds_hdr) + (new_cap * item_size);
  new_raw = PCH_REALLOC(arena_ptr, NULL, total_bytes);
  assert(new_raw != NULL && "No more ram for you");

  new_hdr = (pch_ds_hdr *)new_raw;
  new_hdr->arena = arena_ptr;
  new_hdr->capacity = new_cap;
  new_hdr->count = count;
  new_hdr->type = PCH_TYPE_RING;

  new_ptr = (void *)((char *)new_hdr + sizeof(pch_ds_hdr));

  if (count > 0) {
    first_part_count = old_cap - head;

    if (first_part_count >= count) {
      memcpy(new_ptr, (char *)ptr + (head * item_size), count * item_size);
    } else {
      /* Data is wrapped around the end */
      memcpy(new_ptr, (char *)ptr + (head * item_size),
             first_part_count * item_size);

      /* Copy from physical start of old block to the tail */
      memcpy((char *)new_ptr + (first_part_count * item_size), ptr,
             (count - first_part_count) * item_size);
    }
  }

  new_hdr->meta.ring.head = 0;
  new_hdr->meta.ring.tail = count;

  if (old_ptr)
    PCH_FREE(arena_ptr, old_ptr);

  return new_ptr;
}

size_t pch_update_ring_head(void *ptr) {
  size_t old_head = PCH_DS_HDR(ptr)->meta.ring.head;
  PCH_DS_HDR(ptr)->meta.ring.head =
      ((pch_ring_head(ptr) + 1) & (pch_ring_mask(ptr)));
  return old_head;
}

size_t pch_update_ring_tail(void *ptr) {
  size_t old_tail = pch_ring_tail(ptr);
  PCH_DS_HDR(ptr)->meta.ring.tail = ((old_tail + 1) & pch_ring_mask(ptr));
  return old_tail;
}

pch_slice pch_slice_from_array(void *ptr, size_t total_count, size_t item_size,
                               size_t start, size_t requested_len) {
  pch_slice s;

  if (start >= total_count) {
    s.items = NULL;
    s.count = 0;
    return s;
  }

  if (start + requested_len > total_count || requested_len == PCH_MAX_IDX) {
    s.count = total_count - start;
  } else {
    s.count = requested_len;
  }

  s.items = (void *)((char *)ptr + (start * item_size));

  return s;
}

void *pch_slice_to_arr(pch_slice s, void *new_da, size_t item_size,
                       void *arena) {
  /* Create a new dynamic array with the required capacity */
  new_da = pch_ds_grow(new_da, item_size, s.count, arena);
  memcpy(new_da, s.items, s.count * item_size);
  PCH_DS_HDR(new_da)->count = s.count;
  return new_da;
}

void *pch_da_clone(void *from, void *to, size_t item_size, void *arena) {
  to = pch_ds_grow(to, item_size, pch_arr_count(from), arena);
  memcpy(to, PCH_DS_HDR(from),
         sizeof(pch_ds_hdr) + pch_arr_count(from) * item_size);

  to = (pch_ds_hdr *)to + 1;

  return to;
}

#endif /* PCH_IMPLEMENTATION */
