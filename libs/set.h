#ifndef SET_H_
#define SET_H_

/*
 * set.h - Single header file set library
 *
 * A hash table based set implementation using FNV-1a hashing and configurable tree structure.
 * Designed for arena allocation with efficient set operations and membership testing.
 *
 * ===========================================================================
 * QUICK START
 * ===========================================================================
 *
 * In *one* C file, do this:
 *   #define SET_IMPLEMENTATION
 *   #include "set.h"
 *
 * In other files, just:
 *   #include "set.h"
 *
 * ===========================================================================
 * BASIC USAGE EXAMPLE
 * ===========================================================================
 *
 *   #define SET_IMPLEMENTATION
 *   #include "set.h"
 *
 *   Arena arena = {0};
 *
 *   // Create a set of strings
 *   Set words = set_create(&arena);
 *
 *   // Insert items
 *   set_insert(&words, "apple", 0);
 *   set_insert(&words, "banana", 0);
 *   set_insert(&words, "apple", 0);    // Duplicate - won't be added
 *
 *   // Check membership
 *   if (set_find(&words, "apple", 0)) {
 *       printf("Found apple!\n");
 *   }
 *
 *   // Remove items
 *   if (set_remove(&words, "banana", 0)) {
 *       printf("Removed banana\n");
 *   }
 *
 *   printf("Set contains %ld items\n", words.length);
 *
 * ===========================================================================
 * SET OPERATIONS EXAMPLE
 * ===========================================================================
 *
 *   Set setA = set_create(&arena);
 *   Set setB = set_create(&arena);
 *
 *   // Populate sets
 *   set_insert(&setA, "a", 0);
 *   set_insert(&setA, "b", 0);
 *   set_insert(&setA, "c", 0);
 *
 *   set_insert(&setB, "b", 0);
 *   set_insert(&setB, "c", 0);
 *   set_insert(&setB, "d", 0);
 *
 *   // Union: {a, b, c, d}
 *   Set union_set = set_union(&setA, &setB, &arena);
 *
 *   // Intersection: {b, c}
 *   Set intersect = set_intersection(&setA, &setB, &arena);
 *
 *   // Difference: {a} (items in A but not in B)
 *   Set diff = set_difference(&setA, &setB, &arena);
 *
 *   // Symmetric difference: {a, d} (items in either set but not both)
 *   Set sym_diff = set_symmetric_difference(&setA, &setB, &arena);
 *
 *   // Subset testing
 *   Set small = set_create(&arena);
 *   set_insert(&small, "b", 0);
 *   if (set_is_subset(&small, &setA)) {
 *       printf("small is a subset of setA\n");
 *   }
 *
 * ===========================================================================
 * ADVANCED USAGE
 * ===========================================================================
 *
 * // Binary keys (non-string data)
 * struct Point { int x, y; };
 * Set points = set_create(&arena);
 * struct Point p1 = {10, 20};
 * struct Point p2 = {30, 40};
 * set_insert(&points, &p1, sizeof(p1));
 * set_insert(&points, &p2, sizeof(p2));
 *
 * // Iterate over all items
 * SetItem *items = set_items(&points, &arena);
 * for (long i = 0; i < points.length; i++) {
 *     struct Point *p = (struct Point*)items[i].key.data;
 *     printf("Point: (%d, %d)\n", p->x, p->y);
 * }
 *
 * // Clone a set
 * Set copy = set_clone(&points, &arena);
 *
 * ===========================================================================
 * CONFIGURATION OPTIONS
 * ===========================================================================
 *
 * Before including this file, you can define:
 *
 * #define SET_HASH_SHIFT 3         // Tree branching factor (default: 2)
 *                                  // Higher = faster lookups, more memory
 *                                  // Children per node = 2^SET_HASH_SHIFT
 *
 * #define SET_HASH_BITS 32         // Hash space size (default: 64)
 *                                  // 32-bit uses less memory, 64-bit better distribution
 *
 * #define SET_FNV_OFFSET_BASIS     // Custom FNV-1a offset basis
 * #define SET_FNV_PRIME            // Custom FNV-1a prime multiplier
 *
 * ===========================================================================
 * PERFORMANCE CHARACTERISTICS
 * ===========================================================================
 *
 * Time Complexity:
 *   - Insert:      O(log n) average, O(n) worst case
 *   - Find:        O(log n) average, O(n) worst case
 *   - Remove:      O(log n) average, O(n) worst case
 *   - Union:       O(m + n)
 *   - Intersection: O(min(m, n) * log(max(m, n)))
 *   - Difference:  O(m * log(n))
 *   - Subset test: O(m * log(n)) where m is smaller set
 *
 * Memory Usage:
 *   - Base overhead: 32 bytes per Set
 *   - Per item: 24 + key_size bytes
 *   - Tree nodes: (2^SET_HASH_SHIFT) * 8 bytes per node
 *
 * ===========================================================================
 * NOTES
 * ===========================================================================
 *
 * - All memory is managed through arena allocation
 * - String keys (size=0) automatically include null terminator
 * - Removed items are marked but not freed (arena limitation)
 * - Thread safety: Not thread-safe, external synchronization required
 * - Hash collisions are handled via tree traversal
 * - Set operations create new sets, original sets are unchanged
 */

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#ifndef ARENA_H
#include "arena.h"
#endif

