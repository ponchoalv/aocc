#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct dict *Dict;

/* create a new empty dictionary */
Dict DictCreate(void);
void DictDestroy(Dict);
void DictInsert(Dict, const char *key, const char *value);
const char *DictSearch(Dict, const char *key);
void DictDelete(Dict, const char *key);
char **DictGetKeys(Dict, int *count);

struct elt {
    struct elt *next;
    char *key;
    char *value;
};

struct dict {
    int size; /* size of the pointer table */
    int n;    /* number of elements stored */
    struct elt **table;
};

#define INITIAL_SIZE (1024)
#define GROWTH_FACTOR (2)
#define MAX_LOAD_FACTOR (1)

/* dictionary initialization code used in both DictCreate and grow */
Dict internalDictCreate(int size) {
    Dict d;
    int i;

    d = malloc(sizeof(*d));

    assert(d != 0);

    d->size = size;
    d->n = 0;
    d->table = malloc(sizeof(struct elt *) * d->size);

    assert(d->table != 0);

    for (i = 0; i < d->size; i++)
        d->table[i] = 0;

    return d;
}

Dict DictCreate(void) { return internalDictCreate(INITIAL_SIZE); }

void DictDestroy(Dict d) {
    int i;
    struct elt *e;
    struct elt *next;

    for (i = 0; i < d->size; i++) {
        for (e = d->table[i]; e != 0; e = next) {
            next = e->next;

            free(e->key);
            free(e->value);
            free(e);
        }
    }

    free(d->table);
    free(d);
}

#define FNV_PRIME_64 ((1ULL << 40) + (1 << 8) + 0xb3)
#define FNV_OFFSET_BASIS_64 (14695981039346656037ULL)

uint64_t hash_function(const char *bytes) {
    uint64_t h = FNV_OFFSET_BASIS_64;

    for (size_t i = 0; bytes[i] != '\0'; i++) {
        h = h ^ bytes[i];
        h *= FNV_PRIME_64;
    }

    return h;
}

static void grow(Dict d) {
    Dict d2;          /* new dictionary we'll create */
    struct dict swap; /* temporary structure for brain transplant */
    int i;
    struct elt *e;

    d2 = internalDictCreate(d->size * GROWTH_FACTOR);

    for (i = 0; i < d->size; i++) {
        for (e = d->table[i]; e != 0; e = e->next) {
            /* note: this recopies everything */
            /* a more efficient implementation would
             * patch out the strdups inside DictInsert
             * to avoid this problem */
            DictInsert(d2, e->key, e->value);
        }
    }

    /* the hideous part */
    /* We'll swap the guts of d and d2 */
    /* then call DictDestroy on d2 */
    swap = *d;
    *d = *d2;
    *d2 = swap;

    DictDestroy(d2);
}

/* insert a new key-value pair into an existing dictionary */
void DictInsert(Dict d, const char *key, const char *value) {
    struct elt *e;
    unsigned long h;

    assert(key);
    assert(value);

    e = malloc(sizeof(*e));

    assert(e);

    e->key = strdup(key);
    e->value = strdup(value);

    h = hash_function(key) % d->size;

    e->next = d->table[h];
    d->table[h] = e;

    d->n++;

    /* grow table if there is not enough room */
    if (d->n >= d->size * MAX_LOAD_FACTOR) {
        grow(d);
    }
}

/* return the most recently inserted value associated with a key */
/* or 0 if no matching key is present */
const char *DictSearch(Dict d, const char *key) {
    struct elt *e;

    for (e = d->table[hash_function(key) % d->size]; e != 0; e = e->next) {
        if (!strcmp(e->key, key)) {
            /* got it */
            return e->value;
        }
    }

    return 0;
}

/* delete the most recently inserted record with the given key */
/* if there is no such record, has no effect */
void DictDelete(Dict d, const char *key) {
    struct elt **prev; /* what to change when elt is deleted */
    struct elt *e;     /* what to delete */

    for (prev = &(d->table[hash_function(key) % d->size]); *prev != 0;
         prev = &((*prev)->next)) {
        if (!strcmp((*prev)->key, key)) {
            /* got it */
            e = *prev;
            *prev = e->next;

            free(e->key);
            free(e->value);
            free(e);

            return;
        }
    }
}

/* return an array of all keys in the dictionary */
/* caller is responsible for freeing the returned array */
/* count is set to the number of keys returned */
char **DictGetKeys(Dict d, int *count) {
    char **keys;
    int i;
    int key_index = 0;
    struct elt *e;

    assert(d);
    assert(count);

    /* allocate array to hold all keys */
    keys = malloc(sizeof(char *) * d->n);
    assert(keys);

    /* iterate through all buckets */
    for (i = 0; i < d->size; i++) {
        /* iterate through all elements in each bucket's chain */
        for (e = d->table[i]; e != 0; e = e->next) {
            keys[key_index] = strdup(e->key);
            key_index++;
        }
    }

    *count = d->n;
    return keys;
}

int main() {
    Dict d;
    char buf[512];
    int i;

    d = DictCreate();

    DictInsert(d, "foo", "hello world");
    puts(DictSearch(d, "foo"));
    DictInsert(d, "foo", "hello world2");
    puts(DictSearch(d, "foo"));
    DictDelete(d, "foo");
    puts(DictSearch(d, "foo"));
    DictDelete(d, "foo");
    assert(DictSearch(d, "foo") == 0);
    DictDelete(d, "foo");

    for (i = 0; i < 10000; i++) {
        sprintf(buf, "%d", i);
        DictInsert(d, buf, buf);
    }

    int count;
    char **keys = DictGetKeys(d, &count);

    printf("count: %d\n", count);

    for (int i = 0; i < count; i++) {
        printf("%s, ", keys[i]);
        free(keys[i]);  // Free each key
    }
    free(keys);  // Free the array

    DictDestroy(d);

    return 0;
}
