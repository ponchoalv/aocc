#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef _DICT_GENERIC_H_
#define _DICT_GENERIC_H_
typedef struct dict *Dict;

/* Set dict[key] = value. */
/* Both key and value are copied internally. */
/* If data is the null pointer, remove dict[key]. */
void dictSet(Dict d, const void *key, const void *value);

/* Return dict[key], or null if dict[key] has not been set. */
const void *dictGet(Dict d, const void *key);

void dictDestroy(Dict d);

/* Provides operations for working with keys or values */
struct dictContentsOperations {
    /* hash function */
    size_t (*hash)(const void *datum, void *arg);

    /* returns nonzero if *datum1 == *datum2 */
    int (*equal)(const void *datum1, const void *datum2, void *arg);

    /* make a copy of datum that will survive changes to original */
    void *(*copy)(const void *datum, void *arg);

    /* free a copy */
    void (*remove)(void *datum, void *arg);

    /* extra argument, to allow further specialization */
    void *arg;
};

/* create a new dictionary with given key and value operations */
/* Note: valueOps.hash and valueOps.equal are not used. */
Dict dictCreate(struct dictContentsOperations keyOps,
                struct dictContentsOperations valueOps);

void dictDelete(Dict, const void *key);

#endif /*  _DICT_GENERIC_H_ */

#ifdef DICT_GENERIC_IMPLEMENTATION
#ifndef AOC_H_
#include "aoc.h"
#endif /* _AOC_H_ */

struct dictElt {
    unsigned long hash; /* full hash of key */
    void *key;
    void *value;
    struct dictElt *next;
};

struct dict {
    int tableSize;          /* number of slots in table */
    int numElements;        /* number of elements */
    struct dictElt **table; /* linked list heads */
    /* these save arguments passed at creation */
    struct dictContentsOperations keyOps;
    struct dictContentsOperations valueOps;
};

#define INITIAL_TABLESIZE (2000)
#define TABLESIZE_MULTIPLIER (2)
#define TABLE_GROW_DENSITY (1)

Dict dictCreate(struct dictContentsOperations keyOps,
                struct dictContentsOperations valueOps) {
    Dict d;
    int i;

    d = malloc(sizeof(*d));
    if (d == 0)
        return 0;

    d->tableSize = INITIAL_TABLESIZE;
    d->numElements = 0;
    d->keyOps = keyOps;
    d->valueOps = valueOps;
    d->table = malloc(sizeof(*(d->table)) * d->tableSize);
    if (d->table == 0) {
        free(d);
        return 0;
    }

    for (i = 0; i < d->tableSize; i++)
        d->table[i] = 0;

    return d;
}

void dictDestroy(Dict d) {
    int i;
    struct dictElt *e;
    struct dictElt *next;

    for (i = 0; i < d->tableSize; i++) {
        for (e = d->table[i]; e != 0; e = next) {
            next = e->next;
            d->keyOps.remove(e->key, d->keyOps.arg);
            d->valueOps.remove(e->value, d->valueOps.arg);
            free(e);
        }
    }
    free(d->table);
    free(d);
}

void dictDelete(Dict d, const void *key) {
    unsigned long h;
    int i;
    struct dictElt *e;
    struct dictElt **prev;

    h = d->keyOps.hash(key, d->keyOps.arg);
    i = h % d->tableSize;
    for (prev = &(d->table[i]); *prev != 0; prev = &((*prev)->next)) {
        if ((*prev)->hash == h && d->keyOps.equal(key, (*prev)->key, d->keyOps.arg)) {
            /* found it */
            e = *prev;
            *prev = e->next;
            d->keyOps.remove(e->key, d->keyOps.arg);
            d->valueOps.remove(e->value, d->valueOps.arg);
            return;
        }
    }
}

/* return pointer to element with given key, if any */
static struct dictElt *dictFetch(Dict d, const void *key) {
    unsigned long h;
    int i;
    struct dictElt *e;

