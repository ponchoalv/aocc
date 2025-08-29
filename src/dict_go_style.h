#ifndef DICT_GO_STYLE_H_
#define DICT_GO_STYLE_H_

/*
 * dict_go_style.h - Go-style hash table implementation
 * 
 * A bucket-based hash table similar to Go's map implementation.
 * Uses bucket chaining with fixed-size buckets for better cache performance.
 *
 * ===========================================================================
 * QUICK START
 * ===========================================================================
 *
 * In *one* C file, do this:
 *   #define DICT_GO_IMPLEMENTATION
 *   #include "dict_go_style.h"
 *
 * In other files, just:
 *   #include "dict_go_style.h"
 *
 * ===========================================================================
 * BASIC USAGE EXAMPLE
 * ===========================================================================
 *
 *   #define DICT_GO_IMPLEMENTATION
 *   #include "dict_go_style.h"
 *   
 *   Arena arena = {0};
 *   
 *   // Create dictionary for integer values
 *   GoDict numbers = godict_create(&arena, sizeof(int));
 *   
 *   // Insert key-value pairs
 *   godict_insert(&numbers, "one", 0, &(int){1});
 *   godict_insert(&numbers, "two", 0, &(int){2});
 *   
 *   // Find values
 *   int *value = godict_find(&numbers, "one", 0);
 *   if (value) printf("Found: %d\n", *value);
 *   
 *   // Remove items
 *   int *removed = godict_remove(&numbers, "two", 0);
 *   if (removed) printf("Removed: %d\n", *removed);
 *
 * ===========================================================================
 * CONFIGURATION OPTIONS
 * ===========================================================================
 *
 * Before including this file, you can define:
 *
 * #define GODICT_BUCKET_SIZE 8     // Items per bucket (default: 8)
 * #define GODICT_LOAD_FACTOR 6.5   // Max load factor before growth
 * #define GODICT_INITIAL_BUCKETS 4 // Initial bucket count
 *
 * ===========================================================================
 * PERFORMANCE CHARACTERISTICS
 * ===========================================================================
 *
 * Time Complexity:
 *   - Insert: O(1) average, O(n) worst case
 *   - Find:   O(1) average, O(n) worst case  
 *   - Remove: O(1) average, O(n) worst case
 *
 * Memory Usage:
 *   - More cache-friendly than tree-based approach
 *   - Better memory locality
 *   - Lower overhead per item
 */

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#ifndef ARENA_H
#include "arena.h"
#endif

/* Configuration */
#ifndef GODICT_BUCKET_SIZE
#define GODICT_BUCKET_SIZE 8
#endif

#ifndef GODICT_LOAD_FACTOR
#define GODICT_LOAD_FACTOR 6.5
#endif

#ifndef GODICT_INITIAL_BUCKETS
#define GODICT_INITIAL_BUCKETS 4
#endif

#ifndef GODICT_FNV_OFFSET_BASIS
#define GODICT_FNV_OFFSET_BASIS 0xcbf29ce484222325ULL
#endif

#ifndef GODICT_FNV_PRIME
#define GODICT_FNV_PRIME 0x00000100000001b3ULL
#endif

typedef struct GoDict GoDict;
typedef struct GoDictBucket GoDictBucket;
typedef struct GoDictItem GoDictItem;
typedef struct GoDictIter GoDictIter;

/**
 * @brief Represents a single key-value pair (for iteration)
 */
struct GoDictItem {
    struct {
        void *data;
        long size;
    } key;
    void *data;
};

/**
 * @brief Iterator state for Go-style dict traversal
 *
 * Use with godict_iter_init/godict_iter_next or the godict_foreach macros below.
 */
struct GoDictIter {
    const GoDict *dict;            /* target dict */
    long bucket_idx;               /* current bucket index (starts at -1) */
    const GoDictBucket *bucket;    /* current bucket in chain */
    int slot;                      /* current slot in bucket [0..GODICT_BUCKET_SIZE) */
};

/* ---------------------------------------------------------------------------
 * Iteration helpers (C89-friendly)
 * ---------------------------------------------------------------------------
 * Iterate non-empty items without allocating an array. Yields a GoDictItem view
 * (key.data/key.size/value pointer) per iteration.
 *
 * Options:
 *  - C99 and later:
 *      godict_foreach(it, &dict) {  // use it.key.data, it.key.size, it.data }
 *    'it' is declared implicitly as GoDictItem inside the loop.
 *
 *  - Strict C89:
 *      GoDictIter iter; GoDictItem it;
 *      godict_foreach_with(iter, it, &dict) {  // use it }
 *    Or predeclare: GoDictIter __godict_it; GoDictItem it; then use godict_foreach(it, &dict).
 *
 * Notes:
 *  - Skips empty slots (tophash == 0).
 *  - Do not mutate the table structure while iterating.
 * */

