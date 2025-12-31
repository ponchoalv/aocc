#ifndef DICT_H_
#define DICT_H_

/*
 * dict.h - Single header file dictionary library
 * 
 * A hash table implementation using FNV-1a hashing and configurable tree structure.
 * Designed for arena allocation with zero-copy semantics for pointer data.
 *
 * ===========================================================================
 * QUICK START
 * ===========================================================================
 *
 * In *one* C file, do this:
 *   #define DICT_IMPLEMENTATION
 *   #include "dict.h"
 *
 * In other files, just:
 *   #include "dict.h"
 *
 * ===========================================================================
 * BASIC USAGE EXAMPLE
 * ===========================================================================
 *
 *   #define DICT_IMPLEMENTATION
 *   #include "dict.h"
 *   
 *   Arena arena = {0};
 *   
 *   // Create dictionary for integer values
 *   Dict numbers = dict_create(&arena, sizeof(int));
 *   
 *   // Insert key-value pairs
 *   dict_insert(&numbers, "one", 0, &(int){1});
 *   dict_insert(&numbers, "two", 0, &(int){2});
 *   
 *   // Find values
 *   int *value = dict_find(&numbers, "one", 0);
 *   if (value) printf("Found: %d\n", *value);
 *   
 *   // Remove items
 *   int *removed = dict_remove(&numbers, "two", 0);
 *   if (removed) printf("Removed: %d\n", *removed);
 *
 * ===========================================================================
 * ADVANCED USAGE
 * ===========================================================================
 *
 * // Zero-copy mode for pointer data
 * Dict pointers = dict_create(&arena, 0);  // size=0 for direct pointer assignment
 * char *message = "Hello World";
 * dict_insert(&pointers, "greeting", 0, message);  // No copying, direct pointer
 * 
 * // Custom key sizes (binary keys)
 * struct Point { int x, y; };
 * struct Point key = {10, 20};
 * dict_insert(&numbers, &key, sizeof(key), &(int){42});
 * 
 * // Iterate over all items
 * DictItem *items = dict_items(&numbers, &arena);
 * for (long i = 0; i < numbers.length; i++) {
 *     printf("Key: %.*s, Value: %d\n", 
 *            (int)items[i].key.size, (char*)items[i].key.data,
 *            *(int*)items[i].data);
 * }
 * 
 * // Clone dictionary
 * Dict copy = dict_clone(&numbers, &arena);
 *
 * ===========================================================================
 * CONFIGURATION OPTIONS
 * ===========================================================================
 *
 * Before including this file, you can define:
 *
 * #define DICT_HASH_SHIFT 3        // Tree branching factor (default: 2)
 *                                  // Higher = faster lookups, more memory
 *                                  // Children per node = 2^DICT_HASH_SHIFT
 *
 * #define DICT_HASH_BITS 32        // Hash space size (default: 64)
 *                                  // 32-bit uses less memory, 64-bit better distribution
 *
 * #define DICT_FNV_OFFSET_BASIS    // Custom FNV-1a offset basis
 * #define DICT_FNV_PRIME           // Custom FNV-1a prime multiplier
 *
 * ===========================================================================
 * PERFORMANCE CHARACTERISTICS
 * ===========================================================================
 *
 * Time Complexity:
 *   - Insert: O(log n) average, O(n) worst case
 *   - Find:   O(log n) average, O(n) worst case  
 *   - Remove: O(log n) average, O(n) worst case
 *   - Clone:  O(n)
 *
 * Memory Usage:
 *   - Base overhead: 48 bytes per Dict
 *   - Per item: 32 + key_size + data_size bytes
 *   - Tree nodes: (2^DICT_HASH_SHIFT) * 8 bytes per node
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
 */

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#ifndef ARENA_H
#include "arena.h"
#endif

/* Hash configuration */
#ifndef DICT_HASH_SHIFT
#define DICT_HASH_SHIFT 2
#endif

#ifndef DICT_HASH_BITS
#define DICT_HASH_BITS 64
#endif

#ifndef DICT_FNV_OFFSET_BASIS
#define DICT_FNV_OFFSET_BASIS 0xcbf29ce484222325UL
#endif

