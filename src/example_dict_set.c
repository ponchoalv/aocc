/*
 * example_dict_set.c - Comprehensive examples for dict.h and set.h libraries
 * 
 * This file demonstrates various usage patterns and features of both libraries.
 * Compile with: clang -std=c89 -o example example_dict_set.c
 */

#define DICT_IMPLEMENTATION
#define SET_IMPLEMENTATION
#define ARENA_IMPLEMENTATION
#include "arena.h"
#include "dict.h"
#include "set.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

/* Example 1: Basic Dictionary Usage */
static void example_basic_dict(void) {
    long i;
    int alice_age_val = 25, bob_age_val = 30, charlie_age_val = 35;
    int *alice_age, *existing, *removed;
    DictItem *items;
    
    printf("=== Basic Dictionary Example ===\n");
    
    Arena arena = arena_create(8192);
    
    /* Create dictionary for storing integers */
    Dict ages = dict_create(&arena, sizeof(int));
    
    /* Insert some data */
    dict_insert(&ages, "Alice", 0, &alice_age_val);
    dict_insert(&ages, "Bob", 0, &bob_age_val);
    dict_insert(&ages, "Charlie", 0, &charlie_age_val);
    
    printf("Dictionary contains %ld people\n", ages.length);
    
    /* Find values */
    alice_age = dict_find(&ages, "Alice", 0);
    if (alice_age) {
        printf("Alice is %d years old\n", *alice_age);
    }
    
    /* Try to insert duplicate */
    existing = dict_insert(&ages, "Alice", 0, &(int){26});
    if (existing) {
        printf("Alice already exists with age %d\n", *existing);
    }
    
    /* Remove an entry */
    removed = dict_remove(&ages, "Bob", 0);
    if (removed) {
        printf("Removed Bob (age %d)\n", *removed);
        printf("Dictionary now contains %ld people\n", ages.length);
    }
    
    /* Iterate over all items */
    printf("Remaining people:\n");
    items = dict_items(&ages, &arena);
    for (i = 0; i < ages.length; i++) {
        printf("  %s: %d years old\n", 
               (char*)items[i].key.data, *(int*)items[i].data);
    }
    
    arena_destroy(&arena);
    printf("\n");
}

/* Example 2: Basic Set Usage */
static void example_basic_set(void) {
    long i;
    SetItem *items;
    
    printf("=== Basic Set Example ===\n");
    
    Arena arena = arena_create(8192);
    
    /* Create a set of strings */
    Set fruits = set_create(&arena);
    
    /* Insert some items */
    printf("Adding fruits...\n");
    if (set_insert(&fruits, "apple", 0)) printf("  Added apple\n");
    if (set_insert(&fruits, "banana", 0)) printf("  Added banana\n");
    if (set_insert(&fruits, "orange", 0)) printf("  Added orange\n");
    if (!set_insert(&fruits, "apple", 0)) printf("  Apple already exists\n");
    
    printf("Set contains %ld unique fruits\n", fruits.length);
    
    /* Test membership */
    if (set_find(&fruits, "banana", 0)) {
        printf("Banana is in the set\n");
    }
    if (!set_find(&fruits, "grape", 0)) {
        printf("Grape is not in the set\n");
    }
    
    /* Remove an item */
    if (set_remove(&fruits, "banana", 0)) {
        printf("Removed banana\n");
        printf("Set now contains %ld fruits\n", fruits.length);
    }
    
    /* List all items */
    printf("Remaining fruits:\n");
    items = set_items(&fruits, &arena);
    for (i = 0; i < fruits.length; i++) {
        printf("  %s\n", (char*)items[i].key.data);
    }
    
    arena_destroy(&arena);
    printf("\n");
}

