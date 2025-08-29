#define AOC_IMPLEMENTATION
#include "aoc.h"
#define DICT_IMPLEMENTATION
#include "dict.h"
#define SET_IMPLEMENTATION
#include "set.h"
#include <stdlib.h>
#include <time.h>

static Set *get_or_create_set(Dict *dict, Arena *arena, const char *key)
{
    Set *set = dict_find(dict, key, 0);
    if (!set)
    {
        Set new_set = set_create(arena);
        dict_insert(dict, key, 0, &new_set);
        set = dict_find(dict, key, 0);
    }
    return set;
}

void add_connection(Dict *graph, Arena *arena, const char *node1, const char *node2)
{
    Set *from_set = get_or_create_set(graph, arena, node1);
    Set *to_set = get_or_create_set(graph, arena, node2);

    set_insert(from_set, node2, 0);
    set_insert(to_set, node1, 0);
}

int count_connections_between(const Dict *graph, const Set *left, const Set *right)
{
    long count = 0;
    SetItem *left_item;

    for (left_item = left->begin; left_item; left_item = left_item->next)
    {
        const char *node = (char *)left_item->key.data;
        Set *connections = dict_find((Dict *)graph, node, 0);
        if (connections)
        {
            SetItem *conn_item;
            set_foreach(conn_item, connections)
            {
                const char *neighbor = (char *)conn_item->key.data;
                if (set_find(right, neighbor, 0))
                {
                    count++;
                    if (count > 10) /* Reasonable early exit threshold */
                    {
                        return count;
                    }
                }
            }
        }
    }

    return count;
}

int main(int argc, char **argv)
{
    Arena arena = arena_create(1000 * mega_byte); /* Increased memory */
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
            values = aoc_split_values(&arena, values_str, &value_count);
            for (i = 0; i < value_count; i++)
            {
                add_connection(&graph, &arena, key, values[i]);
            }
        }
    }

    fclose(fd);

    printf("\nGraph summary:\n");
    printf("Total nodes: %ld\n", graph.length);

    Set right = set_create(&arena);
    Set left = set_create(&arena);

    DictItem *item = dict_items(&graph, &arena);
    for (i = 0; i < graph.length; i++)
    {
        set_insert(&left, (char *)item[i].key.data, 0);
    }

    long attempt = 0;
    long max_attempts = 100;
    long best_cut = 1000;
    long best_left = 0, best_right = 0;

    clock_t start_time = clock();
    while (attempt < max_attempts)
    {
        left = set_create(&arena);
        right = set_create(&arena);

        DictItem *all_nodes = dict_items(&graph, &arena);
        for (i = 0; i < graph.length; i++)
        {
            set_insert(&left, (char *)all_nodes[i].key.data, 0);
        }

        srand((unsigned int)time(NULL) + attempt * 17);
        long random_idx = rand() % graph.length;
        char *ejected_node = (char *)all_nodes[random_idx].key.data;

        if (attempt % 10 == 0)
        {
            printf("Attempt %ld: Ejecting node %s to right group\n", attempt + 1, ejected_node);
        }

        set_remove(&left, ejected_node, 0);
        set_insert(&right, ejected_node, 0);

        long iterations = 0;
        while (iterations < 2000)
        {
            long total_connections = 0;
            SetItem *left_item;
            set_foreach(left_item, &left)
            {
                const char *left_node = (char *)left_item->key.data;
                Set *connections = dict_find(&graph, left_node, 0);
                if (connections)
                {
                    Set intersection = set_intersection(connections, &right, &arena);
                    total_connections += intersection.length;
                }
            }

            if (total_connections == 3)
            {
                clock_t end_time = clock();
                double elapsed_time = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;

                printf("Left group: %ld nodes, Right group: %ld nodes\n",
                       left.length, right.length);
                printf("Product: %ld × %ld = %ld\n",
                       left.length, right.length, left.length * right.length);
                printf("Time taken: %.3f seconds\n", elapsed_time);
                arena_destroy(&arena);
                return 0;
            }

            if (total_connections < best_cut)
            {
                best_cut = total_connections;
                best_left = left.length;
                best_right = right.length;
                printf("New best cut: %ld edges between %ld and %ld nodes (attempt %ld)\n",
                       best_cut, best_left, best_right, attempt + 1);
            }

            if (left.length == 0)
            {
                break;
            }

            long max_right_connections = 0;
            char best_node[8] = {0};

            set_foreach(left_item, &left)
            {
                const char *test_node = (char *)left_item->key.data;
                Set *node_connections = dict_find(&graph, test_node, 0);
                if (node_connections)
                {
                    long count = 0;
                    SetItem *connection_item;
                    set_foreach(connection_item, node_connections)
                    {
                        if (set_find(&right, connection_item->key.data, 0))
                            count++;
                    }
                    if (count > max_right_connections)
                    {
                        max_right_connections = count;
                        strncpy(best_node, test_node, 7);
                        best_node[7] = '\0';
                    }
                }
            }

            if (best_node[0] != '\0')
            {
                set_remove(&left, best_node, 0);
                set_insert(&right, best_node, 0);
            }
            else
            {
                break;
            }

            iterations++;
        }

        attempt++;
    }

    clock_t end_time = clock();
    double elapsed_time = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;

    printf("Failed to find exact solution after %ld attempts\n", max_attempts);
    printf("Best result: %ld edges between %ld and %ld nodes\n", best_cut, best_left, best_right);
    printf("Estimated product: %ld × %ld = %ld\n", best_left, best_right, best_left * best_right);
    printf("Time taken: %.3f seconds\n", elapsed_time);

    arena_destroy(&arena);
    return 0;
}