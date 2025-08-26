#define AOC_IMPLEMENTATION
#include "aoc.h"
#define DICT_IMPLEMENTATION
#include "dict.h"
#define SET_IMPLEMENTATION
#include "set.h"
#include <stdlib.h>

static Set* get_or_create_set(Dict *dict, Arena *arena, const char *key) {
    Set *set = dict_find(dict, key, 0);
    if (!set) {
        Set new_set = set_create(arena);
        dict_insert(dict, key, 0, &new_set);
        set = dict_find(dict, key, 0);
    }
    return set;
}

void add_connection(Dict *graph, Arena *arena, const char *node1, const char *node2) {
    Set *from_set = get_or_create_set(graph, arena, node1);
    Set *to_set = get_or_create_set(graph, arena, node2);
    
    set_insert(from_set, node2, 0);
    set_insert(to_set, node1, 0);
}

static void remove_connection(Dict *dict, const char *from, const char *to) {
    Set *from_set = dict_find(dict, from, 0);
    Set *to_set = dict_find(dict, to, 0);
    
    if (from_set) {
        set_remove(from_set, to, 0);
    }
    if (to_set) {
        set_remove(to_set, from, 0);
    }
}

static void visit_network(Dict *graph, Set *visited, const char *node, long *network_size) {
    Set *connections;
    SetItem *connection_items;
    long i;
    const char *connected_node;
    
    if (set_find(visited, node, 0)) {
        return;
    }
    
    set_insert(visited, node, 0);
    (*network_size)++;
    
    connections = dict_find(graph, node, 0);
    if (connections) {
        connection_items = set_items(connections, visited->arena);
        for (i = 0; i < connections->length; i++) {
            connected_node = (char*)connection_items[i].key.data;
            visit_network(graph, visited, connected_node, network_size);
        }
    }
}

static long count_networks(Dict *graph, Arena *arena, long **network_sizes) {
    Set visited;
    long network_count;
    long max_networks;
    long *sizes;
    DictItem *items;
    long i;
    const char *node;
    long network_size;
    long *new_sizes;
    
    visited = set_create(arena);
    network_count = 0;
    max_networks = 16;
    sizes = arena_malloc(arena, max_networks, sizeof(long), sizeof(long));
    
    items = dict_items(graph, arena);
    for (i = 0; i < graph->length; i++) {
        node = (char*)items[i].key.data;
        
        if (!set_find(&visited, node, 0)) {
            network_size = 0;
            visit_network(graph, &visited, node, &network_size);
            
            if (network_count >= max_networks) {
                max_networks *= 2;
                new_sizes = arena_malloc(arena, max_networks, sizeof(long), sizeof(long));
                memcpy(new_sizes, sizes, network_count * sizeof(long));
                sizes = new_sizes;
            }
            
            sizes[network_count] = network_size;
            network_count++;
        }
    }
    
    *network_sizes = sizes;
    return network_count;
}

typedef struct {
    char node1[8];
    char node2[8];
    long priority;   /* Higher priority = higher degree sum */
    long redundancy; /* Number of alternative paths between nodes */
} Edge;

static int compare_edges(const void *a, const void *b) {
    const Edge *edge_a = (const Edge*)a;
    const Edge *edge_b = (const Edge*)b;
    /* Sort in descending order of priority */
    if (edge_a->priority > edge_b->priority) return -1;
    if (edge_a->priority < edge_b->priority) return 1;
    return 0;
}