/* Example 3: Set Operations */
static void example_set_operations(void) {
    long i;
    Set setA, setB, union_set, intersect, diff_a_b, sym_diff, small;
    SetItem *items;
    
    printf("=== Set Operations Example ===\n");
    
    Arena arena = arena_create(16384);
    
    /* Create two sets */
    setA = set_create(&arena);
    setB = set_create(&arena);
    
    /* Populate setA: {1, 2, 3, 4} */
    set_insert(&setA, "1", 0);
    set_insert(&setA, "2", 0);
    set_insert(&setA, "3", 0);
    set_insert(&setA, "4", 0);
    
    /* Populate setB: {3, 4, 5, 6} */
    set_insert(&setB, "3", 0);
    set_insert(&setB, "4", 0);
    set_insert(&setB, "5", 0);
    set_insert(&setB, "6", 0);
    
    printf("Set A: {1, 2, 3, 4}\n");
    printf("Set B: {3, 4, 5, 6}\n\n");
    
    /* Union: {1, 2, 3, 4, 5, 6} */
    union_set = set_union(&setA, &setB, &arena);
    printf("Union (%ld items): ", union_set.length);
    items = set_items(&union_set, &arena);
    for (i = 0; i < union_set.length; i++) {
        printf("%s ", (char*)items[i].key.data);
    }
    printf("\n");
    
    /* Intersection: {3, 4} */
    intersect = set_intersection(&setA, &setB, &arena);
    printf("Intersection (%ld items): ", intersect.length);
    items = set_items(&intersect, &arena);
    for (i = 0; i < intersect.length; i++) {
        printf("%s ", (char*)items[i].key.data);
    }
    printf("\n");
    
    /* Difference A - B: {1, 2} */
    diff_a_b = set_difference(&setA, &setB, &arena);
    printf("A - B (%ld items): ", diff_a_b.length);
    items = set_items(&diff_a_b, &arena);
    for (i = 0; i < diff_a_b.length; i++) {
        printf("%s ", (char*)items[i].key.data);
    }
    printf("\n");
    
    /* Symmetric difference: {1, 2, 5, 6} */
    sym_diff = set_symmetric_difference(&setA, &setB, &arena);
    printf("Symmetric difference (%ld items): ", sym_diff.length);
    items = set_items(&sym_diff, &arena);
    for (i = 0; i < sym_diff.length; i++) {
        printf("%s ", (char*)items[i].key.data);
    }
    printf("\n");
    
    /* Subset testing */
    small = set_create(&arena);
    set_insert(&small, "3", 0);
    set_insert(&small, "4", 0);
    
    if (set_is_subset(&small, &setA)) {
        printf("{3, 4} is a subset of A\n");
    }
    if (set_is_superset(&setA, &small)) {
        printf("A is a superset of {3, 4}\n");
    }
    
    arena_destroy(&arena);
    printf("\n");
}

/* Example 4: Binary Keys */
static void example_binary_keys(void) {
    /* Define a custom struct for keys */
    struct Point {
        int x, y;
    } p1, p2, p3, search;
    
    Dict point_names;
    Set unique_points;
    char *origin_name = "Origin", *middle_name = "Middle", *end_name = "End";
    char **name;
    
    printf("=== Binary Keys Example ===\n");
    
    Arena arena = arena_create(8192);
    
    /* Dictionary with Point keys and string values */
    point_names = dict_create(&arena, 0);  /* size=0 for pointer data */
    
    p1.x = 10; p1.y = 20;
    p2.x = 30; p2.y = 40;
    p3.x = 50; p3.y = 60;
    
    /* Insert points with names */
    dict_insert(&point_names, &p1, sizeof(p1), &origin_name);
    dict_insert(&point_names, &p2, sizeof(p2), &middle_name);
    dict_insert(&point_names, &p3, sizeof(p3), &end_name);
    
    printf("Stored %ld points\n", point_names.length);
    
    /* Find a specific point */
    search.x = 30; search.y = 40;
    name = dict_find(&point_names, &search, sizeof(search));
    if (name) {
        printf("Point (30, 40) is named: %s\n", *name);
    }
    
    /* Set with Point keys */
    unique_points = set_create(&arena);
    set_insert(&unique_points, &p1, sizeof(p1));
    set_insert(&unique_points, &p2, sizeof(p2));
    set_insert(&unique_points, &p1, sizeof(p1));  /* Duplicate */
    
    printf("Set contains %ld unique points\n", unique_points.length);
    
    /* Check if a point exists */
    if (set_find(&unique_points, &search, sizeof(search))) {
        printf("Point (30, 40) exists in set\n");
    }
    
    arena_destroy(&arena);
    printf("\n");
}

