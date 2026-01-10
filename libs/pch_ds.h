/* Foreach over Dynamic Arrays. Example: */
/* ```c

#define STB_DS_IMPLEMENTATION
#include "stb_ds.h"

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
#define arrempty pch_arrempty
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

/* Map */
#define bhinit pch_bhinit
#define shinit pch_shinit
#define mempty pch_mempty
#define shfree pch_shfree
#define bhfree pch_bhfree
#define bhput pch_bhput
#define shput pch_shput
#define bhget pch_bhget
#define shget pch_shget
#define bhgetp pch_bhgetp
#define shgetp pch_shgetp
#define bhgetvp pch_bhgetvp
#define shgetvp pch_shgetvp
#define shgeti pch_bhgeti
#define bhgeti pch_shgeti
#define bhdel pch_bhdel
#define shdel pch_shdel
#define mlen pch_mlen
#define bhsetcap pch_bhsetcap
#define shsetcap pch_shsetcap
#define mclear pch_mclear
#define mfok pch_ok

#endif /* PCH_NO_SHORT_NAMES */

/* Dynamic Array Implementation took it from https://github.com/tsoding/nob.h */
#ifndef PCH_INIT_CAP
#define PCH_INIT_CAP 1
#endif

/* Must always be a power of 2, me do &MASK instead of modulo for performance */
#ifndef PCH_RING_INIT_CAP
#define PCH_RING_INIT_CAP 1
#endif

/* Must always be a power of 2, me do &MASK instead of modulo for performance */
#ifndef PCH_MAP_INIT_CAP
#define PCH_MAP_INIT_CAP 4
#endif

#ifndef PCH_MAP_INITIAL_FACTOR
#define PCH_MAP_INITIAL_FACTOR 75
#endif

#define PCH_MAX_IDX ((size_t)-1)

#define PCH_MAP_BINARY_MODE 0
#define PCH_MAP_STRING_MODE 1

#if defined(PCH_REALLOC) && !defined(PCH_FREE) || !defined(PCH_REALLOC) && defined(PCH_FREE)
#error "You must define both PCH_REALLOC and PCH_FREE, or neither."
#endif
#if !defined(PCH_REALLOC) && !defined(PCH_FREE)
#include <stdlib.h>
#define PCH_REALLOC(A, P, N) realloc(P, N)
#define PCH_FREE(A, P) free(P)
#endif

/* STB like header stuff */
typedef enum
{
    PCH_TYPE_VECTOR = 0,
    PCH_TYPE_RING,
    PCH_TYPE_MAP
} pch_ds_type;

typedef struct
{
    void *arena;
    size_t count;
    size_t capacity;
    pch_ds_type type;
    /* We use a union here to store extra metadata without an indirection */
    union {
        struct
        {
            size_t head;
            size_t tail;
        } ring;
        struct
        {
            size_t buckets_offset;
            int factor;
            int current;
        } map;
    } meta;
} pch_ds_hdr;

typedef struct
{
    void *items;
    size_t count;
} pch_slice;

typedef struct
{
    size_t hash;
    int index;
} pch_map_slot;

#define PCH_MAP_SLOTS(da) ((pch_map_slot *)((char *)(da) + PCH_DS_HDR(da)->meta.map.buckets_offset))

#define PCH_MAP_GROW_CHECK(da) (PCH_DS_HDR(da)->count >= ((PCH_DS_HDR(da)->capacity) * (pch_map_factor(da)) / (100)))

#define PCH_DS_HDR(ptr) ((pch_ds_hdr *)(ptr) - 1)
#define PCH_DS_TYPE(ptr) ((ptr) ? PCH_DS_HDR(ptr)->type : PCH_TYPE_VECTOR)
#define PCH_DS_META_RING(ptr) (assert(PCH_DS_TYPE(ptr) == PCH_TYPE_RING), (PCH_DS_HDR(ptr)->meta.ring))
#define PCH_DS_META_MAP(ptr) (assert(PCH_DS_TYPE(ptr) == PCH_TYPE_MAP), (PCH_DS_HDR(ptr)->meta.map))