static Edge* get_all_edges(Dict *graph, Arena *arena, long *edge_count) {
    Edge *edges;
    long max_edges;
    long edge_idx;
    DictItem *items;
    long i, j;
    const char *node;
    Set *connections;
    SetItem *connection_items;
    const char *connected_node;
    Set *connected_node_set;
    long node_degree, connected_degree;
    
    max_edges = 1000;
    edges = arena_malloc(arena, max_edges, sizeof(Edge), sizeof(Edge));
    edge_idx = 0;
    
    items = dict_items(graph, arena);
    for (i = 0; i < graph->length; i++) {
        node = (char*)items[i].key.data;
        connections = (Set*)items[i].data;
        node_degree = connections->length;
        
        connection_items = set_items(connections, arena);
        for (j = 0; j < connections->length; j++) {
            connected_node = (char*)connection_items[j].key.data;
            
            /* Only add edge once (node1 < node2 lexicographically) */
            if (strcmp(node, connected_node) < 0) {
                if (edge_idx >= max_edges) {
                    max_edges *= 2;
                    Edge *new_edges = arena_malloc(arena, max_edges, sizeof(Edge), sizeof(Edge));
                    memcpy(new_edges, edges, edge_idx * sizeof(Edge));
                    edges = new_edges;
                }
                
                /* Get degree of connected node */
                connected_node_set = dict_find(graph, connected_node, 0);
                connected_degree = connected_node_set ? connected_node_set->length : 0;
                
                strcpy(edges[edge_idx].node1, node);
                strcpy(edges[edge_idx].node2, connected_node);
                /* Priority = sum of degrees of both nodes */
                edges[edge_idx].priority = node_degree + connected_degree;
                edge_idx++;
            }
        }
    }
    
    *edge_count = edge_idx;
    
    /* Sort edges by priority (highest degree sum first) */
    qsort(edges, edge_idx, sizeof(Edge), compare_edges);
    
    printf("Top 50 highest priority edges:\n");
    for (i = 0; i < (edge_idx < 50 ? edge_idx : 50); i++) {
        printf("  %s-%s (priority: %ld)\n", 
               edges[i].node1, edges[i].node2, edges[i].priority);
    }
    
    return edges;
}

static Edge* find_bridge_edges(Dict *graph, Set *cluster1, Set *cluster2, Arena *arena, long *bridge_count) {
    Edge *bridges;
    long max_bridges;
    long bridge_idx;
    SetItem *nodes1, *nodes2;
    long i, j;
    const char *node1, *node2;
    Set *connections;
    
    max_bridges = 100;
    bridges = arena_malloc(arena, max_bridges, sizeof(Edge), sizeof(Edge));
    bridge_idx = 0;
    
    nodes1 = set_items(cluster1, arena);
    nodes2 = set_items(cluster2, arena);
    
    /* Check all nodes in cluster1 for connections to cluster2 */
    for (i = 0; i < cluster1->length; i++) {
        node1 = (char*)nodes1[i].key.data;
        connections = dict_find(graph, node1, 0);
        
        if (connections) {
            for (j = 0; j < cluster2->length; j++) {
                node2 = (char*)nodes2[j].key.data;
                
                if (set_find(connections, node2, 0)) {
                    /* Found a bridge edge */
                    if (bridge_idx >= max_bridges) {
                        max_bridges *= 2;
                        Edge *new_bridges = arena_malloc(arena, max_bridges, sizeof(Edge), sizeof(Edge));
                        memcpy(new_bridges, bridges, bridge_idx * sizeof(Edge));
                        bridges = new_bridges;
                    }
                    
                    strcpy(bridges[bridge_idx].node1, node1);
                    strcpy(bridges[bridge_idx].node2, node2);
                    bridges[bridge_idx].priority = 0;
                    bridge_idx++;
                }
            }
        }
    }
    
    *bridge_count = bridge_idx;
    return bridges;
}

static void get_limited_cluster(Dict *graph, Set *visited_global, const char *start_node, Set *cluster, Arena *arena, long max_nodes) {
    Set *connections;
    SetItem *connection_items;
    long i;
    const char *connected_node;
    
    if (set_find(visited_global, start_node, 0) || set_find(cluster, start_node, 0) || cluster->length >= max_nodes) {
        return;
    }
    
    set_insert(cluster, start_node, 0);
    set_insert(visited_global, start_node, 0);
    
    connections = dict_find(graph, start_node, 0);
    if (connections && cluster->length < max_nodes) {
        connection_items = set_items(connections, arena);
        for (i = 0; i < connections->length && cluster->length < max_nodes; i++) {
            connected_node = (char*)connection_items[i].key.data;
            if (!set_find(visited_global, connected_node, 0)) {
                get_limited_cluster(graph, visited_global, connected_node, cluster, arena, max_nodes);
            }
        }
    }
}

/* Simple coordinate-based clustering approach */
typedef struct {
    char name[8];
    double x, y;
    long cluster;
} NodeCoord;