/* Initialize an iterator */
static void godict_iter_init(GoDictIter *it, const GoDict *dict) {
    it->dict = dict;
    it->bucket_idx = -1;
    it->bucket = (const GoDictBucket *)0;
    it->slot = GODICT_BUCKET_SIZE; /* force advance on first call */
}

/* Advance iterator; returns 1 if an item is produced in 'out', 0 when done */
static int godict_iter_next(GoDictIter *it, GoDictItem *out) {
    if (!it || !out || !it->dict) return 0;
    for (;;) {
        /* Consume current bucket slots */
        if (it->bucket && it->slot < GODICT_BUCKET_SIZE) {
            int s = it->slot++;
            if (it->bucket->tophash[s] != 0) {
                out->key.data = it->bucket->keys[s];
                out->key.size = it->bucket->key_sizes[s];
                out->data = it->bucket->values[s];
                return 1;
            }
            continue;
        }

        /* Move to next bucket in overflow chain */
        if (it->bucket && it->slot >= GODICT_BUCKET_SIZE) {
            it->bucket = it->bucket->overflow;
            it->slot = 0;
            if (it->bucket) continue; /* process the next overflow bucket */
        }

        /* Advance to next main bucket */
        it->bucket_idx++;
        if (it->bucket_idx >= it->dict->bucket_count) {
            return 0; /* done */
        }
        it->bucket = &it->dict->buckets[it->bucket_idx];
        it->slot = 0;
    }
}

/* C89+ compatible: user-provided iterator variable and item variable */
#define godict_foreach_with(iter, var, dictptr) \
    for (godict_iter_init(&(iter), (dictptr)); godict_iter_next(&(iter), &(var)); )

/* C99 convenience: implicit iterator; C89 requires predeclared variables (see below) */
#if defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)
#define godict_foreach(var, dictptr) \
    for (GoDictIter __godict_it, *__godict_p = (godict_iter_init(&__godict_it, (dictptr)), &__godict_it); \
         __godict_p; __godict_p = 0) \
        for (GoDictItem var; godict_iter_next(__godict_p, &(var)); )
#else
/* C89 fallback: requires `GoDictIter __godict_it; GoDictItem var;` be declared before use */
#define godict_foreach(var, dictptr) \
    for (godict_iter_init(&__godict_it, (dictptr)); godict_iter_next(&__godict_it, &(var)); )
#endif

/**
 * @brief A bucket containing up to GODICT_BUCKET_SIZE items
 */
struct GoDictBucket {
    uint8_t tophash[GODICT_BUCKET_SIZE];  /* Top 8 bits of hash for quick comparison */
    void *keys[GODICT_BUCKET_SIZE];       /* Pointers to key data */
    long key_sizes[GODICT_BUCKET_SIZE];   /* Sizes of each key */
    void *values[GODICT_BUCKET_SIZE];     /* Pointers to value data */
    GoDictBucket *overflow;               /* Overflow bucket if needed */
};

/**
 * @brief Go-style hash table
 */
struct GoDict {
    Arena *arena;
    long data_size;                       /* Size of value data (0 for pointers) */
    long count;                           /* Number of items */
    long bucket_count;                    /* Number of buckets (2^B) */
    uint8_t B;                           /* log2 of bucket count */
    uint32_t hash_seed;                  /* Random seed for hash function */
    GoDictBucket *buckets;               /* Array of buckets */
    
    /* Growth management */
    GoDictBucket *old_buckets;           /* Previous buckets during growth */
    long nevacuate;                      /* Evacuation progress */
    bool growing;                        /* True if in growth phase */
};

/* Public API functions */
GoDict godict_create(Arena *arena, long value_size);
void *godict_insert(GoDict *self, const void *key, long key_size, void *value);
void *godict_remove(GoDict *self, const void *key, long key_size);
void *godict_find(const GoDict *self, const void *key, long key_size);
void godict_clear(GoDict *self);
long godict_size(const GoDict *self);
GoDictItem *godict_items(const GoDict *self, Arena *arena);

#endif /* DICT_GO_STYLE_H_ */

#ifdef DICT_GO_IMPLEMENTATION

/* Hash function (FNV-1a) */
static uint64_t x__godict_hash_fnv1a(const void *key, long size, uint32_t seed) {
    uint64_t hash = GODICT_FNV_OFFSET_BASIS ^ seed;
    const uint8_t *bytes = (const uint8_t *)key;
    long i;
    
    for (i = 0; i < size; i++) {
        hash ^= bytes[i];
        hash *= GODICT_FNV_PRIME;
    }
    return hash;
}

