#define AOC_IMPLEMENTATION
#include "aoc.h"
#define DICT_IMPLEMENTATION
#include "dict.h"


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

    Dict dict = dict_create(&arena, sizeof(int));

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

    for (item = dict.begin; item; item = item->next) {
        if (item->key.size) {
            printf("Key: %s, Value: %d\n", (char*)item->key.data, *(int*)item->data);
        }
    }

    aoc_da_append_many(&numbers, ((int[]){6, 5, 3, 4, 9}), 5, &arena);
    size_t i;
    for (i = 0; i < numbers.count; i++)
        printf("%d ", numbers.items[i]);
    printf("\n");
    qsort(numbers.items, numbers.count, sizeof(int), compare_ints);
    for (i = 0; i < numbers.count; i++)
        printf("%d ", numbers.items[i]);
    printf("\n");
    return 0;
}