/* Get all edges from the graph (updated version) */
Edge* get_all_edges_v2(Dict *graph, Arena *arena, long *edge_count) {
    Edge *edges;
    long count = 0;
    long capacity = graph->length * 10; /* Estimate */
    long i, j;
    
    edges = arena_malloc(arena, capacity, sizeof(Edge), sizeof(void*));
    
    DictItem *items = dict_items(graph, arena);
    
    for (i = 0; i < graph->length; i++) {
        const char *node1 = (char*)items[i].key.data;
        Set *connections = (Set*)items[i].data;
        
        if (connections) {
            SetItem *conn_items = set_items(connections, arena);
            for (j = 0; j < connections->length; j++) {
                const char *node2 = (char*)conn_items[j].key.data;
                
                /* Only add edge once (avoid duplicates) */
                if (strcmp(node1, node2) < 0) {
                    if (count >= capacity) {
                        printf("Warning: Too many edges, truncating at %ld\n", capacity);
                        break;
                    }
                    
                    strncpy(edges[count].node1, node1, 7);
                    edges[count].node1[7] = '\0';
                    strncpy(edges[count].node2, node2, 7);
                    edges[count].node2[7] = '\0';
                    edges[count].redundancy = 0; /* Not used in this approach */
                    count++;
                }
            }
        }
    }
    
    *edge_count = count;
    return edges;
}

/* Calculate simple 2D coordinates for nodes based on connectivity patterns */
void calculate_node_coordinates(Dict *graph, NodeCoord *coords, long node_count, Arena *arena) {
    DictItem *items;
    long i, j;
    double x, y;
    
    items = dict_items(graph, arena);
    
    for (i = 0; i < node_count; i++) {
        const char *node = (char*)items[i].key.data;
        Set *connections = (Set*)items[i].data;
        
        strcpy(coords[i].name, node);
        
        /* Simple coordinate calculation based on connectivity */
        x = 0.0;
        y = 0.0;
        
        if (connections && connections->length > 0) {
            SetItem *conn_items = set_items(connections, arena);
            
            /* Use hash-like values for coordinate calculation */
            for (j = 0; j < connections->length; j++) {
                const char *neighbor = (char*)conn_items[j].key.data;
                /* Simple hash-based positioning */
                long hash = 0;
                const char *p = neighbor;
                while (*p) {
                    hash = hash * 31 + *p;
                    p++;
                }
                x += (hash % 1000) / 1000.0;
                y += ((hash / 1000) % 1000) / 1000.0;
            }
            
            /* Average the coordinates */
            x /= connections->length;
            y /= connections->length;
        }
        
        coords[i].x = x;
        coords[i].y = y;
        coords[i].cluster = -1; /* Unassigned */
    }
}

/* Simple k-means clustering (k=2) */
void simple_kmeans_clustering(NodeCoord *coords, long node_count) {
    double c1_x, c1_y, c2_x, c2_y;
    double new_c1_x, new_c1_y, new_c2_x, new_c2_y;
    long c1_count, c2_count;
    long i, iterations;
    bool changed;
    
    /* Initialize centroids - use nodes that are far apart */
    c1_x = coords[0].x;
    c1_y = coords[0].y;
    c2_x = coords[node_count/2].x;
    c2_y = coords[node_count/2].y;
    
    printf("Initial centroids: (%.3f, %.3f) and (%.3f, %.3f)\n", c1_x, c1_y, c2_x, c2_y);
    
    for (iterations = 0; iterations < 20; iterations++) {
        changed = false;
        
        /* Assign nodes to closest centroid */
        for (i = 0; i < node_count; i++) {
            double dist1 = (coords[i].x - c1_x) * (coords[i].x - c1_x) + 
                          (coords[i].y - c1_y) * (coords[i].y - c1_y);
            double dist2 = (coords[i].x - c2_x) * (coords[i].x - c2_x) + 
                          (coords[i].y - c2_y) * (coords[i].y - c2_y);
            
            long new_cluster = (dist1 < dist2) ? 0 : 1;
            if (coords[i].cluster != new_cluster) {
                coords[i].cluster = new_cluster;
                changed = true;
            }
        }
        
        if (!changed) break;
        
        /* Update centroids */
        new_c1_x = new_c1_y = 0.0;
        new_c2_x = new_c2_y = 0.0;
        c1_count = c2_count = 0;
        
        for (i = 0; i < node_count; i++) {
            if (coords[i].cluster == 0) {
                new_c1_x += coords[i].x;
                new_c1_y += coords[i].y;
                c1_count++;
            } else {
                new_c2_x += coords[i].x;
                new_c2_y += coords[i].y;
                c2_count++;
            }
        }
        
        if (c1_count > 0) {
            c1_x = new_c1_x / c1_count;
            c1_y = new_c1_y / c1_count;
        }
        if (c2_count > 0) {
            c2_x = new_c2_x / c2_count;
            c2_y = new_c2_y / c2_count;
        }
        
        if (iterations % 5 == 0) {
            printf("Iteration %ld: Cluster 0: %ld nodes, Cluster 1: %ld nodes\n", 
                   iterations, c1_count, c2_count);
        }
    }
    
    printf("Final clustering: Cluster 0: %ld nodes, Cluster 1: %ld nodes (converged in %ld iterations)\n", 
           c1_count, c2_count, iterations);
}

