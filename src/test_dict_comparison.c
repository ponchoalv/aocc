#define DICT_IMPLEMENTATION
#define DICT_GO_IMPLEMENTATION
#define ARENA_IMPLEMENTATION
#include "aoc.h"
#include "dict.h"
#include "dict_go_style.h"
#include <time.h>
#include <stdio.h>

void test_tree_dict(Arena *arena, int num_items) {
    clock_t start = clock();
    Dict tree_dict = dict_create(arena, sizeof(int));
    int i;
    int found = 0;
    clock_t end;
    double time_taken;
    
    /* Insert items */
    for (i = 0; i < num_items; i++) {
        char key[32];
        snprintf(key, sizeof(key), "key_%d", i);
        dict_insert(&tree_dict, key, 0, &i);
    }
    
    /* Find all items */
    for (i = 0; i < num_items; i++) {
        char key[32];
        int *value;
        snprintf(key, sizeof(key), "key_%d", i);
        value = dict_find(&tree_dict, key, 0);
        if (value && *value == i) found++;
    }
    
    end = clock();
    time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    
    printf("Tree Dict - Items: %d, Found: %d, Time: %.3f seconds\n", 
           num_items, found, time_taken);
}

void test_go_dict(Arena *arena, int num_items) {
    clock_t start = clock();
    GoDict go_dict = godict_create(arena, sizeof(int));
    int i;
    int found = 0;
    clock_t end;
    double time_taken;
    
    /* Insert items */
    for (i = 0; i < num_items; i++) {
        char key[32];
        snprintf(key, sizeof(key), "key_%d", i);
        godict_insert(&go_dict, key, 0, &i);
    }
    
    /* Find all items */
    for (i = 0; i < num_items; i++) {
        char key[32];
        int *value;
        snprintf(key, sizeof(key), "key_%d", i);
        value = godict_find(&go_dict, key, 0);
        if (value && *value == i) found++;
    }
    
    end = clock();
    time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    
    printf("Go Dict   - Items: %d, Found: %d, Time: %.3f seconds, Size: %ld\n", 
           num_items, found, time_taken, godict_size(&go_dict));
}

int main(void) {
    Arena arena = arena_create(100 * 1024 * 1024); /* 100MB */
    int test_sizes[] = {1000, 5000, 10000, 20000};
    int num_tests = sizeof(test_sizes) / sizeof(test_sizes[0]);
    int i;
    GoDict demo;
    char *messages[] = {"Hello", "World", "Go", "Style", "Dict"};
    char **removed;
    
    printf("=== Dictionary Performance Comparison ===\n\n");
    
    for (i = 0; i < num_tests; i++) {
        printf("Testing with %d items:\n", test_sizes[i]);
        
        Arena test_arena = arena;
        test_tree_dict(&test_arena, test_sizes[i]);
        
        test_arena = arena;
        test_go_dict(&test_arena, test_sizes[i]);
        
        printf("\n");
    }
    
    printf("=== Feature Comparison ===\n\n");
    
    /* Test Go-style features with safer approach */
    demo = godict_create(&arena, sizeof(char*)); /* Store char* values */
    
    /* Insert some data */
    for (i = 0; i < 5; i++) {
        char key[16];
        snprintf(key, sizeof(key), "msg_%d", i);
        godict_insert(&demo, key, 0, &messages[i]);
    }
    
    printf("Go-style dict contents:\n");
    for (i = 0; i < 5; i++) {
        char key[16];
        char **value;
        snprintf(key, sizeof(key), "msg_%d", i);
        value = godict_find(&demo, key, 0);
        if (value) {
            printf("  %s -> %s\n", key, *value);
        }
    }
    
    printf("\nDict size: %ld items\n", godict_size(&demo));
    
    /* Test removal */
    removed = godict_remove(&demo, "msg_2", 0);
    printf("Removed 'msg_2': %s\n", removed ? *removed : "NULL");
    printf("Dict size after removal: %ld items\n", godict_size(&demo));
    
    /* Test items iteration */
    printf("\nTesting items iteration:\n");
    {
        GoDictItem *items = godict_items(&demo, &arena);
        for (i = 0; i < godict_size(&demo); i++) {
            printf("  Item %d: key='%.*s' -> value='%s'\n", 
                   i,
                   (int)items[i].key.size - 1, /* -1 to exclude null terminator */
                   (char*)items[i].key.data,
                   *(char**)items[i].data);
        }
    }
    
    return 0;
}