#define pch_arr_count(a) ((a) ? PCH_DS_HDR(a)->count : (0))
#define pch_arrempty(a) (pch_arr_count(a) == 0)
#define pch_arr_capacity(a) ((a) ? PCH_DS_HDR(a)->capacity : PCH_INIT_CAP)
#define pch_ring_capacity(a) ((a) ? PCH_DS_HDR(a)->capacity : PCH_RING_INIT_CAP)
#define pch_arr_arena(a) ((a) ? PCH_DS_HDR(a)->arena : NULL)

#define pch_map_current(a) (PCH_DS_HDR(a)->meta.map.current)
#define pch_map_factor(a) (PCH_DS_HDR(a)->meta.map.factor)

/* end of STB like header stuff */

/* init dynamic array with arena */
#define pch_arrinit(da, arena_ptr) (pch_arrmres((da), (PCH_INIT_CAP), (arena_ptr)))

/* Append an item to a dynamic array */
#define pch_arrpush(da, item)                                                                                          \
    do                                                                                                                 \
    {                                                                                                                  \
        pch_arrmres((da), pch_arr_count(da) + 1, pch_arr_arena(da));                                                   \
        (da)[PCH_DS_HDR(da)->count++] = (item);                                                                        \
    } while (0)

#define pch_arrfree(da) ((void)((da) ? PCH_FREE(pch_arr_arena(da), PCH_DS_HDR(da)) : (void)0), (da) = NULL)

/* Append several items to a dynamic array */
#define pch_arrpushn(da, new_items, new_items_count)                                                                   \
    do                                                                                                                 \
    {                                                                                                                  \
        pch_arrmres((da), pch_arr_count(da) + (new_items_count));                                                      \
        memcpy((da) + pch_arr_count(da), (new_items), (new_items_count) * sizeof(*(da)));                              \
        PCH_DS_HDR(da)->count += (new_items_count);                                                                    \
    } while (0)

#define pch_arrlast(da) (da)[(assert(pch_arr_count(da) > 0), pch_arr_count(da) - 1)]

#define pch_arrpop(da) (da)[(assert(pch_arr_count(da) > 0), --PCH_DS_HDR(da)->count)]

#define pch_arrdelui(da, idx) (assert((idx) < pch_arr_count(da)), (da)[(idx)] = (da)[--PCH_DS_HDR(da)->count])

#define pch_arrinsn(da, idx, len)                                                                                      \
    (assert((idx) < pch_arr_count(da)), pch_arrmres((da), pch_arr_count(da) + (len), pch_arr_arena(da)),               \
     memmove(&(da)[(idx) + (len)], &(da)[(idx)], sizeof(*(da)) * (pch_arr_count(da) - (idx))),                         \
     PCH_DS_HDR(da)->count += (len))

#define pch_arrinsat(da, idx, item)                                                                                    \
    (pch_arrinsn((da), (idx), 1), (da)[(idx)] = (item),                                                                \
     ((idx) + 1 == pch_arr_count(da) ? (da)[(idx)] : (da)[(idx + 1)]))

#define pch_arrdeli(da, idx, item)                                                                                     \
    do                                                                                                                 \
    {                                                                                                                  \
        assert((idx) < pch_arr_count(da));                                                                             \
        item = (da)[(idx)];                                                                                            \
        memmove(&(da)[(idx)], &((da)[(idx) + 1]), sizeof((da)[(idx)]) * (--PCH_DS_HDR(da)->count - (idx)));            \
    } while (0)

#define pch_arrshift(da, item) pch_arrdeli((da), 0, (item))

#define pch_arrmres(da, len, arena_ptr)                                                                                \
    (assert(PCH_DS_TYPE(da) == PCH_TYPE_VECTOR), (da) = pch_ds_grow((da), sizeof(*(da)), (len), (arena_ptr)))

#define pch_arrsetcap(da, cap) ((da) = pch_ds_grow((da), sizeof(*(da)), (cap), pch_arr_arena(da)))

#define pch_arrreplace(da, idx, item, old_item)                                                                        \
    (assert((idx) < pch_arr_count(da)), ((old_item) = (da)[(idx)]), (da)[(idx)] = (item), old_item)

#define pch_arrforeach(idx, it, da)                                                                                    \
    for ((idx) = 0, (it) = *((da) + (idx)); (idx) < pch_arr_count(da); (idx)++, (it) = *((da) + (idx)))

