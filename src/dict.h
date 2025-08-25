#include <stddef.h>
#include <stdbool.h>
#ifndef ARENA_H
#include "arena.h"
#endif

typedef struct Dict Dict;
typedef struct DictItem DictItem;
 
/* Data copy function */
typedef void *DictDataCopy(void *, const void *, long);

/* < Number of hash bits to shift out */
static const long dict_hash_shift = 2;

/* < Bit mask to select branch */
static const long dict_branch_select = 64 - dict_hash_shift;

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
    DictItem *child[1 << dict_hash_shift];
    DictItem *next;
};

/**
 * @brief Create a new dict
 * @param arena Pointer to an arena allocator
 * @param size Size of item data in bytes (optional)
 * @return New dict instance
 * @note If `size == 0`, the data pointers will be directly assigned rather than copied
 */
Dict dict_create(Arena *arena, long size) {
    Dict dict = {};
    dict.arena = arena;
    dict.data.size = size;
    dict.data.copy = arena_memcpy;
    return dict;
}

static uint64_t x__dict_hash_fnv1a(const char *key, long size) {
    const uint64_t basis = 0xcbf29ce484222325;
    const uint64_t prime = 0x00000100000001b3;
    uint64_t hash = basis;
    char const *byte;
    for (byte = key; byte < key + size; byte++) {
        hash ^= *byte;
        hash *= prime;
    }
    return hash;
}

static bool x__dict_key_equals(const DictItem *item, const void *key, long size) {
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
    if (!size) {
        size = strlen(key) + 1;
    }
    DictItem **item = &self->begin;
    uint64_t hash;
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
    if (!size) {
        size = strlen(key) + 1;
    }
    DictItem *item;
    item = self->begin;
    uint64_t hash;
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
    if (!size) {
        size = strlen(key) + 1;
    }
    DictItem *item = self->begin;
    uint64_t hash;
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
    Dict dict = {};
    dict.arena = arena ? arena : self->arena;
    dict.data = self->data;
    
    DictItem *item;
    for (item = self->begin; item; item = item->next) {
        if (item->key.size) {
            dict_insert(&dict, item->key.data, item->key.size, item->data);
        }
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
    arena = arena ? arena : self->arena;
    DictItem *items = arena_malloc(arena, self->length, sizeof(DictItem), sizeof(void *));
    long index = 0;
    
    DictItem *item;
    for (item = self->begin; item; item = item->next) {
        if (item->key.size) {
            items[index++] = *item;
        }
    }
    return items;
}
