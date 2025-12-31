/*
 * config_demo.c - Demonstration of configurable parameters
 * 
 * This example shows how to configure the hash parameters for both libraries.
 * Compile with: clang -std=c89 -o config_demo config_demo.c
 */

/* Configure both libraries with custom parameters */
#define DICT_HASH_SHIFT 3         /* 8 children per node */
#define DICT_HASH_BITS 32         /* 32-bit hash space */

#define SET_HASH_SHIFT 1          /* 2 children per node */  
#define SET_HASH_BITS 32          /* 32-bit hash space */

/* Include the libraries with custom configuration */
#define DICT_IMPLEMENTATION
#define SET_IMPLEMENTATION
#define ARENA_IMPLEMENTATION
#include "arena.h"
#include "dict.h"
#include "set.h"
#include <stdio.h>

int main(void) {
    Arena arena = arena_create(1024 * 1024);
    Dict dict;
    Set set;

    int num = 0;
    int *numdict;
    
    printf("Configuration Demo\n");
    printf("==================\n\n");
    
    /* Create instances to show structure sizes */
    dict = dict_create(&arena, sizeof(int));
    set = set_create(&arena);
    
    num = 42;
    /* Add some test data */
    dict_insert(&dict, "test", 0, &num);
    num = 46;
    dict_insert(&dict, "test1", 0, &num);
    num = 50;
    dict_insert(&dict, "test2", 0, &num);

    set_insert(&set, "test", 0);
    

    // numdict = dict_find(&dict, "test", 0);

    if (numdict) {
       printf("value at test :%d\n", *numdict);
    }


    printf("Configuration Settings:\n");
    printf("  DICT_HASH_SHIFT: %d (children per node: %d)\n", 
           DICT_HASH_SHIFT, 1 << DICT_HASH_SHIFT);
    printf("  DICT_HASH_BITS:  %d\n", DICT_HASH_BITS);
    printf("  SET_HASH_SHIFT:  %d (children per node: %d)\n", 
           SET_HASH_SHIFT, 1 << SET_HASH_SHIFT);
    printf("  SET_HASH_BITS:   %d\n\n", SET_HASH_BITS);
    
    printf("Actual Structure Sizes:\n");
    printf("  DictItem: %zu bytes (%d children array)\n", 
           sizeof(DictItem), 1 << DICT_HASH_SHIFT);
    printf("  SetItem:  %zu bytes (%d children array)\n",
           sizeof(SetItem), 1 << SET_HASH_SHIFT);
    
    printf("\nMemory vs Performance Trade-offs:\n");
    printf("  Higher HASH_SHIFT = More memory, faster lookups\n");
    printf("  Lower HASH_SHIFT  = Less memory, more tree depth\n");
    printf("  64-bit HASH_BITS  = Better distribution, more memory\n");
    printf("  32-bit HASH_BITS  = Less memory, adequate for most uses\n");
    
    arena_destroy(&arena);
    return 0;
}