/* Helper function to check if a character is whitespace */
static int is_whitespace(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

/* Helper function to split text into words using arena allocation */
static char **split_words(Arena *arena, const char *text, long *word_count) {
    long text_len = strlen(text);
    char **words;
    char *word_buffer;
    long max_words = 64; /* Initial capacity */
    long word_idx = 0;
    long i, word_start, word_len;
    
    /* Allocate array to hold word pointers */
    words = arena_malloc(arena, max_words, sizeof(char*), sizeof(void*));
    
    i = 0;
    while (i < text_len) {
        /* Skip whitespace */
        while (i < text_len && is_whitespace(text[i])) {
            i++;
        }
        
        if (i >= text_len) break;
        
        /* Find word boundaries */
        word_start = i;
        while (i < text_len && !is_whitespace(text[i])) {
            i++;
        }
        word_len = i - word_start;
        
        if (word_len > 0) {
            /* Reallocate if needed */
            if (word_idx >= max_words) {
                max_words *= 2;
                words = arena_realloc(arena, words, max_words, sizeof(char*), sizeof(void*));
            }
            
            /* Copy word to arena-allocated buffer */
            word_buffer = arena_malloc(arena, word_len + 1, sizeof(char), 1);
            memcpy(word_buffer, text + word_start, word_len);
            word_buffer[word_len] = '\0';
            
            words[word_idx++] = word_buffer;
        }
    }
    
    *word_count = word_idx;
    return words;
}

/* Example 5: Combined Usage - Word Frequency Counter */
static void example_word_frequency(void) {
    const char *text = "the quick brown fox jumps over the lazy dog the fox is quick";
    char **words;
    long word_count;
    long i;
    int frequency_val = 1;
    long j;
    
    Dict frequency;
    Set unique_words;
    int *count;
    DictItem *items;
    
    printf("=== Word Frequency Counter Example ===\n");
    
    Arena arena = arena_create(16384);
    
    /* Split text into words using arena allocation */
    words = split_words(&arena, text, &word_count);
    
    /* Dictionary to count word frequencies */
    frequency = dict_create(&arena, sizeof(int));
    
    /* Set to track unique words */
    unique_words = set_create(&arena);
    
    /* Process each word occurrence */
    for (i = 0; i < word_count; i++) {
        const char *word = words[i];
        
        /* Add to unique words set */
        set_insert(&unique_words, word, 0);
        
        /* Update frequency count */
        count = dict_find(&frequency, word, 0);
        if (count) {
            (*count)++;
        } else {
            dict_insert(&frequency, word, 0, &frequency_val);
        }
    }
    
    printf("Text: \"%s\"\n", text);
    printf("Unique words: %ld\n", unique_words.length);
    printf("Total words processed: %ld\n\n", word_count);
    
    printf("Word frequencies:\n");
    items = dict_items(&frequency, &arena);
    for (j = 0; j < frequency.length; j++) {
        printf("  %s: %d\n", 
               (char*)items[j].key.data, *(int*)items[j].data);
    }
    
    printf("\nParsed words: ");
    for (i = 0; i < word_count; i++) {
        printf("'%s'%s", words[i], (i < word_count - 1) ? ", " : "\n");
    }
    
    arena_destroy(&arena);
    printf("\n");
}

int main(void) {
    printf("Dict and Set Libraries - Comprehensive Examples\n");
    printf("==============================================\n\n");
    
    example_basic_dict();
    example_basic_set();
    example_set_operations();
    example_binary_keys();
    example_word_frequency();
    
    printf("All examples completed successfully!\n");
    return 0;
}