#define pcr_arrclear(da) (PCH_DS_HDR(da)->count = 0)

#define pch_slice_make(da, start, length)                                                                              \
    pch_slice_from_array((void *)(da), pch_arr_count(da), sizeof(*(da)), (start), (length))

#define pch_slice_rest(da, start)                                                                                      \
    pch_slice_from_array((void *)(da), pch_arr_count(da), sizeof(*(da)), (start), PCH_MAX_IDX)

#define pch_slice_dup(slice, da, arena) ((da) = pch_slice_to_arr((slice), (da), sizeof(*(da)), (arena)))

#define pch_slice_foreach(i, val, slice, type)                                                                         \
    for ((i) = 0; (i) < (slice).count && ((val) = ((type *)(slice).items)[(i)], 1); ++(i))

#define pch_arr_clone(from, to, arena) ((to) = pch_da_clone((from), (to), sizeof(*(to)), (arena)))

#define pch_ring_head(a) ((a) ? PCH_DS_META_RING(a).head : 0)
#define pch_ring_tail(a) ((a) ? PCH_DS_META_RING(a).tail : 0)
#define pch_ring_mask(a) (pch_arr_capacity(a) - 1)

#define pch_rmres(da, len, arena_ptr)                                                                                  \
    (assert((da) ? PCH_DS_TYPE(da) == PCH_TYPE_RING : 1),                                                              \
     ((da) = pch_ring_grow((da), sizeof(*(da)), (len), (arena_ptr))))

#define pch_rinit(da, arena_ptr) (pch_rmres((da), (PCH_RING_INIT_CAP), (arena_ptr)))

#define pch_rsetcap(da, cap) (pch_rmres((da), (cap), (pch_arr_arena(da))))

#define pch_rempty(da) (pch_arr_count(da) == 0)

#define pch_renq(da, item)                                                                                             \
    (pch_rmres((da), pch_arr_count(da) + 1, pch_arr_arena(da)), (PCH_DS_HDR(da)->count++),                             \
     ((da)[pch_update_ring_tail(da)] = (item)))

#define pch_rdeq(da)                                                                                                   \
    (assert((!pch_rempty(da)) && "Trying to dequeue form an empty queue."), (PCH_DS_HDR(da)->count--),                 \
     ((da)[(pch_update_ring_head(da))]))

#define pch_rfull(da) (pch_arr_count(da) == pch_arr_capacity(da))

#define pch_rclear(da)                                                                                                 \
    ((PCH_DS_HDR(da)->count = 0), (PCH_DS_HDR(da)->meta.ring.tail = 0), (PCH_DS_HDR(da)->meta.ring.head = 0))

/* Start Map Stuff */

// /* Map */
// #define minit pch_minit
// #define mempty pch_mempty
// #define bhput pch_bhput
// #define shput pch_shput
// #define bhget pch_bhget
// #define shget pch_shget
// #define bhdel pch_bhdel
// #define shdel pch_shdel
// #define mlen pch_mlen
// #define msetcap pch_msetcap
// #define rfull pch_rfull
// #define mclear pch_mclear

/* Helper macros to access to buckets, check if growth is needed, etc */
#define pch_bhinit(da, arena) (pch_mres((da), (PCH_MAP_INIT_CAP), (PCH_MAP_BINARY_MODE), (arena)))

#define pch_shinit(da, arena) (pch_mres((da), (PCH_MAP_INIT_CAP), (PCH_MAP_STRING_MODE), (arena)))

#define pch_bhput(da, k, v)                                                                                            \
    ((pch_mres((da), pch_arr_count(da) + 1, (PCH_MAP_BINARY_MODE), pch_arr_arena(da))),                                \
     (pch_map_put_impl((da), &(k), sizeof(*(da)), sizeof((k)), (PCH_MAP_BINARY_MODE))),                                \
     ((da)[pch_map_current(da)].key = (k)), ((da)[pch_map_current(da)].value = (v)))

#define pch_shput(da, k, v)                                                                                            \
    (pch_mres((da), pch_arr_count(da) + 1, (PCH_MAP_STRING_MODE), pch_arr_arena(da)),                                  \
     pch_map_put_impl((da), (k), sizeof(*(da)), sizeof((k)), (PCH_MAP_STRING_MODE)),                                   \
     ((da)[pch_map_current(da)].key = (k)), ((da)[pch_map_current(da)].value = (v)))