/* Hash configuration */
#ifndef SET_HASH_SHIFT
#define SET_HASH_SHIFT 2
#endif

#ifndef SET_HASH_BITS
#define SET_HASH_BITS 64
#endif

#ifndef SET_FNV_OFFSET_BASIS
#define SET_FNV_OFFSET_BASIS 0xcbf29ce484222325UL
#endif

#ifndef SET_FNV_PRIME
#define SET_FNV_PRIME 0x00000100000001b3UL
#endif

typedef struct Set Set;
typedef struct SetItem SetItem;

/**
 * @brief Represents a set of unique keys
 */
struct Set
{
    Arena *arena;
    long length;
    SetItem *begin;
    SetItem *end;
};

/**
 * @brief Represents a single item in a set
 */
struct SetItem
{
    struct
    {
        void *data;
        long size;
    } key;
    SetItem *child[1 << SET_HASH_SHIFT];
    SetItem *next;
};

/* ---------------------------------------------------------------------------
 * Iteration helper (C89-friendly)
 * ---------------------------------------------------------------------------
 * Iterate live (non-deleted) items without allocating an array.
 * Always iterates SetItem nodes.
 *
 * Usage (C99 and later):
 *   set_foreach(it, &myset) {
 *       // use it->key.data (size in it->key.size)
 *   }
 *
 * Usage (strict C89 fallback): declare the iterator before the loop:
 *   SetItem *it;
 *   set_foreach(it, &myset) {
 *       // use it
 *   }
 *
 * Notes:
 *  - Skips items with key.size == 0 (logically deleted).
 *  - Do not mutate structure links while iterating.
 */
#if defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)
/* C99+: can declare iterator in the for-init */
#define set_foreach(var, setptr)                                                   \
    for (SetItem * (var) = (SetItem *)((setptr) ? (setptr)->begin : (SetItem *)0); \
         (var) != (SetItem *)0;                                                    \
         (var) = (var)->next)                                                      \
        if ((var)->key.size)
#else
/* C89: require 'SetItem *var;' be declared before using this macro. */
#define set_foreach(var, setptr)                            \
    for ((var) = (setptr) ? (setptr)->begin : (SetItem *)0; \
         (var) != (SetItem *)0;                             \
         (var) = (var)->next)                               \
        if ((var)->key.size)
#endif


#ifndef BOOL_H_
#define BOOL_H_
  #define bool int
  #define false 0
  #define true 1
#endif

/* Public API functions */
Set set_create(Arena *arena);
bool set_insert(Set *self, const void *key, long size);
bool set_remove(Set *self, const void *key, long size);
bool set_find(const Set *self, const void *key, long size);
Set set_clone(const Set *self, Arena *arena);
SetItem *set_items(const Set *self, Arena *arena);
Set set_union(const Set *self, const Set *other, Arena *arena);
Set set_intersection(const Set *self, const Set *other, Arena *arena);
Set set_difference(const Set *self, const Set *other, Arena *arena);
Set set_symmetric_difference(const Set *self, const Set *other, Arena *arena);
bool set_is_subset(const Set *self, const Set *other);
bool set_is_superset(const Set *self, const Set *other);
void set_reset(Set *self);

