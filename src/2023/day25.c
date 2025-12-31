#define AOC_IMPLEMENTATION
#include "../../libs/aoc.h"
#define DICT_IMPLEMENTATION
#include "../../libs/dict.h"
#define SET_IMPLEMENTATION
#include "../../libs/set.h"
#include <stdlib.h>
#include <time.h>

static const size_t KEY_SIZE  = (4 * sizeof(char));

static Set *get_or_create_set(Dict *dict, Arena *arena, const char *key)
{
    Set *set = dict_find(dict, key, KEY_SIZE);
    if (!set)
    {
        Set new_set = set_create(arena);
        dict_insert(dict, key, KEY_SIZE, &new_set);
        set = dict_find(dict, key, KEY_SIZE);
    }
    return set;
}

void add_connection(Dict *graph, Arena *arena, const char *node1, const char *node2)
{
    Set *from_set = get_or_create_set(graph, arena, node1);
    Set *to_set = get_or_create_set(graph, arena, node2);

    set_insert(from_set, node2, KEY_SIZE);
    set_insert(to_set, node1, KEY_SIZE);
}

int main(int argc, char **argv)
{
    Arena arena = arena_create(1000 * mega_byte);
    Dict graph = dict_create(&arena, sizeof(Set));
    FILE *fd;
    char line[256];
    char key[4];
    char values_str[256];
    long value_count, i;
    char **values;

    const char *filename = (argc > 1) ? argv[1] : "day_25.txt";
    fd = fopen(filename, "r");

    if (!fd)
    {
        printf("Failed to open file: %s\n", filename);
        perror("Error details");
        return 1;
    }

    printf("Parsing graph connections from %s...\n", filename);

    while (fgets(line, sizeof(line), fd))
    {
        /* Parse line: "key: value1 value2 value3" */
        if (sscanf(line, "%3[^:]: %255[^\n]", key, values_str) == 2)
        {
            values = aoc_split_values(values_str, &value_count, &arena);
            for (i = 0; i < value_count; i++)
            {
                add_connection(&graph, &arena, key, values[i]);
            }
        }
    }

    fclose(fd);

    printf("\nGraph summary:\n");
    printf("Total nodes: %ld\n", graph.length);

    long attempt = 0;
    long max_attempts = 100;
    long best_cut = 1000;
    long best_left = 0, best_right = 0;
    bool found_solution = false;
    DictItem *all_nodes = dict_items(&graph, &arena);
    Set left = set_create(&arena);
    Set right = set_create(&arena);

    clock_t start_time = clock();
    while (attempt < max_attempts && !found_solution)
    {
        set_reset(&left);
        set_reset(&right);

        for (i = 0; i < graph.length; i++)
        {
            set_insert(&left, (char *)all_nodes[i].key.data, KEY_SIZE);
        }

        srand((unsigned int)time(NULL) + attempt * 17);
        long random_idx = rand() % graph.length;
        char *ejected_node = (char *)all_nodes[random_idx].key.data;

        if (attempt % 10 == 0)
        {
            printf("Attempt %ld: Ejecting node %s to right group\n", attempt + 1, ejected_node);
        }

        set_remove(&left, ejected_node, KEY_SIZE);
        set_insert(&right, ejected_node, KEY_SIZE);

        while (!found_solution && left.length > 0)
        {
            long total_connections = 0;
            long max_right_connections = 0;
            const char *best_node;
            SetItem *left_item;
            SetItem *connection_item;
            Set *connections;
            long node_count = 0;
            const char *left_node;
            set_foreach(left_item, &left)
            {
                left_node = (char *)left_item->key.data;
                connections = dict_find(&graph, left_node, KEY_SIZE);
                node_count = 0;
                if (connections)
                {
                    set_foreach(connection_item, connections)
                    {
                        if (set_find(&right, connection_item->key.data, KEY_SIZE))
                        {
                            total_connections++;
                            node_count++;
                        }
                    }
                    if (node_count > max_right_connections)
                    {
                        max_right_connections = node_count;
                        best_node = left_node;
                    }
                }
            }

            if (total_connections == 3)
            {
                found_solution = true;
                best_cut = total_connections;
                best_left = left.length;
                best_right = right.length;
                continue;
            }

            if (total_connections < best_cut)
            {
                best_cut = total_connections;
                best_left = left.length;
                best_right = right.length;
                printf("New best cut: %ld edges between %ld and %ld nodes (attempt %ld)\n",
                       best_cut, best_left, best_right, attempt + 1);
            }

            set_remove(&left, best_node, KEY_SIZE);
            set_insert(&right, best_node, KEY_SIZE);
        }

        attempt++;
    }

    clock_t end_time = clock();
    double elapsed_time = ((double)(end_time - start_time)) * 1000 / CLOCKS_PER_SEC;
    printf("Found exact solution after %ld attempts\n", attempt);
    printf("Result: %ld edges between %ld and %ld nodes\n", best_cut, best_left, best_right);
    printf("Product: %ld × %ld = %ld\n", best_left, best_right, best_left * best_right);
    printf("Time taken: %.3f milliseconds\n", elapsed_time);

    arena_destroy(&arena);
    return 0;
}