#ifndef DICT_FNV_PRIME
#define DICT_FNV_PRIME 0x00000100000001b3UL
#endif

typedef struct Dict Dict;
typedef struct DictItem DictItem;
 
/* Data copy function */
typedef void *DictDataCopy(void *, const void *, long);

/**
 * @brief Represents a dictionary of key-data pairs
 */
struct Dict {
    Arena *arena;
    struct {
        long size;
        DictDataCopy *copy;
    } data;
    long length;
    DictItem *begin;
    DictItem *end;
};

/**
 * @brief Represents a single item of a dict
 */
struct DictItem {
    struct {
        void *data;
        long size;
    } key;
    void *data;
    DictItem *child[1 << DICT_HASH_SHIFT];
    DictItem *next;
};

/* ---------------------------------------------------------------------------
 * Iteration helper (C89-friendly)
 * ---------------------------------------------------------------------------
 * Iterate live (non-deleted) dictionary items without allocating an array.
 * Always iterates DictItem nodes.
 *
 * Usage (C99 and later):
 *   dict_foreach(it, &mydict) {
 *       // it->key.data (size in it->key.size), it->data for value
 *   }
 *
 * Usage (strict C89 fallback): declare the iterator before the loop:
 *   DictItem *it;
 *   dict_foreach(it, &mydict) {
 *       // use it
 *   }
 *
 * Notes:
 *  - Skips items with key.size == 0 (logically deleted).
 *  - Do not mutate structure links while iterating.
 */
#if defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)
/* C99+: can declare iterator in the for-init */
#define dict_foreach(var, dictptr)                                                       \
    for (DictItem * (var) = (DictItem *)((dictptr) ? (dictptr)->begin : (DictItem *)0);  \
         (var) != (DictItem *)0;                                                         \
         (var) = (var)->next)                                                            \
        if ((var)->key.size)
#else
/* C89: require 'DictItem *var;' be declared before using this macro. */
#define dict_foreach(var, dictptr)                               \
    for ((var) = (dictptr) ? (dictptr)->begin : (DictItem *)0;   \
         (var) != (DictItem *)0;                                 \
         (var) = (var)->next)                                    \
        if ((var)->key.size)
#endif

/* Public API functions */
Dict dict_create(Arena *arena, long size);
void *dict_insert(Dict *self, const void *key, long size, void *data);
void *dict_remove(Dict *self, const void *key, long size);
void *dict_find(const Dict *self, const void *key, long size);
Dict dict_clone(const Dict *self, Arena *arena);
DictItem *dict_items(const Dict *self, Arena *arena);

#endif /* DICT_H_ */

#ifdef DICT_IMPLEMENTATION

/* Hash constants derived from defines */
static const long dict_hash_shift = DICT_HASH_SHIFT;
static const long dict_branch_select = DICT_HASH_BITS - DICT_HASH_SHIFT;

/**
 * @brief Create a new dict
 * @param arena Pointer to an arena allocator
 * @param size Size of item data in bytes (optional)
 * @return New dict instance
 * @note If `size == 0`, the data pointers will be directly assigned rather than copied
 */
Dict dict_create(Arena *arena, long size) {
    Dict dict = {0};
    dict.arena = arena;
    dict.data.size = size;
    dict.data.copy = arena_memcpy;
    return dict;
}

static size_t x__dict_hash_fnv1a(const char *key, long size) {
    const size_t basis = DICT_FNV_OFFSET_BASIS;
    const size_t prime = DICT_FNV_PRIME;
    size_t hash = basis;
    char const *byte;
    for (byte = key; byte < key + size; byte++) {
        hash ^= *byte;
        hash *= prime;
    }
    return hash;
}

static int x__dict_key_equals(const DictItem *item, const void *key, long size) {
    return item->key.size == size && !memcmp(item->key.data, key, size);
}

static void x__dict_item_init(const Dict *self, DictItem *item, const void *key, long size,
                              void *data) {
    item->key.data = arena_memdup(self->arena, key, 1, size, sizeof(void *));
    item->key.size = size;
    if (data && self->data.size) {
        item->data = arena_malloc(self->arena, 1, self->data.size, sizeof(void *));
        self->data.copy(item->data, data, self->data.size);
    }
    else {
        item->data = data;
    }
}