#endif /* SET_H_ */

#ifdef SET_IMPLEMENTATION

/* Hash constants derived from defines */
static const long set_hash_shift = SET_HASH_SHIFT;
static const long set_branch_select = SET_HASH_BITS - SET_HASH_SHIFT;

/**
 * @brief Create a new set
 * @param arena Pointer to an arena allocator
 * @return New set instance
 */
Set set_create(Arena *arena)
{
    Set set = {0};
    set.arena = arena;
    return set;
}

static uint64_t x__set_hash_fnv1a(const char *key, long size)
{
    const uint64_t basis = SET_FNV_OFFSET_BASIS;
    const uint64_t prime = SET_FNV_PRIME;
    uint64_t hash = basis;
    const char *byte;
    for (byte = key; byte < key + size; byte++)
    {
        hash ^= *byte;
        hash *= prime;
    }
    return hash;
}

static bool x__set_key_equals(const SetItem *item, const void *key, long size)
{
    return item->key.size == size && !memcmp(item->key.data, key, size);
}

static void x__set_item_init(const Set *self, SetItem *item, const void *key, long size)
{
    item->key.data = arena_memdup(self->arena, key, 1, size, sizeof(void *));
    item->key.size = size;
}

/**
 * @brief Insert a new item into a set
 * @param self Pointer to a set
 * @param key Pointer to the key data
 * @param size Size of the key data in bytes (optional)
 * @return `true` if the key is newly added, or `false` if it already exists
 * @note If `size == 0`, `key` is assumed to be a null-terminated string
 */
bool set_insert(Set *self, const void *key, long size)
{
    SetItem **item;
    uint64_t hash;
    if (!size)
    {
        size = strlen(key) + 1;
    }
    
    item = &self->begin;

    for (hash = x__set_hash_fnv1a(key, size); *item; hash <<= set_hash_shift)
    {
        if (!(*item)->key.size)
        {
            break;
        }
        if (x__set_key_equals(*item, key, size))
        {
            return false;
        }
        item = &(*item)->child[hash >> set_branch_select];
    }
    if (!*item)
    {
        *item = arena_calloc(self->arena, 1, sizeof(SetItem), sizeof(void *));
        if (self->end)
        {
            self->end->next = *item;
        }
        self->end = *item;
    }
    x__set_item_init(self, *item, key, size);
    self->length += 1;
    return true;
}

/**
 * @brief Remove an item from a set
 * @param self Pointer to a set
 * @param key Pointer to the key data
 * @param size Size of the key data in bytes (optional)
 * @return `true` if the key is successfully removed, or `false` if it is not found
 * @note If `size == 0`, `key` is assumed to be a null-terminated string
 */
bool set_remove(Set *self, const void *key, long size)
{
    SetItem *item;
    uint64_t hash;
    
    if (!size)
    {
        size = strlen(key) + 1;
    }
    item = self->begin;
    for (hash = x__set_hash_fnv1a(key, size); item; hash <<= set_hash_shift)
    {
        if (x__set_key_equals(item, key, size))
        {
            item->key.size = 0;
            self->length -= 1;
            return true;
        }
        item = item->child[hash >> set_branch_select];
    }
    return false;
}

/**
 * @brief Find an item of a set
 * @param self Pointer to a set
 * @param key Pointer to the key data
 * @param size Size of the key data in bytes (optional)
 * @return `true` if the key exists, or `false` if it is not found
 * @note If `size == 0`, `key` is assumed to be a null-terminated string
 */
bool set_find(const Set *self, const void *key, long size)
{
    SetItem *item;
    uint64_t hash;
    if (!size)
    {
        size = strlen(key) + 1;
    }
    item = self->begin;
    for (hash = x__set_hash_fnv1a(key, size); item; hash <<= set_hash_shift)
    {
        if (x__set_key_equals(item, key, size))
        {
            return true;
        }
        item = item->child[hash >> set_branch_select];
    }
    return false;
}

/**
 * @brief Create a clone of a set
 * @param self Pointer to a set
 * @param arena Pointer to an arena allocator (optional)
 * @return Cloned set instance
 * @note If no arena allocator is passed, the arena allocator of the set is used
 */