    h = d->keyOps.hash(key, d->keyOps.arg);
    i = h % d->tableSize;
    for (e = d->table[i]; e != 0; e = e->next) {
        if (e->hash == h && d->keyOps.equal(key, e->key, d->keyOps.arg)) {
            /* found it */
            return e;
        }
    }
    /* didn't find it */
    return 0;
}

/* increase the size of the dictionary, rehashing all table elements */
static void dictGrow(Dict d) {
    struct dictElt **old_table;
    int old_size;
    int i;
    struct dictElt *e;
    struct dictElt *next;
    int new_pos;

    /* save old table */
    old_table = d->table;
    old_size = d->tableSize;

    /* make new table */
    d->tableSize *= TABLESIZE_MULTIPLIER;
    d->table = malloc(sizeof(*(d->table)) * d->tableSize);
    if (d->table == 0) {
        /* put the old one back */
        d->table = old_table;
        d->tableSize = old_size;
        return;
    }
    /* else */
    /* clear new table */
    for (i = 0; i < d->tableSize; i++)
        d->table[i] = 0;

    /* move all elements of old table to new table */
    for (i = 0; i < old_size; i++) {
        for (e = old_table[i]; e != 0; e = next) {
            next = e->next;
            /* find the position in the new table */
            new_pos = e->hash % d->tableSize;
            e->next = d->table[new_pos];
            d->table[new_pos] = e;
        }
    }

    /* don't need this any more */
    free(old_table);
}

void dictSet(Dict d, const void *key, const void *value) {
    int tablePosition;
    struct dictElt *e;

    e = dictFetch(d, key);
    if (e != 0) {

        d->valueOps.remove(e->value, d->valueOps.arg);
        e->value = value ? d->valueOps.copy(value, d->valueOps.arg) : 0;
    } else {
        /* create new element */
        e = malloc(sizeof(*e));
        if (e == 0)
            abort();

        e->hash = d->keyOps.hash(key, d->keyOps.arg);
        e->key = d->keyOps.copy(key, d->keyOps.arg);
        e->value = value ? d->valueOps.copy(value, d->valueOps.arg) : 0;

        /* link it in */
        tablePosition = e->hash % d->tableSize;
        e->next = d->table[tablePosition];
        d->table[tablePosition] = e;

        d->numElements++;

        if (d->numElements > d->tableSize * TABLE_GROW_DENSITY) {
            /* grow and rehash */
            dictGrow(d);
        }
    }
}

const void *dictGet(Dict d, const void *key) {
    struct dictElt *e;

    e = dictFetch(d, key);
    if (e != 0) {
        return e->value;
    } else {
        return 0;
    }
}

/* size_t functions */
/* We assume that int can be cast to void * and back without damage */
static size_t dictSizeTHash(const void *x, void *arg) { return (size_t) x; }
static int dictSizeTEqual(const void *x, const void *y, void *arg)
{
    return ((size_t) x) == ((size_t) y);
}
static void *dictSizeTCopy(const void *x, void *arg) { return (void *) x; }
static void dictSizeTRemove(void *x, void *arg) { x = NULL; }

struct dictContentsOperations DictSizeTOps = {
    dictSizeTHash,
    dictSizeTEqual,
    dictSizeTCopy,
    dictSizeTRemove,
    0
};

/* Vec2 functions */
/* We assume that int can be cast to void * and back without damage */
static size_t dictVec2Hash(const void *x, void *arg) { return (((AOC_Vec2*)x)->r + ((AOC_Vec2*)x)->c) * 31; }
static int dictVec2Equal(const void *x, const void *y, void *arg)
{
    return (((AOC_Vec2*)x)->r == ((AOC_Vec2*)y)->r) && (((AOC_Vec2*)x)->c == ((AOC_Vec2 *)y)->c);
}
static void *dictVec2Copy(const void *x, void *arg) { return (void *) x; }
static void dictVec2Remove(void *x, void *arg) { x = NULL; }

struct dictContentsOperations DictVec2Ops = {
    dictVec2Hash,
    dictVec2Equal,
    dictVec2Copy,
    dictVec2Remove,
    0
};

#endif