/* Get top 8 bits of hash for tophash array */
static uint8_t x__godict_tophash(uint64_t hash) {
    uint8_t top = (uint8_t)(hash >> 56);
    /* Avoid 0 and 1 which are reserved for empty and evacuated */
    return top < 2 ? top + 2 : top;
}

/* Check if two keys are equal */
static bool x__godict_keys_equal(const void *key1, long size1, const void *key2, long size2) {
    return size1 == size2 && (size1 == 0 || memcmp(key1, key2, size1) == 0);
}

/* Get bucket index from hash */
static long x__godict_bucket_index(uint64_t hash, uint8_t B) {
    return hash & ((1UL << B) - 1);
}

/* Initialize a new bucket */
static void x__godict_bucket_init(GoDictBucket *bucket) {
    memset(bucket->tophash, 0, sizeof(bucket->tophash));
    memset(bucket->keys, 0, sizeof(bucket->keys));
    memset(bucket->key_sizes, 0, sizeof(bucket->key_sizes));
    memset(bucket->values, 0, sizeof(bucket->values));
    bucket->overflow = NULL;
}

/* Grow the hash table */
static void x__godict_grow(GoDict *self) {
    if (self->growing) return;
    
    /* Save old buckets */
    self->old_buckets = self->buckets;
    self->growing = true;
    self->nevacuate = 0;
    
    /* Create new bucket array with double the size */
    self->B++;
    self->bucket_count = 1UL << self->B;
    self->buckets = arena_calloc(self->arena, self->bucket_count, sizeof(GoDictBucket), sizeof(void *));
    
    {
        long i;
        for (i = 0; i < self->bucket_count; i++) {
            x__godict_bucket_init(&self->buckets[i]);
        }
    }
}

/* Evacuate items from old buckets during growth */
static void x__godict_evacuate(GoDict *self) {
    long old_bucket_count;
    long evacuate_count;
    long i;
    
    if (!self->growing) return;
    
    /* Evacuate a few buckets at a time */
    old_bucket_count = 1UL << (self->B - 1);
    evacuate_count = (old_bucket_count < 10) ? old_bucket_count : 10;
    
    for (i = 0; i < evacuate_count && self->nevacuate < old_bucket_count; i++) {
        GoDictBucket *old_bucket = &self->old_buckets[self->nevacuate];
        int slot;
        
        /* Move all items from this bucket to new buckets */
        for (slot = 0; slot < GODICT_BUCKET_SIZE; slot++) {
            if (old_bucket->tophash[slot] == 0) continue;
            
            void *key = old_bucket->keys[slot];
            long key_size = old_bucket->key_sizes[slot];
            void *value = old_bucket->values[slot];
            
            /* Rehash and place in new bucket */
            uint64_t hash = x__godict_hash_fnv1a(key, key_size, self->hash_seed);
            long new_bucket_idx = x__godict_bucket_index(hash, self->B);
            uint8_t tophash = x__godict_tophash(hash);
            GoDictBucket *new_bucket = &self->buckets[new_bucket_idx];
            int new_slot;
            
            /* Find empty slot in new bucket */
            while (new_bucket) {
                for (new_slot = 0; new_slot < GODICT_BUCKET_SIZE; new_slot++) {
                    if (new_bucket->tophash[new_slot] == 0) {
                        new_bucket->tophash[new_slot] = tophash;
                        new_bucket->keys[new_slot] = key;
                        new_bucket->key_sizes[new_slot] = key_size;
                        new_bucket->values[new_slot] = value;
                        goto next_item;
                    }
                }
                
                /* Need overflow bucket */
                if (!new_bucket->overflow) {
                    new_bucket->overflow = arena_calloc(self->arena, 1, sizeof(GoDictBucket), sizeof(void *));
                    x__godict_bucket_init(new_bucket->overflow);
                }
                new_bucket = new_bucket->overflow;
            }
            
            next_item:;
        }
        
        /* Handle overflow buckets */
        GoDictBucket *overflow = old_bucket->overflow;
        while (overflow) {
            int slot;
            for (slot = 0; slot < GODICT_BUCKET_SIZE; slot++) {
                if (overflow->tophash[slot] == 0) continue;
                
                void *key = overflow->keys[slot];
                long key_size = overflow->key_sizes[slot];
                void *value = overflow->values[slot];
                
                uint64_t hash = x__godict_hash_fnv1a(key, key_size, self->hash_seed);
                long new_bucket_idx = x__godict_bucket_index(hash, self->B);
                uint8_t tophash = x__godict_tophash(hash);
                GoDictBucket *new_bucket = &self->buckets[new_bucket_idx];
                int new_slot;
                
                while (new_bucket) {
                    for (new_slot = 0; new_slot < GODICT_BUCKET_SIZE; new_slot++) {
                        if (new_bucket->tophash[new_slot] == 0) {
                            new_bucket->tophash[new_slot] = tophash;
                            new_bucket->keys[new_slot] = key;
                            new_bucket->key_sizes[new_slot] = key_size;
                            new_bucket->values[new_slot] = value;
                            goto next_overflow_item;
                        }
                    }
                    
                    if (!new_bucket->overflow) {
                        new_bucket->overflow = arena_calloc(self->arena, 1, sizeof(GoDictBucket), sizeof(void *));
                        x__godict_bucket_init(new_bucket->overflow);
                    }
                    new_bucket = new_bucket->overflow;
                }
                
                next_overflow_item:;
            }
            overflow = overflow->overflow;
        }
        
        self->nevacuate++;
    }
    
    /* Check if evacuation is complete */
    if (self->nevacuate >= old_bucket_count) {
        self->growing = false;
        self->old_buckets = NULL;
    }
}

