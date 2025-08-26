#define DICT_IMPLEMENTATION
#include "src/aoc.h"
#include "src/dict.h"
#include "src/set.h"

// Include the add_connection, remove_connection, and count_networks functions
void add_connection(Dict *graph, const char *a, const char *b, Arena *arena) {
    Set *set_a, *set_b;
    
    /* Get or create set for node a */
    set_a = dict_find(graph, a, 0);
    if (!set_a) {
        Set new_set = set_create(arena);
        set_a = dict_insert(graph, a, 0, &new_set);
        if (!set_a) {
            set_a = dict_find(graph, a, 0);
        }
    }
    
    /* Get or create set for node b */
    set_b = dict_find(graph, b, 0);
    if (!set_b) {
        Set new_set = set_create(arena);
        set_b = dict_insert(graph, b, 0, &new_set);
        if (!set_b) {
            set_b = dict_find(graph, b, 0);
        }
    }
    
    /* Add bidirectional connections */
    set_insert(set_a, b, 0);
    set_insert(set_b, a, 0);
}

void remove_connection(Dict *graph, const char *a, const char *b) {
    Set *set_a, *set_b;
    
    set_a = dict_find(graph, a, 0);
    if (set_a) {
        set_remove(set_a, b, 0);
    }
    
    set_b = dict_find(graph, b, 0);
    if (set_b) {
        set_remove(set_b, a, 0);
    }
}

static void visit_network(Dict *graph, const char *start, Set *visited, Arena *arena, long *count) {
    Set *connections;
    SetItem *items;
    long i;
    
    if (set_find(visited, start, 0)) {
        return; /* Already visited */
    }
    
    set_insert(visited, start, 0);
    (*count)++;
    
    connections = dict_find(graph, start, 0);
    if (connections) {
        items = set_items(connections, arena);
        for (i = 0; i < connections->length; i++) {
            visit_network(graph, (char*)items[i].key.data, visited, arena, count);
        }
    }
}

static long count_networks(Dict *graph, Arena *arena, long **network_sizes) {
    Set visited = set_create(arena);
    DictItem *items;
    long node_count, i;
    long network_count = 0;
    long *sizes;
    long max_networks = 10;
    
    sizes = arena_malloc(arena, max_networks, sizeof(long), sizeof(void*));
    *network_sizes = sizes;
    
    items = dict_items(graph, arena);
    node_count = graph->length;
    
    for (i = 0; i < node_count; i++) {
        const char *node = (char*)items[i].key.data;
        
        if (!set_find(&visited, node, 0)) {
            Arena temp_arena = arena_create(1 * mega_byte);
            long count = 0;
            visit_network(graph, node, &visited, &temp_arena, &count);
            sizes[network_count] = count;
            network_count++;
            arena_destroy(&temp_arena);
        }
    }
    
    return network_count;
}

int main() {
    Arena arena = arena_create(1 * mega_byte);
    Dict graph = dict_create(&arena, sizeof(Set));
    FILE *fd;
    char line[256];
    char key[64];
    char values_str[256];
    char **values;
    long value_count, i;
    long *network_sizes;
    
    fd = fopen("day_25_ex.txt", "r");
    if (!fd) {
        perror("Failed to open file");
        return 1;
    }
    
    printf("Loading example input...\n");
    
    while (fgets(line, sizeof(line), fd)) {
        line[strcspn(line, "\n")] = '\0';
        
        if (sscanf(line, "%63[^:]: %255[^\n]", key, values_str) == 2) {
            /* Parse values */
            char *token = strtok(values_str, " ");
            while (token) {
                add_connection(&graph, &arena, key, token);
                token = strtok(NULL, " ");
            }
        }
    }
    fclose(fd);
    
    printf("Original graph has %ld nodes\n", graph.length);
    
    /* Test known solution: remove jqt-nvd, hfx-pzl, bvb-cmg */
    printf("Testing known solution: removing jqt-nvd, hfx-pzl, bvb-cmg\n");
    
    remove_connection(&graph, "jqt", "nvd");
    remove_connection(&graph, "hfx", "pzl");
    remove_connection(&graph, "bvb", "cmg");
    
    Arena temp_arena = arena_create(1 * mega_byte);
    long network_count = count_networks(&graph, &temp_arena, &network_sizes);
    
    printf("After removing connections: %ld networks\n", network_count);
    for (i = 0; i < network_count; i++) {
        printf("Network %ld: %ld nodes\n", i + 1, network_sizes[i]);
    }
    
    if (network_count == 2) {
        printf("SUCCESS! Product: %ld\n", network_sizes[0] * network_sizes[1]);
    }
    
    arena_destroy(&temp_arena);
    arena_destroy(&arena);
    return 0;
}