/* Convert clustering result to sets */
void clustering_to_sets(NodeCoord *coords, long node_count, Set *cluster0, Set *cluster1, Arena *arena) {
    long i;
    
    for (i = 0; i < node_count; i++) {
        if (coords[i].cluster == 0) {
            set_insert(cluster0, coords[i].name, 0);
        } else {
            set_insert(cluster1, coords[i].name, 0);
        }
    }
}

/* Find longest path between two nodes using BFS */
typedef struct {
    char nodes[64][8];  /* Path as sequence of nodes */
    long length;
} Path;

Path find_longest_path_bfs(Dict *graph, const char *start, const char *end, Arena *arena) {
    Arena temp_arena = arena_create(1 * mega_byte);
    Set visited = set_create(&temp_arena);
    Path result = {0};
    Path queue[1000];  /* Simple queue for BFS */
    long queue_start = 0, queue_end = 0;
    long i;
    
    /* Initialize with start node */
    strcpy(queue[0].nodes[0], start);
    queue[0].length = 1;
    queue_end = 1;
    
    while (queue_start < queue_end) {
        Path current = queue[queue_start++];
        const char *current_node = current.nodes[current.length - 1];
        
        /* If we reached the end, this is a valid path */
        if (strcmp(current_node, end) == 0) {
            if (current.length > result.length) {
                result = current;
            }
            continue;
        }
        
        /* Skip if we've been here before in this path */
        bool already_visited = false;
        for (i = 0; i < current.length - 1; i++) {
            if (strcmp(current.nodes[i], current_node) == 0) {
                already_visited = true;
                break;
            }
        }
        if (already_visited) continue;
        
        /* Explore neighbors */
        Set *connections = dict_find(graph, current_node, 0);
        if (connections && current.length < 32) {  /* Limit path length */
            SetItem *items = set_items(connections, &temp_arena);
            for (i = 0; i < connections->length; i++) {
                const char *neighbor = (char*)items[i].key.data;
                
                /* Add to queue if not already in current path */
                bool in_path = false;
                long j;
                for (j = 0; j < current.length; j++) {
                    if (strcmp(current.nodes[j], neighbor) == 0) {
                        in_path = true;
                        break;
                    }
                }
                
                if (!in_path && queue_end < 1000) {
                    Path new_path = current;
                    strcpy(new_path.nodes[new_path.length], neighbor);
                    new_path.length++;
                    queue[queue_end++] = new_path;
                }
            }
        }
    }
    
    arena_destroy(&temp_arena);
    return result;
}

/* Count frequency of edges in longest paths */
typedef struct {
    char node1[8];
    char node2[8];
    long frequency;
} EdgeFreq;