/**
 * @brief Create a new Go-style dictionary
 */
GoDict godict_create(Arena *arena, long value_size) {
    GoDict dict = {0};
    long i;
    
    dict.arena = arena;
    dict.data_size = value_size;
    dict.count = 0;
    dict.bucket_count = GODICT_INITIAL_BUCKETS;
    dict.B = 2; /* log2(4) = 2 */
    dict.hash_seed = 0x9e3779b9; /* Simple fixed seed */
    dict.growing = false;
    
    dict.buckets = arena_calloc(arena, dict.bucket_count, sizeof(GoDictBucket), sizeof(void *));
    for (i = 0; i < dict.bucket_count; i++) {
        x__godict_bucket_init(&dict.buckets[i]);
    }
    
    return dict;
}

/**
 * @brief Find an item in the dictionary
 */
void *godict_find(const GoDict *self, const void *key, long key_size) {
    uint64_t hash;
    long bucket_idx;
    uint8_t tophash;
    GoDictBucket *bucket;
    int i;
    
    if (!key_size) {
        key_size = strlen((const char *)key) + 1;
    }
    
    hash = x__godict_hash_fnv1a(key, key_size, self->hash_seed);
    bucket_idx = x__godict_bucket_index(hash, self->B);
    tophash = x__godict_tophash(hash);
    
    bucket = &self->buckets[bucket_idx];
    
    /* Search through bucket chain */
    while (bucket) {
        for (i = 0; i < GODICT_BUCKET_SIZE; i++) {
            if (bucket->tophash[i] == tophash) {
                if (x__godict_keys_equal(key, key_size, bucket->keys[i], bucket->key_sizes[i])) {
                    return bucket->values[i];
                }
            }
        }
        bucket = bucket->overflow;
    }
    
    /* Also check old buckets if growing */
    if (self->growing && bucket_idx < self->nevacuate) {
        long old_bucket_count = 1UL << (self->B - 1);
        if (bucket_idx < old_bucket_count) {
            int i;
            bucket = &self->old_buckets[bucket_idx];
            
            while (bucket) {
                for (i = 0; i < GODICT_BUCKET_SIZE; i++) {
                    if (bucket->tophash[i] == tophash) {
                        if (x__godict_keys_equal(key, key_size, bucket->keys[i], bucket->key_sizes[i])) {
                            return bucket->values[i];
                        }
                    }
                }
                bucket = bucket->overflow;
            }
        }
    }
    
    return NULL;
}

/**
 * @brief Insert an item into the dictionary
 */