Set set_clone(const Set *self, Arena *arena)
{
    SetItem *item;
    Set dict = {0};
    dict.arena = arena ? arena : self->arena;
    
    set_foreach(item, self)
    {
        set_insert(&dict, item->key.data, item->key.size);
    }
    return dict;
}

/**
 * @brief Retrieve an array of set items
 * @param self Pointer to a set
 * @param arena Pointer to an arena allocator (optional)
 * @return Pointer to an array of items
 * @note If no arena allocator is passed, the arena allocator of the set is used
 */
SetItem *set_items(const Set *self, Arena *arena)
{
    SetItem *item;
    SetItem *items = arena_malloc(arena, self->length, sizeof(SetItem), sizeof(void *));
    long index = 0;

    arena = arena ? arena : self->arena;
    set_foreach(item, self)
    {
        items[index++] = *item;
    }

    return items;
}

/**
 * @brief Compute the union of two sets
 * @param self Pointer to a set
 * @param other Pointer to another set
 * @param arena Pointer to an arena allocator (optional)
 * @return New set containing all unique items from both sets
 */
Set set_union(const Set *self, const Set *other, Arena *arena)
{
    SetItem *item;
    Set set = set_clone(self, arena);
    set_foreach(item, other)
    {
        set_insert(&set, item->key.data, item->key.size);
    }
    return set;
}

/**
 * @brief Compute the intersection of two sets
 * @param self Pointer to a set
 * @param other Pointer to another set
 * @param arena Pointer to an arena allocator (optional)
 * @return New set containing items common to both sets
 */
Set set_intersection(const Set *self, const Set *other, Arena *arena)
{
    SetItem *item;
    Set set = set_create(arena ? arena : self->arena);
    set_foreach(item, self)
    {
        if (set_find(other, item->key.data, item->key.size))
        {
            set_insert(&set, item->key.data, item->key.size);
        }
    }
    return set;
}

/**
 * @brief Compute the difference of two sets
 * @param self Pointer to a set
 * @param other Pointer to another set
 * @param arena Pointer to an arena allocator (optional)
 * @return New set containing items in the first set but not in the second
 */
Set set_difference(const Set *self, const Set *other, Arena *arena)
{
    SetItem *item;
    Set set = set_create(arena ? arena : self->arena);
    set_foreach(item, self)
    {
        if (!set_find(other, item->key.data, item->key.size))
        {
            set_insert(&set, item->key.data, item->key.size);
        }
    }
    return set;
}

/**
 * @brief Compute the symmetric difference of two sets
 * @param self Pointer to a set
 * @param other Pointer to another set
 * @param arena Pointer to an arena allocator (optional)
 * @return New set containing items that are in either of the sets but not in both
 */
Set set_symmetric_difference(const Set *self, const Set *other, Arena *arena)
{
    SetItem *item;
    Set set = set_create(arena ? arena : self->arena);
    set_foreach(item, self)
    {
        if (!set_find(other, item->key.data, item->key.size))
        {
            set_insert(&set, item->key.data, item->key.size);
        }
    }

    set_foreach(item, other)
    {
        if (!set_find(self, item->key.data, item->key.size))
        {
            set_insert(&set, item->key.data, item->key.size);
        }
    }

    return set;
}

/**
 * @brief Check if one set is a subset of another
 * @param self Pointer to a set
 * @param other Pointer to another set
 * @return `true` if all items in the first set are also in the second, or `false` otherwise
 */
bool set_is_subset(const Set *self, const Set *other)
{
    SetItem *item;
    set_foreach(item, self)
    {
        if (!set_find(other, item->key.data, item->key.size))
        {
            return false;
        }
    }
    return true;
}

/**
 * @brief Check if one set is a superset of another
 * @param self Pointer to a set
 * @param other Pointer to another set
 * @return `true` if all items in the second set are also in the first, or `false` otherwise
 */
bool set_is_superset(const Set *self, const Set *other)
{
    return set_is_subset(other, self);
}

/**
 * @brief Reset a set to empty state (soft reset)
 * @param self Pointer to a set
 * @note This does not free arena memory; it clears pointers and length only.
 *       To reclaim memory, reset/rewind the Arena externally.
 */
void set_reset(Set *self)
{
    self->begin = NULL;
    self->end = NULL;
    self->length = 0;
}

#endif /* SET_IMPLEMENTATION */