/**
 * @brief Insert a new item into a dict
 * @param self Pointer to a dict
 * @param key Pointer to the key data
 * @param size Size of the key data in bytes (optional)
 * @param data Pointer to the item data
 * @return Pointer to the item data if the key already exists, or `nullptr` if it is a new key
 * @note If `size == 0`, `key` is assumed to be a null-terminated string
 */
void *dict_insert(Dict *self, const void *key, long size, void *data) {
    DictItem **item;
    uint64_t hash;

    if (!size) {
        size = strlen(key) + 1;
    }
    
    item = &self->begin;
    
    for (hash = x__dict_hash_fnv1a(key, size); *item; hash <<= dict_hash_shift) {
        if (!(*item)->key.size) {
            break;
        }
        if (x__dict_key_equals(*item, key, size)) {
            return (*item)->data;
        }
        item = &(*item)->child[hash >> dict_branch_select];
    }
    if (!*item) {
        *item = arena_calloc(self->arena, 1, sizeof(DictItem), sizeof(void *));
        if (self->end) {
            self->end->next = *item;
        }
        self->end = *item;
    }
    x__dict_item_init(self, *item, key, size, data);
    self->length += 1;
    return NULL;
}

/**
 * @brief Remove an item from a dict
 * @param self Pointer to a dict
 * @param key Pointer to the key data
 * @param size Size of the key data in bytes (optional)
 * @return Pointer to the item data, or `nullptr` if the key is not found
 * @note If `size == 0`, `key` is assumed to be a null-terminated string
 */
void *dict_remove(Dict *self, const void *key, long size) {
    DictItem *item;
    uint64_t hash;
    if (!size) {
        size = strlen(key) + 1;
    }
    item = self->begin;
    for (hash = x__dict_hash_fnv1a(key, size); item; hash <<= dict_hash_shift) {
        if (x__dict_key_equals(item, key, size)) {
            item->key.size = 0;
            self->length -= 1;
            return item->data;
        }
        item = item->child[hash >> dict_branch_select];
    }
    return NULL;
}

/**
 * @brief Find an item of a dict
 * @param self Pointer to a dict
 * @param key Pointer to the key data
 * @param size Size of the key data in bytes (optional)
 * @return Pointer to the item data, or `nullptr` if the key is not found
 * @note If `size == 0`, `key` is assumed to be a null-terminated string
 */
void *dict_find(const Dict *self, const void *key, long size) {
    DictItem *item;
    uint64_t hash;
    if (!size) {
        size = strlen(key) + 1;
    }
    item = self->begin;
    for (hash = x__dict_hash_fnv1a(key, size); item; hash <<= dict_hash_shift) {
        if (x__dict_key_equals(item, key, size)) {
            return item->data;
        }
        item = item->child[hash >> dict_branch_select];
    }
    return NULL;
}

/**
 * @brief Create a clone of a dict
 * @param self Pointer to a dict
 * @param arena Pointer to an arena allocator (optional)
 * @return Cloned dict instance
 * @note If no arena allocator is passed, the arena allocator of the dict is used
 */
Dict dict_clone(const Dict *self, Arena *arena) {
    DictItem *item;
    Dict dict = {0};
    dict.arena = arena ? arena : self->arena;
    dict.data = self->data;
    
    dict_foreach(item, self) {
       dict_insert(&dict, item->key.data, item->key.size, item->data);
    }
    return dict;
}

/**
 * @brief Retrieve an array of dict items
 * @param self Pointer to a dict
 * @param arena Pointer to an arena allocator (optional)
 * @return Pointer to an array of items
 * @note If no arena allocator is passed, the arena allocator of the dict is used
 */
DictItem *dict_items(const Dict *self, Arena *arena) {
    DictItem *item;
    DictItem *items;
    long index = 0;

    arena = arena ? arena : self->arena;
    items = arena_malloc(arena, self->length, sizeof(DictItem), sizeof(void *));
    
    dict_foreach(item, self) {
        items[index++] = *item;
    }
    return items;
}

#endif /* DICT_IMPLEMENTATION */
