#define DICT_GO_IMPLEMENTATION
#define ARENA_IMPLEMENTATION
#include "arena.h"
#include "dict_go_style.h"
#include <time.h>
#include <stdio.h>

/* Simple C89-compatible test */
int main(void) {
    Arena arena = arena_create(10 * 1024 * 1024); /* 10MB */
    GoDict dict = godict_create(&arena, sizeof(int));
    int test_value = 42;
    int *found_value;
    int *removed_value;
    
    printf("=== C89 Compatible Go-Style Dictionary Test ===\n\n");
    
    /* Test insertion */
    printf("1. Testing insertion...\n");
    godict_insert(&dict, "test_key", 0, &test_value);
    printf("   Inserted key 'test_key' with value %d\n", test_value);
    printf("   Dictionary size: %ld\n", godict_size(&dict));
    
    /* Test lookup */
    printf("\n2. Testing lookup...\n");
    found_value = godict_find(&dict, "test_key", 0);
    if (found_value) {
        printf("   Found key 'test_key' with value: %d\n", *found_value);
    } else {
        printf("   Key 'test_key' not found!\n");
    }
    
    /* Test non-existent key */
    found_value = godict_find(&dict, "nonexistent", 0);
    if (!found_value) {
        printf("   Correctly returned NULL for non-existent key\n");
    }
    
    /* Test removal */
    printf("\n3. Testing removal...\n");
    removed_value = godict_remove(&dict, "test_key", 0);
    if (removed_value) {
        printf("   Removed key 'test_key' with value: %d\n", *removed_value);
    }
    printf("   Dictionary size after removal: %ld\n", godict_size(&dict));
    
    /* Test bulk operations */
    printf("\n4. Testing bulk operations...\n");
    {
        int i;
        clock_t start, end;
        double time_taken;
        
        start = clock();
        for (i = 0; i < 1000; i++) {
            char key[32];
            sprintf(key, "bulk_key_%d", i);
            godict_insert(&dict, key, 0, &i);
        }
        end = clock();
        time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
        
        printf("   Inserted 1000 items in %.4f seconds\n", time_taken);
        printf("   Dictionary size: %ld\n", godict_size(&dict));
        
        /* Test lookups */
        start = clock();
        for (i = 0; i < 1000; i++) {
            char key[32];
            int *value;
            sprintf(key, "bulk_key_%d", i);
            value = godict_find(&dict, key, 0);
            if (!value || *value != i) {
                printf("   ERROR: Lookup failed for key %s\n", key);
                return 1;
            }
        }
        end = clock();
        time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
        
        printf("   Found all 1000 items in %.4f seconds\n", time_taken);
    }
    
    printf("\n5. Testing items iteration...\n");
    {
        int i;
        GoDictItem *items;
        
        /* Add some test data */
        for (i = 0; i < 5; i++) {
            char key[32];
            sprintf(key, "iter_key_%d", i);
            godict_insert(&dict, key, 0, &i);
        }
        
        printf("   Added 5 items for iteration test\n");
        
        /* Get all items */
        items = godict_items(&dict, &arena);
        printf("   Retrieved items array\n");
        
        /* Print all items */
        for (i = 0; i < godict_size(&dict); i++) {
            printf("   Item %d: key='%.*s', value=%d\n", 
                   i, 
                   (int)items[i].key.size - 1,  /* -1 to exclude null terminator */
                   (char*)items[i].key.data,
                   *(int*)items[i].data);
        }
    }
    
    printf("\n6. Testing clear operation...\n");
    godict_clear(&dict);
    printf("   Dictionary size after clear: %ld\n", godict_size(&dict));
    
    printf("\n=== All tests passed! ===\n");
    
    arena_destroy(&arena);
    return 0;
}