void *godict_insert(GoDict *self, const void *key, long key_size, void *value) {
    uint64_t hash;
    long bucket_idx;
    uint8_t tophash;
    GoDictBucket *bucket;
    GoDictBucket *search_bucket;
    int i;
    
    if (!key_size) {
        key_size = strlen((const char *)key) + 1;
    }
    
    /* Check if we need to grow */
    if ((double)self->count >= GODICT_LOAD_FACTOR * self->bucket_count) {
        x__godict_grow(self);
    }
    
    /* Evacuate some buckets if growing */
    if (self->growing) {
        x__godict_evacuate(self);
    }
    
    hash = x__godict_hash_fnv1a(key, key_size, self->hash_seed);
    bucket_idx = x__godict_bucket_index(hash, self->B);
    tophash = x__godict_tophash(hash);
    
    bucket = &self->buckets[bucket_idx];
    
    /* First, check if key already exists */
    search_bucket = bucket;
    while (search_bucket) {
        for (i = 0; i < GODICT_BUCKET_SIZE; i++) {
            if (search_bucket->tophash[i] == tophash) {
                if (x__godict_keys_equal(key, key_size, search_bucket->keys[i], search_bucket->key_sizes[i])) {
                    return search_bucket->values[i]; /* Key exists */
                }
            }
        }
        search_bucket = search_bucket->overflow;
    }
    
    /* Find empty slot */
    while (bucket) {
        for (i = 0; i < GODICT_BUCKET_SIZE; i++) {
            if (bucket->tophash[i] == 0) {
                /* Store key */
                bucket->keys[i] = arena_memdup(self->arena, key, 1, key_size, sizeof(void *));
                bucket->key_sizes[i] = key_size;
                bucket->tophash[i] = tophash;
                
                /* Store value */
                if (value && self->data_size > 0) {
                    bucket->values[i] = arena_malloc(self->arena, 1, self->data_size, sizeof(void *));
                    memcpy(bucket->values[i], value, self->data_size);
                } else {
                    bucket->values[i] = value;
                }
                
                self->count++;
                return NULL; /* New key */
            }
        }
        
        /* Need overflow bucket */
        if (!bucket->overflow) {
            bucket->overflow = arena_calloc(self->arena, 1, sizeof(GoDictBucket), sizeof(void *));
            x__godict_bucket_init(bucket->overflow);
        }
        bucket = bucket->overflow;
    }
    
    return NULL; /* Should not reach here */
}

/**
 * @brief Remove an item from the dictionary
 */
void *godict_remove(GoDict *self, const void *key, long key_size) {
    uint64_t hash;
    long bucket_idx;
    uint8_t tophash;
    GoDictBucket *bucket;
    int i;
    
    if (!key_size) {
        key_size = strlen((const char *)key) + 1;
    }
    
    hash = x__godict_hash_fnv1a(key, key_size, self->hash_seed);
    bucket_idx = x__godict_bucket_index(hash, self->B);
    tophash = x__godict_tophash(hash);
    
    bucket = &self->buckets[bucket_idx];
    
    /* Search through bucket chain */
    while (bucket) {
        for (i = 0; i < GODICT_BUCKET_SIZE; i++) {
            if (bucket->tophash[i] == tophash) {
                if (x__godict_keys_equal(key, key_size, bucket->keys[i], bucket->key_sizes[i])) {
                    void *value = bucket->values[i];
                    
                    /* Mark as empty */
                    bucket->tophash[i] = 0;
                    bucket->keys[i] = NULL;
                    bucket->key_sizes[i] = 0;
                    bucket->values[i] = NULL;
                    
                    self->count--;
                    return value;
                }
            }
        }
        bucket = bucket->overflow;
    }
    
    return NULL;
}

/**
 * @brief Clear all items from the dictionary
 */
void godict_clear(GoDict *self) {
    long i;
    /* Reset all buckets */
    for (i = 0; i < self->bucket_count; i++) {
        x__godict_bucket_init(&self->buckets[i]);
    }
    self->count = 0;
    self->growing = false;
    self->old_buckets = NULL;
}

/**
 * @brief Get the number of items in the dictionary
 */
long godict_size(const GoDict *self) {
    return self->count;
}

/**
 * @brief Retrieve an array of dictionary items
 * @param self Pointer to a dictionary
 * @param arena Pointer to an arena allocator (optional)
 * @return Pointer to an array of items
 * @note If no arena allocator is passed, the arena allocator of the dict is used
 */
GoDictItem *godict_items(const GoDict *self, Arena *arena) {
    GoDictItem *items;
    long index = 0;
    long bucket_idx;
    
    arena = arena ? arena : self->arena;
    items = arena_malloc(arena, self->count, sizeof(GoDictItem), sizeof(void *));
    
    /* Iterate through all buckets */
    for (bucket_idx = 0; bucket_idx < self->bucket_count; bucket_idx++) {
        GoDictBucket *bucket = &self->buckets[bucket_idx];
        
        /* Search through bucket chain */
        while (bucket) {
            int slot;
            for (slot = 0; slot < GODICT_BUCKET_SIZE; slot++) {
                if (bucket->tophash[slot] != 0) { /* Non-empty slot */
                    items[index].key.data = bucket->keys[slot];
                    items[index].key.size = bucket->key_sizes[slot];
                    items[index].data = bucket->values[slot];
                    index++;
                }
            }
            bucket = bucket->overflow;
        }
    }
    
    return items;
}

#endif /* DICT_GO_IMPLEMENTATION */