#define pch_mres(da, len, mode, arena)                                                                                 \
    (!(da) || PCH_MAP_GROW_CHECK(da)                                                                                   \
         ? ((da) = (pch_map_grow((da), sizeof(*(da)), (len), sizeof((da)->key), (mode), arena)), (da))                 \
         : (da))

/* Binary Get: k is passed by address */
#define pch_bhget(da, k)                                                                                               \
    (pch_mres((da), (pch_arr_count(da) + 1), (PCH_MAP_BINARY_MODE), (pch_arr_arena(da))),                              \
     (pch_map_find((da), &(k), sizeof(*(da)), sizeof(k), (PCH_MAP_BINARY_MODE)),                                       \
      (pch_map_current(da) > -1 ? (da)[pch_map_current(da)].value : (da)[(0)].value)))

#define pch_bhgetp(da, k)                                                                                              \
    (pch_mres((da), (pch_arr_count(da) + 1), (PCH_MAP_BINARY_MODE), (pch_arr_arena(da))),                              \
     (pch_map_find((da), &(k), sizeof(*(da)), sizeof(k), (PCH_MAP_BINARY_MODE)),                                       \
      ((pch_map_current(da) > -1 ? &(da)[pch_map_current(da)] : &(da)[(0)]))))

#define pch_bhgetvp(da, k)                                                                                             \
    (pch_mres((da), (pch_arr_count(da) + 1), (PCH_MAP_BINARY_MODE), (pch_arr_arena(da))),                              \
     (pch_map_find((da), (k), sizeof(*(da)), 0, (PCH_MAP_BINARY_MODE)),                                                \
      ((pch_map_current(da) > -1 ? &(da)[pch_map_current(da)].value : &(da)[(0)].value))))

/* String Get: k is the char* */
#define pch_shget(da, k)                                                                                               \
    (pch_mres((da), (pch_arr_count(da) + 1), (PCH_MAP_STRING_MODE), (pch_arr_arena(da))),                              \
     (pch_map_find((da), (k), sizeof(*(da)), 0, (PCH_MAP_STRING_MODE)), ((da)[pch_map_current(da)].value)))

#define pch_shgetp(da, k)                                                                                              \
    (pch_mres((da), (pch_arr_count(da) + 1), (PCH_MAP_STRING_MODE), (pch_arr_arena(da))),                              \
     (pch_map_find((da), (k), sizeof(*(da)), 0, (PCH_MAP_STRING_MODE)),                                                \
      ((pch_map_current(da) > -1 ? &(da)[pch_map_current(da)] : &(da)[(0)]))))

#define pch_shgetvp(da, k)                                                                                             \
    (pch_mres((da), (pch_arr_count(da) + 1), (PCH_MAP_STRING_MODE), (pch_arr_arena(da))),                              \
     (pch_map_find((da), (k), sizeof(*(da)), 0, (PCH_MAP_STRING_MODE)),                                                \
      ((pch_map_current(da) > -1 ? &(da)[pch_map_current(da)].value : &(da)[(0)].value))))

#define pch_ok(da) (pch_map_current(da) != (-1))

#define pch_bhgeti(da, k)                                                                                              \
    (pch_mres((da), (pch_arr_count(da) + 1), (PCH_MAP_BINARY_MODE), (pch_arr_arena(da))),                              \
     (pch_map_find((da), &(k), sizeof(*(da)), sizeof(k), (PCH_MAP_BINARY_MODE)), pch_map_current(da)))

#define pch_shgeti(da, k)                                                                                              \
    (pch_mres((da), (pch_arr_count(da) + 1), (PCH_MAP_STRING_MODE), (pch_arr_arena(da))),                              \
     pch_map_find((da), (k), sizeof(*(da)), 0, (PCH_MAP_STRING_MODE)), (pch_map_current(da)))

#define pch_mempty(da) (pch_arr_count(da) == 0)

#define pch_mlen(da) (pch_arr_count(da))