bool find_minimum_cut_longest_paths(Dict *graph, Arena *arena, long *network_sizes) {
    Arena temp_arena = arena_create(4 * mega_byte);
    Dict node_frequencies = dict_create(&temp_arena, sizeof(long));
    Dict edge_frequencies = dict_create(&temp_arena, sizeof(long));
    char **all_nodes;
    long node_count;
    long i, j;
    
    printf("Finding minimum cut using longest path intersection analysis...\n");
    
    /* Get all nodes */
    DictItem *items = dict_items(graph, &temp_arena);
    node_count = graph->length;
    all_nodes = (char**)arena_malloc(&temp_arena, node_count, sizeof(char*), sizeof(void*));
    
    for (i = 0; i < node_count; i++) {
        all_nodes[i] = (char*)items[i].key.data;
    }
    
    printf("Analyzing paths between %ld nodes...\n", node_count);
    
    /* Find longest paths and track node/edge frequencies */
    long paths_analyzed = 0;
    long meaningful_paths = 0;
    long max_paths = 500;  /* Increase the number of paths analyzed */
    for (i = 0; i < node_count && paths_analyzed < max_paths; i++) {
        for (j = i + 1; j < node_count && paths_analyzed < max_paths; j++) {
            Path longest = find_longest_path_bfs(graph, all_nodes[i], all_nodes[j], &temp_arena);
            
            if (longest.length > 2) {  /* Only consider meaningful paths */
                meaningful_paths++;
                
                /* Count nodes in this path */
                long node_idx;
                for (node_idx = 0; node_idx < longest.length; node_idx++) {
                    const char *node = longest.nodes[node_idx];
                    
                    /* Increment node frequency */
                    long *freq = (long*)dict_find(&node_frequencies, node, 0);
                    if (freq) {
                        long new_freq = *freq + 1;
                        dict_insert(&node_frequencies, node, 0, &new_freq);
                    } else {
                        long initial_freq = 1;
                        dict_insert(&node_frequencies, node, 0, &initial_freq);
                    }
                }
                
                /* Count edges in this path */
                long edge_idx;
                for (edge_idx = 0; edge_idx < longest.length - 1; edge_idx++) {
                    char edge_key[20];
                    const char *n1 = longest.nodes[edge_idx];
                    const char *n2 = longest.nodes[edge_idx + 1];
                    
                    /* Create consistent edge key (alphabetical order) */
                    if (strcmp(n1, n2) < 0) {
                        snprintf(edge_key, sizeof(edge_key), "%s-%s", n1, n2);
                    } else {
                        snprintf(edge_key, sizeof(edge_key), "%s-%s", n2, n1);
                    }
                    
                    /* Increment edge frequency */
                    long *freq = (long*)dict_find(&edge_frequencies, edge_key, 0);
                    if (freq) {
                        long new_freq = *freq + 1;
                        dict_insert(&edge_frequencies, edge_key, 0, &new_freq);
                    } else {
                        long initial_freq = 1;
                        dict_insert(&edge_frequencies, edge_key, 0, &initial_freq);
                    }
                }
                
                if (meaningful_paths % 20 == 0) {
                    printf("Analyzed %ld meaningful paths (length %ld: %s -> %s)\n", 
                           meaningful_paths, longest.length, all_nodes[i], all_nodes[j]);
                }
            }
            paths_analyzed++;
        }
    }
    
    printf("Total paths analyzed: %ld, meaningful paths: %ld\n", paths_analyzed, meaningful_paths);
    
    /* Find most frequent nodes (bottlenecks) */
    printf("\nMost frequent nodes in longest paths:\n");
    DictItem *node_items = dict_items(&node_frequencies, &temp_arena);
    
    /* Sort nodes by frequency */
    for (i = 0; i < node_frequencies.length - 1; i++) {
        for (j = i + 1; j < node_frequencies.length; j++) {
            long freq_i = *(long*)node_items[i].data;
            long freq_j = *(long*)node_items[j].data;
            if (freq_j > freq_i) {
                DictItem temp = node_items[i];
                node_items[i] = node_items[j];
                node_items[j] = temp;
            }
        }
    }
    
    /* Show top bottleneck nodes */
    long top_nodes = node_frequencies.length < 10 ? node_frequencies.length : 10;
    for (i = 0; i < top_nodes; i++) {
        const char *node = (char*)node_items[i].key.data;
        long frequency = *(long*)node_items[i].data;
        printf("  %s: %ld occurrences\n", node, frequency);
    }
    
    /* Now focus on edges between the most frequent nodes */
    printf("\nLooking for edges between bottleneck nodes...\n");
    
    /* Get the top 6-8 most frequent nodes (likely to be bottlenecks) */
    long bottleneck_count = node_frequencies.length < 8 ? node_frequencies.length : 8;
    char bottleneck_nodes[8][8];
    for (i = 0; i < bottleneck_count; i++) {
        strcpy(bottleneck_nodes[i], (char*)node_items[i].key.data);
    }
    
    /* Find edges between bottleneck nodes and prioritize them */
    DictItem *edge_items = dict_items(&edge_frequencies, &temp_arena);
    EdgeFreq *sorted_edges = (EdgeFreq*)arena_malloc(&temp_arena, edge_frequencies.length, sizeof(EdgeFreq), sizeof(void*));
    
    for (i = 0; i < edge_frequencies.length; i++) {
        const char *edge_key = (char*)edge_items[i].key.data;
        long frequency = *(long*)edge_items[i].data;
        
        /* Parse edge key back to nodes */
        char *dash = strchr(edge_key, '-');
        if (dash) {
            strncpy(sorted_edges[i].node1, edge_key, dash - edge_key);
            sorted_edges[i].node1[dash - edge_key] = '\0';
            strcpy(sorted_edges[i].node2, dash + 1);
            sorted_edges[i].frequency = frequency;
            
            /* Boost frequency if both nodes are bottlenecks */
            bool node1_is_bottleneck = false, node2_is_bottleneck = false;
            long k;
            for (k = 0; k < bottleneck_count; k++) {
                if (strcmp(sorted_edges[i].node1, bottleneck_nodes[k]) == 0) {
                    node1_is_bottleneck = true;
                }
                if (strcmp(sorted_edges[i].node2, bottleneck_nodes[k]) == 0) {
                    node2_is_bottleneck = true;
                }
            }
            
            if (node1_is_bottleneck && node2_is_bottleneck) {
                sorted_edges[i].frequency += 100;  /* Boost inter-bottleneck edges */
                printf("  Boosted edge %s-%s (connects bottleneck nodes)\n", 
                       sorted_edges[i].node1, sorted_edges[i].node2);
            }
        }
    }
    
    /* Simple selection sort by frequency (descending) */
    for (i = 0; i < edge_frequencies.length - 1; i++) {
        long max_idx = i;
        for (j = i + 1; j < edge_frequencies.length; j++) {
            if (sorted_edges[j].frequency > sorted_edges[max_idx].frequency) {
                max_idx = j;
            }
        }
        if (max_idx != i) {
            EdgeFreq temp = sorted_edges[i];
            sorted_edges[i] = sorted_edges[max_idx];
            sorted_edges[max_idx] = temp;
        }
    }
    
    /* Show top bottleneck edges */
    printf("\nTop candidate edges for removal:\n");
    for (i = 0; i < 10 && i < edge_frequencies.length; i++) {
        printf("  %s-%s: %ld occurrences\n", 
               sorted_edges[i].node1, sorted_edges[i].node2, sorted_edges[i].frequency);
    }
    
    /* Try removing the top candidate edges - test multiple combinations */
    if (edge_frequencies.length >= 3) {
        printf("Testing removal of top candidate edge combinations...\n");
        
        /* Try the top 6 boosted edges in different combinations */
        long max_candidates = edge_frequencies.length < 6 ? edge_frequencies.length : 6;
        long i_edge, j_edge, k_edge;
        bool solution_found = false;
        
        for (i_edge = 0; i_edge < max_candidates - 2 && !solution_found; i_edge++) {
            for (j_edge = i_edge + 1; j_edge < max_candidates - 1 && !solution_found; j_edge++) {
                for (k_edge = j_edge + 1; k_edge < max_candidates && !solution_found; k_edge++) {
                    /* Only test combinations where all edges have high frequency (boosted) */
                    if (sorted_edges[i_edge].frequency > 50 && 
                        sorted_edges[j_edge].frequency > 50 && 
                        sorted_edges[k_edge].frequency > 50) {
                        
                        printf("Testing: %s-%s, %s-%s, %s-%s\n",
                               sorted_edges[i_edge].node1, sorted_edges[i_edge].node2,
                               sorted_edges[j_edge].node1, sorted_edges[j_edge].node2,
                               sorted_edges[k_edge].node1, sorted_edges[k_edge].node2);
                        
                        /* Remove the 3 edges */
                        remove_connection(graph, sorted_edges[i_edge].node1, sorted_edges[i_edge].node2);
                        remove_connection(graph, sorted_edges[j_edge].node1, sorted_edges[j_edge].node2);
                        remove_connection(graph, sorted_edges[k_edge].node1, sorted_edges[k_edge].node2);
                        
                        /* Count resulting networks */
                        Arena count_arena = arena_create(1 * mega_byte);
                        long *temp_network_sizes;
                        long network_count = count_networks(graph, &count_arena, &temp_network_sizes);
                        
                        if (network_count == 2) {
                            printf("SUCCESS! Found 2 networks.\n");
                            
                            /* Get network sizes */
                            network_sizes[0] = temp_network_sizes[0];
                            network_sizes[1] = temp_network_sizes[1];
                            
                            printf("Removed edges: %s-%s, %s-%s, %s-%s\n",
                                   sorted_edges[i_edge].node1, sorted_edges[i_edge].node2,
                                   sorted_edges[j_edge].node1, sorted_edges[j_edge].node2,
                                   sorted_edges[k_edge].node1, sorted_edges[k_edge].node2);
                            printf("Network sizes: %ld and %ld\n", network_sizes[0], network_sizes[1]);
                            printf("Product: %ld\n", network_sizes[0] * network_sizes[1]);
                            
                            solution_found = true;
                            arena_destroy(&count_arena);
                            arena_destroy(&temp_arena);
                            return true;
                        } else {
                            printf("  -> Found %ld networks\n", network_count);
                            
                            /* Restore the edges */
                            add_connection(graph, arena, sorted_edges[i_edge].node1, sorted_edges[i_edge].node2);
                            add_connection(graph, arena, sorted_edges[j_edge].node1, sorted_edges[j_edge].node2);
                            add_connection(graph, arena, sorted_edges[k_edge].node1, sorted_edges[k_edge].node2);
                        }
                        
                        arena_destroy(&count_arena);
                    }
                }
            }
        }
        
        if (!solution_found) {
            printf("No solution found among top candidate combinations.\n");
        }
    }
    
    arena_destroy(&temp_arena);
    return false;
}

