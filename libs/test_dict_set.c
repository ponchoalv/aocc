#define AOC_IMPLEMENTATION
#include "aoc.h"
#define DICT_IMPLEMENTATION
#include "dict.h"
#define SET_IMPLEMENTATION
#include "set.h"


typedef struct {
    int *items;
    size_t count;
    size_t capacity;
} Numbers;

int compare_ints(const void *a, const void *b)
{
    return (*(int *)a - *(int *)b);
}

int main()
{
    Arena arena = arena_create(4 * mega_byte);
    
    Numbers numbers = {0};
    Numbers odd_numbers = {0};
    Numbers even_numbers = {0};
    Set odd_nums = set_create(&arena);
    Set even_nums = set_create(&arena);

    size_t i = 0 ;
    for (i = 0; i < 100; i++) {
        if (i % 2 == 0) {
            aoc_da_append(&even_numbers, i, &arena);
            set_insert(&even_nums, &i, sizeof(i));
        } else {
            aoc_da_append(&odd_numbers, i, &arena);
            set_insert(&odd_nums, &i, sizeof(i));
        }
    }

    for (i = 0; i < 200; i++) {
        if (i % 2 == 0) {
            set_insert(&even_nums, &i, sizeof(i));
        } else {
            set_insert(&odd_nums, &i, sizeof(i));
        }
    }

    Dict dict = dict_create(&arena, sizeof(int));

    Dict numbers_parity = dict_create(&arena, sizeof(Numbers));
    dict_insert(&numbers_parity, "even", sizeof(char *), &even_numbers);
    dict_insert(&numbers_parity, "odd", sizeof(char *), &odd_numbers);

    Dict numbers_parity_set = dict_create(&arena, sizeof(Set));
    dict_insert(&numbers_parity_set, "even", sizeof(char *), &even_nums);
    dict_insert(&numbers_parity_set, "odd", sizeof(char *), &odd_nums);
    
    Numbers *odds = dict_find(&numbers_parity, "odd", sizeof(char *));
    if (odds) {
        for (i = 0; i < odds->count; i++) {
            printf("%d ", odds->items[i]);
        }
    }
    printf("\n");

    Numbers *even = dict_find(&numbers_parity, "even", sizeof(char *));
    if (even) {
        for (i = 0; i < even->count; i++) {
            printf("%d ", even->items[i]);
        }
    }
    printf("\n");

    SetItem *set_item;
    Set *odds_set = dict_find(&numbers_parity_set, "odd", sizeof(char *));
    if (odds_set) {
        for (set_item = odds_set->begin; set_item; set_item = set_item->next) {
            printf("%d ", *(int *)set_item->key.data);
        }
    }
    printf("\n");

    Set *even_set = dict_find(&numbers_parity_set, "even", sizeof(char *));
    if (even_set) {
        for (set_item = even_set->begin; set_item; set_item = set_item->next) {
            printf("%d ", *(int *)set_item->key.data);
        }
    }
    printf("\n");


    dict_insert(&dict, "five", sizeof(char *), &(int){5});
    dict_insert(&dict, "three", sizeof(char *), &(int){3});
    dict_insert(&dict, "four", sizeof(char *), &(int){4});
    dict_insert(&dict, "six", sizeof(char *), &(int){6});
    dict_insert(&dict, "nine", sizeof(char *), &(int){9});

    DictItem *item;
    for (item = dict.begin; item; item = item->next) {
        if (item->key.size) {
            printf("Key: %s, Value: %d\n", (char*)item->key.data, *(int*)item->data);
            *(int*)item->data += 10;
        }
    }

    dict_remove(&dict, "four", sizeof(char*));
    printf("removed 4\n");

    int *dict_item = dict_find(&dict, "pepe", sizeof(char *));

    if (dict_item) {
        *dict_item -= 10;
        printf("Found item: %d\n", *dict_item);
    } else {
        printf("Item not found\n");
    }

    dict_item = dict_find(&dict, "nine", sizeof(char *));
    if (dict_item) {
        *dict_item -= 10;
        printf("Found item: %d\n", *dict_item);
    } else {
        printf("Item not found\n");
    }

    for (item = dict.begin; item; item = item->next) {
        if (item->key.size) {
            printf("Key: %s, Value: %d\n", (char*)item->key.data, *(int*)item->data);
        }
    }

    aoc_da_append_many(&numbers, ((int[]){6, 5, 3, 4, 9}), 5, &arena);
    for (i = 0; i < numbers.count; i++)
        printf("%d ", numbers.items[i]);
    printf("\n");
    qsort(numbers.items, numbers.count, sizeof(int), compare_ints);
    for (i = 0; i < numbers.count; i++)
        printf("%d ", numbers.items[i]);
    printf("\n");
    return 0;
}