#define pch_bhsetcap(da, len)                                                                                          \
    (pch_mres((da), ((pch_arr_count(da) > (len)) ? pch_arr_count(da) : (len)), (PCH_MAP_BINARY_MODE),                  \
              (pch_arr_arena(da))))

#define pch_shsetcap(da, len)                                                                                          \
    (pch_mres((da), ((pch_arr_count(da) > (len)) ? pch_arr_count(da) : (len)), (PCH_MAP_STRING_MODE),                  \
              (pch_arr_arena(da))))

#define pch_mclear(da) ((da) = (pch_map_clear((da))))

#define pch_bhdel(da, k) (pch_map_del((da), sizeof(*(da)), &(k), sizeof((k)), (PCH_MAP_BINARY_MODE)))

#define pch_shdel(da, k) (pch_map_del((da), sizeof(*(da)), (k), sizeof((k)), (PCH_MAP_STRING_MODE)))

static size_t pch_next_pow2(size_t n, size_t init);
void *pch_ds_grow(void *da, size_t item_size, size_t needed, void *arena_ptr);
void *pch_ring_grow(void *ptr, size_t item_size, size_t needed, void *arena_ptr);
void *pch_map_clear(void *da);
int pch_map_del(void *da, size_t item_size, const void *key, size_t keysize, int mode);
size_t pch_update_ring_head(void *ptr);
size_t pch_update_ring_tail(void *ptr);
pch_slice pch_slice_from_array(void *ptr, size_t total_count, size_t item_size, size_t start, size_t requested_len);
void *pch_slice_to_arr(pch_slice s, void *new_da, size_t item_size, void *arena);
void *pch_da_clone(void *from, void *to, size_t item_size, void *arena);
void *pch_map_grow(void *ptr, size_t item_size, size_t needed, size_t keysize, int mode, void *arena);
void pch_map_find(void *da, const void *key, size_t item_size, size_t keysize, int mode);
void pch_map_put_impl(void *da, const void *key, size_t item_size, size_t keysize, int mode);

#endif /* INCLUDE_PCH_DS_H_ */

#ifdef PCH_DS_IMPLEMENTATION