int main(int argc, char **argv)
{
    Arena arena = arena_create(16 * mega_byte);  /* Increased memory */
    Dict graph = dict_create(&arena, sizeof(Set));
    FILE *fd;
    char line[256];
    char key[4];
    char values_str[256];
    long value_count, i;
    char **values;
    long *network_sizes_before;
    long network_count_before;
    long network_sizes[2];
    
    const char *filename = (argc > 1) ? argv[1] : "day_25.txt";
    fd = fopen(filename, "r");

    if (!fd) {
        printf("Failed to open file: %s\n", filename);
        perror("Error details");
        return 1;
    }
    
    printf("Parsing graph connections from %s...\n", filename);
    
    while (fgets(line, sizeof(line), fd)) {
        /* Remove newline */
        line[strcspn(line, "\n")] = '\0';
        
        /* Parse line: "key: value1 value2 value3" */
        if (sscanf(line, "%3[^:]: %255[^\n]", key, values_str) == 2) {
            values = aoc_split_values(&arena, values_str, &value_count);
            
            printf("Key: %s -> ", key);
            
            /* Add bidirectional connections */
            for (i = 0; i < value_count; i++) {
                printf("%s ", values[i]);
                add_connection(&graph, &arena, key, values[i]);
            }
            printf("(%ld connections)\n", value_count);
        }
    }
    
    fclose(fd);
    
    printf("\nGraph summary:\n");
    printf("Total nodes: %ld\n", graph.length);
    
    /* Count networks before removing connections */
    network_count_before = count_networks(&graph, &arena, &network_sizes_before);
    
    printf("\nBefore removing connections:\n");
    printf("Number of networks: %ld\n", network_count_before);
    for (i = 0; i < network_count_before; i++) {
        printf("Network %ld: %ld nodes\n", i + 1, network_sizes_before[i]);
    }
    
    /* Find and remove the minimum cut using longest path analysis */
    if (find_minimum_cut_longest_paths(&graph, &arena, network_sizes)) {
        printf("Solution found!\n");
    } else {
        printf("No solution found.\n");
    }
    
    arena_destroy(&arena);
    return 0;
}