static size_t pch_next_pow2(size_t n, size_t init)
{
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

void *pch_ds_grow(void *da, size_t item_size, size_t needed, void *arena_ptr)
{
    size_t cap = pch_arr_capacity(da);
    size_t total_size;
    void *h;

    if (da != NULL && needed <= cap)
        return da;

    cap = pch_next_pow2(needed, PCH_INIT_CAP);

    /* Calculate total size: Header + Data */
    total_size = sizeof(pch_ds_hdr) + (cap * item_size);

    h = PCH_REALLOC(arena_ptr, da ? PCH_DS_HDR(da) : NULL, total_size);
    assert(h != NULL && "No more ram for you");

    {
        pch_ds_hdr *hdr = (pch_ds_hdr *)h;
        hdr->capacity = cap;
        if (!da)
        {
            hdr->count = 0;
            hdr->arena = arena_ptr;
            hdr->type = PCH_TYPE_VECTOR;
        }

        return (void *)(hdr + 1);
    }
}

void *pch_ring_grow(void *ptr, size_t item_size, size_t needed, void *arena_ptr)
{
    pch_ds_hdr *old_hdr;
    pch_ds_hdr *new_hdr;
    void *new_raw;
    void *new_ptr;
    size_t old_cap;
    size_t new_cap;
    size_t head;
    size_t tail;
    size_t total_bytes;

    old_hdr = (ptr != NULL) ? PCH_DS_HDR(ptr) : NULL;
    old_cap = (old_hdr != NULL) ? old_hdr->capacity : 0;

    if (needed <= old_cap && ptr != NULL)
    {
        return ptr;
    }

    /* 1. Calculate new power-of-two capacity */
    new_cap = (needed < PCH_RING_INIT_CAP) ? PCH_RING_INIT_CAP : needed;
    new_cap = pch_next_pow2(new_cap, PCH_RING_INIT_CAP);

    /* 2. Grow the block in-place if possible */
    total_bytes = sizeof(pch_ds_hdr) + (new_cap * item_size);
    new_raw = PCH_REALLOC(arena_ptr, old_hdr, total_bytes);
    assert(new_raw != NULL && "Allocation failed");

    new_hdr = (pch_ds_hdr *)new_raw;
    new_ptr = (void *)((char *)new_hdr + sizeof(pch_ds_hdr));

    if (old_hdr == NULL)
    {
        /* Initialize new header */
        new_hdr->arena = arena_ptr;
        new_hdr->capacity = new_cap;
        new_hdr->count = 0;
        new_hdr->type = PCH_TYPE_RING;
        new_hdr->meta.ring.head = 0;
        new_hdr->meta.ring.tail = 0;
    }
    else
    {
        head = new_hdr->meta.ring.head;
        tail = new_hdr->meta.ring.tail;

        /* 3. Handle the Wrapped State
           If tail <= head and the buffer is not empty (count > 0),
           the data is logically wrapped around the physical end.
        */
        if (new_hdr->count > 0 && tail <= head)
        {
            /* We move the segment from [head ... old_cap] to the
               new end of the buffer [new_cap - (old_cap - head) ... new_cap]
            */
            size_t items_to_move = old_cap - head;
            size_t new_head = new_cap - items_to_move;

            void *src = (char *)new_ptr + (head * item_size);
            void *dst = (char *)new_ptr + (new_head * item_size);

            memmove(dst, src, items_to_move * item_size);

            /* Update the head to the new position */
            new_hdr->meta.ring.head = new_head;
        }

        /* Update capacity to the new size */
        new_hdr->capacity = new_cap;
    }

    return new_ptr;
}

size_t pch_update_ring_head(void *ptr)
{
    size_t old_head = PCH_DS_HDR(ptr)->meta.ring.head;
    PCH_DS_HDR(ptr)->meta.ring.head = ((pch_ring_head(ptr) + 1) & (pch_ring_mask(ptr)));
    return old_head;
}

size_t pch_update_ring_tail(void *ptr)
{
    size_t old_tail = pch_ring_tail(ptr);
    PCH_DS_HDR(ptr)->meta.ring.tail = ((old_tail + 1) & pch_ring_mask(ptr));
    return old_tail;
}

pch_slice pch_slice_from_array(void *ptr, size_t total_count, size_t item_size, size_t start, size_t requested_len)
{
    pch_slice s;

    if (start >= total_count)
    {
        s.items = NULL;
        s.count = 0;
        return s;
    }

    if (start + requested_len > total_count || requested_len == PCH_MAX_IDX)
    {
        s.count = total_count - start;
    }
    else
    {
        s.count = requested_len;
    }

    s.items = (void *)((char *)ptr + (start * item_size));

    return s;
}

void *pch_slice_to_arr(pch_slice s, void *new_da, size_t item_size, void *arena)
{
    /* Create a new dynamic array with the required capacity */
    new_da = pch_ds_grow(new_da, item_size, s.count, arena);
    memcpy(new_da, s.items, s.count * item_size);
    PCH_DS_HDR(new_da)->count = s.count;
    return new_da;
}

void *pch_da_clone(void *from, void *to, size_t item_size, void *arena)
{
    to = pch_ds_grow(to, item_size, pch_arr_count(from), arena);
    memcpy(to, PCH_DS_HDR(from), sizeof(pch_ds_hdr) + pch_arr_count(from) * item_size);

    to = (pch_ds_hdr *)to + 1;

    return to;
}

/* Map Stuff starts here */

#define PCH_FNV_OFFSET 2166136261U
#define PCH_FNV_PRIME 16777619U

static size_t pch_hash_string(const char *str)
{
    size_t hash = PCH_FNV_OFFSET;

    while (*str)
    {
        hash ^= (size_t)(*str++);
        hash *= PCH_FNV_PRIME;
    }

    return (hash == 0) ? 1 : hash;
}

static size_t pch_hash_bytes(const void *ptr, size_t len)
{
    const unsigned char *p = (const unsigned char *)ptr;
    size_t hash = PCH_FNV_OFFSET;
    size_t i;

    for (i = 0; i < len; ++i)
    {
        hash ^= (size_t)p[i];
        hash *= PCH_FNV_PRIME;
    }
    return (hash == 0) ? 1 : hash;
}

static int pch_is_key_equal(void *da, const void *key, size_t item_size, size_t keysize, int mode, int index)
{
    void *entry = (char *)da + (item_size * index);

    if (mode >= PCH_MAP_STRING_MODE)
    {
        const char *search_key = (const char *)key;
        const char *entry_key = *(const char **)entry;
        return (entry_key && search_key) ? 0 == (strcmp(search_key, entry_key)) : 0;
    }
    else
    {
        return 0 == memcmp(key, entry, keysize);
    }
}

static size_t pch_hash_fn(const void *ptr, size_t keysize, int mode)
{
    if (mode >= PCH_MAP_STRING_MODE)
        return pch_hash_string(*(char **)ptr);
    else
        return pch_hash_bytes(ptr, keysize);
}

static void pch_map_rehash(void *da, size_t item_size, size_t keysize, int mode)
{
    pch_ds_hdr *da_h;
    pch_map_slot *slots;
    size_t new_mask, i, h, idx;
    void *entry;

    da_h = PCH_DS_HDR(da);

    /* Sparse array lives at the end: Header + Dense[Capacity] */
    slots = PCH_MAP_SLOTS(da);
    new_mask = (pch_arr_capacity(da) * 2) - 1;

    /* 4. Initialize hashes to 0 */
    memset(slots, 0, (pch_arr_capacity(da) * 2) * sizeof(pch_map_slot));

    // printf("count is %zu\n", da_h->count);
    // printf("capacity is %zu\n", da_h->capacity);
    for (i = 0; i < da_h->count; ++i)
    {
        entry = (char *)da + (i * item_size);

        /* 1. Calculate hash of the key (Assumed to be at start of struct) */
        h = pch_hash_fn(entry, keysize, mode);
        idx = h & new_mask;

        /* 2. Linear probe for an empty slot in the new sparse array */
        while (slots[idx].hash != 0)
        {
            idx = (idx + 1) & new_mask;
        }

        /* 3. Link sparse slot to dense index */
        slots[idx].hash = h;
        slots[idx].index = (int)i;
    }
}

void *pch_map_grow(void *ptr, size_t item_size, size_t needed, size_t keysize, int mode, void *arena)
{
    pch_ds_hdr *current_h = NULL;
    size_t new_cap;
    size_t num_buckets;
    size_t dense_size;
    size_t total_size;
    void *da;
    void *h;

    new_cap = (needed < PCH_MAP_INIT_CAP) ? PCH_MAP_INIT_CAP : needed;
    new_cap = pch_next_pow2(new_cap, PCH_MAP_INIT_CAP);

    if ((ptr != NULL) && new_cap <= pch_arr_capacity(ptr))
    {
        return ptr;
    }

    num_buckets = new_cap * 2;

    /* 2. Calculate Total Size: Header + Dense + Sparse */
    dense_size = new_cap * item_size;
    total_size = sizeof(pch_ds_hdr) + dense_size + (num_buckets * sizeof(pch_map_slot));

    /* 3. Allocation */
    h = PCH_REALLOC(arena, (ptr) ? PCH_DS_HDR(ptr) : NULL, total_size);
    assert(h != NULL && "No more ram for you");

    current_h = (pch_ds_hdr *)h;
    da = (void *)(current_h + 1);

    current_h->capacity = new_cap;
    current_h->meta.map.buckets_offset = dense_size;
    current_h->meta.map.current = -1;

    /* 5. Rehash if old data exists */
    if (ptr)
    {
        pch_map_rehash(da, item_size, keysize, mode);
    }
    else
    {
        current_h->arena = arena;
        current_h->count = 0;
        current_h->type = PCH_TYPE_MAP;
        current_h->meta.map.factor = PCH_MAP_INITIAL_FACTOR;
        current_h->meta.map.current = -1;
    }

    return da;
}

void pch_map_find(void *da, const void *key, size_t item_size, size_t keysize, int mode)
{
    pch_ds_hdr *h;
    pch_map_slot *slots;
    size_t hash, mask, idx;

    if (!da)
        return;

    h = PCH_DS_HDR(da);
    slots = PCH_MAP_SLOTS(da);
    mask = (h->capacity * 2) - 1;

    hash = (mode >= PCH_MAP_STRING_MODE) ? pch_hash_string((const char *)key) : pch_hash_bytes(key, keysize);
    idx = hash & mask;

    while (slots[idx].hash != 0)
    {
        if (slots[idx].hash == hash)
        {
            if (pch_is_key_equal(da, key, item_size, keysize, mode, slots[idx].index))
            {
                // printf("found at index %d\n", slots[idx].index);
                pch_map_current(da) = slots[idx].index;
                return;
            }
        }
        idx = (idx + 1) & mask;
    }
    pch_map_current(da) = (-1);
    return;
}

void pch_map_put_impl(void *da, const void *key, size_t item_size, size_t keysize, int mode)
{
    pch_ds_hdr *h;
    pch_map_slot *slots;
    size_t hash, mask, idx;

    h = PCH_DS_HDR(da);
    slots = PCH_MAP_SLOTS(da);
    mask = (h->capacity * 2) - 1;

    hash = (mode >= PCH_MAP_STRING_MODE) ? pch_hash_string((const char *)key) : pch_hash_bytes(key, keysize);
    idx = hash & mask;

    /* 2. The Single-Pass Probe */
    while (slots[idx].hash != 0)
    {
        /* Check if key already exists to update it */
        if (slots[idx].hash == hash)
        {
            if (pch_is_key_equal(da, key, item_size, keysize, mode, slots[idx].index))
            {
                pch_map_current(da) = slots[idx].index;
                return;
            }
        }
        idx = (idx + 1) & mask;
    }

    /* 3. If we are here, we found an empty slot (slots[idx].hash == 0) */
    slots[idx].hash = hash;
    slots[idx].index = (int)h->count;
    pch_map_current(da) = (int)h->count;
    h->count++;
    return;
}

void *pch_map_clear(void *da)
{
    pch_map_slot *slots;

    if (!da)
    {
        return da;
    }

    slots = PCH_MAP_SLOTS(da);
    PCH_DS_HDR(da)->count = 0;
    memset(slots, 0, PCH_DS_HDR(da)->capacity * 2 * sizeof(pch_map_slot));

    return da;
}

int pch_map_del(void *da, size_t item_size, const void *key, size_t keysize, int mode)
{
    pch_ds_hdr *h;
    pch_map_slot *slots;
    size_t hash, mask, idx;
    int final_index = (int)pch_arr_count(da) - 1;
    int i = -1;

    h = PCH_DS_HDR(da);
    slots = PCH_MAP_SLOTS(da);
    mask = (h->capacity * 2) - 1;

    hash = (mode >= PCH_MAP_STRING_MODE) ? pch_hash_string((const char *)key) : pch_hash_bytes(key, keysize);
    idx = hash & mask;

    while (slots[idx].hash != 0)
    {
        if (slots[idx].hash == hash)
        {
            if (pch_is_key_equal(da, key, item_size, keysize, mode, slots[idx].index))
            {
                i = slots[idx].index;
                slots[idx].index = -1;
                slots[idx].hash = 0;
                break;
            }
        }
        idx = (idx + 1) & mask;
    }

    if (i == -1)
    {
        return 0;
    }
    else if (i == final_index)
    {
        h->count--;
        return 1;
    }
    else
    {
        memmove((char *)da + item_size * i, (char *)da + item_size * final_index, item_size);
        hash = (mode >= PCH_MAP_STRING_MODE) ? pch_hash_string(*(char **)((char *)da + item_size * i))
                                             : pch_hash_bytes((char *)da + item_size * i, keysize);
        idx = hash & mask;

        while (slots[idx].hash != 0)
        {
            if (slots[idx].hash == hash)
            {
                if ((mode >= PCH_MAP_STRING_MODE)
                        ? pch_is_key_equal(da, *(char **)(char *)da + item_size * i, item_size, keysize, mode,
                                           slots[idx].index)
                        : pch_is_key_equal(da, (char *)da + item_size * i, item_size, keysize, mode, slots[idx].index))
                {
                    i = slots[idx].index;
                    slots[idx].index = i;
                    slots[idx].hash = hash;
                    h->count--;
                    return 1;
                }
            }
            idx = (idx + 1) & mask;
        }
    }

    /* Shouldn't be reach */
    return 0;
}

#endif /* PCH_IMPLEMENTATION */
