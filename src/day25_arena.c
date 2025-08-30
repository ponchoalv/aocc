#define AOC_IMPLEMENTATION
#include "aoc.h"
#define DICT_IMPLEMENTATION
#include "dict.h"
#define SET_IMPLEMENTATION
#include "set.h"
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <limits.h>

static const size_t KEY_SIZE = (4 * sizeof(char));

typedef struct {
    char *target_key;
    int capacity;
    int flow;
} Edge;

typedef struct {
    char key[4];
    Edge *edges;
    int edge_count;
    int edge_capacity;
    bool visited;
    char *parent_key;
} Vertex;

typedef struct {
    Dict vertices;
    Arena *arena;
} Graph;

typedef struct {
    char **items;
    int front;
    int rear;
    int capacity;
} Queue;

Graph graph_create(Arena *arena) {
    Graph g;
    g.vertices = dict_create(arena, sizeof(Vertex*));
    g.arena = arena;
    return g;
}

Vertex* graph_get_vertex(Graph *g, const char *key) {
    Vertex **vertex_ptr = dict_find(&g->vertices, key, KEY_SIZE);
    if (vertex_ptr) {
        return *vertex_ptr;
    }
    
    Vertex *vertex = arena_malloc(g->arena, 1, sizeof(Vertex), 8);
    strncpy(vertex->key, key, 3);
    vertex->key[3] = '\0';
    vertex->edges = NULL;
    vertex->edge_count = 0;
    vertex->edge_capacity = 0;
    vertex->visited = false;
    vertex->parent_key = NULL;
    
    dict_insert(&g->vertices, key, KEY_SIZE, &vertex);
    return vertex;
}

void graph_add_edge(Graph *g, const char *from, const char *to, int capacity) {
    Vertex *from_vertex = graph_get_vertex(g, from);
    graph_get_vertex(g, to);
    
    if (from_vertex->edge_count >= from_vertex->edge_capacity) {
        int new_capacity = from_vertex->edge_capacity == 0 ? 4 : from_vertex->edge_capacity * 2;
        Edge *new_edges = arena_malloc(g->arena, new_capacity, sizeof(Edge), 8);
        
        if (from_vertex->edges) {
            memcpy(new_edges, from_vertex->edges, from_vertex->edge_count * sizeof(Edge));
        }
        
        from_vertex->edges = new_edges;
        from_vertex->edge_capacity = new_capacity;
    }
    
    int i;
    for (i = 0; i < from_vertex->edge_count; i++) {
        if (strcmp(from_vertex->edges[i].target_key, to) == 0) {
            from_vertex->edges[i].capacity += capacity;
            return;
        }
    }
    
    Edge *edge = &from_vertex->edges[from_vertex->edge_count];
    edge->target_key = arena_malloc(g->arena, 4, sizeof(char), 1);
    strncpy(edge->target_key, to, 3);
    edge->target_key[3] = '\0';
    edge->capacity = capacity;
    edge->flow = 0;
    from_vertex->edge_count++;
}

Queue queue_create(Arena *arena, int capacity) {
    Queue q;
    q.items = arena_malloc(arena, capacity, sizeof(char*), 8);
    q.front = 0;
    q.rear = -1;
    q.capacity = capacity;
    return q;
}

bool queue_empty(Queue *q) {
    return q->rear < q->front;
}

void queue_enqueue(Queue *q, char *item) {
    if (q->rear < q->capacity - 1) {
        q->items[++q->rear] = item;
    }
}

char* queue_dequeue(Queue *q) {
    if (!queue_empty(q)) {
        return q->items[q->front++];
    }
    return NULL;
}

void graph_reset_search(Graph *g) {
    DictItem *items = dict_items(&g->vertices, g->arena);
    int i;
    for (i = 0; i < g->vertices.length; i++) {
        Vertex *vertex = *(Vertex**)items[i].data;
        vertex->visited = false;
        vertex->parent_key = NULL;
    }
}

bool bfs_find_path(Graph *g, char *source, const char *sink) {
    graph_reset_search(g);
    
    Queue queue = queue_create(g->arena, 1000);
    
    Vertex *source_vertex = graph_get_vertex(g, source);
    source_vertex->visited = true;
    
    queue_enqueue(&queue, source);
    
    while (!queue_empty(&queue)) {
        char *current_key = queue_dequeue(&queue);
        Vertex *current = graph_get_vertex(g, current_key);
        
        if (strcmp(current_key, sink) == 0) {
            return true;
        }
        
        int i;
        for (i = 0; i < current->edge_count; i++) {
            Edge *edge = &current->edges[i];
            Vertex *neighbor = graph_get_vertex(g, edge->target_key);
            
            if (!neighbor->visited && edge->capacity > edge->flow) {
                neighbor->visited = true;
                neighbor->parent_key = current_key;

                queue_enqueue(&queue, edge->target_key);
            }
        }
    }
    
    return false;
}

int find_path_flow(Graph *g, const char *source, const char *sink) {
    int min_flow = INT_MAX;

    const char *current_key = sink;
    while (strcmp(current_key, source) != 0) {
        Vertex *current = graph_get_vertex(g, current_key);
        Vertex *parent = graph_get_vertex(g, current->parent_key);
        
        int i;
        for (i = 0; i < parent->edge_count; i++) {
            Edge *edge = &parent->edges[i];
            if (strcmp(edge->target_key, current_key) == 0) {
                int available_capacity = edge->capacity - edge->flow;
                if (available_capacity < min_flow) {
                    min_flow = available_capacity;
                }
                break;
            }
        }

        current_key = current->parent_key;
    }
    
    return min_flow;
}

void update_path_flow(Graph *g, const char *source,char *sink, int flow) {
    char *current_key;
    current_key = sink;

    while (memcmp(current_key, source, KEY_SIZE) != 0) {
        Vertex *current = graph_get_vertex(g, current_key);
        Vertex *parent = graph_get_vertex(g, current->parent_key);
        
        int i;
        for (i = 0; i < parent->edge_count; i++) {
            Edge *edge = &parent->edges[i];
            if (memcmp(edge->target_key, current_key, KEY_SIZE) == 0) {
                edge->flow += flow;
                break;
            }
        }
        
        bool found_reverse = false;
        for (i = 0; i < current->edge_count; i++) {
            Edge *edge = &current->edges[i];
            if (memcmp(edge->target_key, current->parent_key, KEY_SIZE) == 0) {
                edge->flow -= flow;
                found_reverse = true;
                break;
            }
        }
        
        if (!found_reverse) {
            graph_add_edge(g, current_key, current->parent_key, 0);
            for (i = 0; i < current->edge_count; i++) {
                Edge *edge = &current->edges[i];
                if (memcmp(edge->target_key, current->parent_key, KEY_SIZE) == 0) {
                    edge->flow = -flow;
                    break;
                }
            }
        }
        
        current_key = current->parent_key;
    }
}

/* Ford-Fulkerson max flow algorithm */
int ford_fulkerson(Graph *g, char *source,char *sink) {
    int max_flow = 0;
    
    while (bfs_find_path(g, source, sink)) {
        int path_flow = find_path_flow(g, source, sink);
        update_path_flow(g, source, sink, path_flow);
        max_flow += path_flow;
    }
    
    return max_flow;
}

/* Find all vertices reachable from source in residual graph */
int count_reachable(Graph *g, char *source) {
    graph_reset_search(g);
    
    Queue queue = queue_create(g->arena, 1000);
    
    Vertex *source_vertex = graph_get_vertex(g, source);
    source_vertex->visited = true;
    
    queue_enqueue(&queue, source);
    
    int count = 1;
    
    while (!queue_empty(&queue)) {
        char *current_key = queue_dequeue(&queue);
        Vertex *current = graph_get_vertex(g, current_key);
        
        int i;
        for (i = 0; i < current->edge_count; i++) {
            Edge *edge = &current->edges[i];
            Vertex *neighbor = graph_get_vertex(g, edge->target_key);
            
            if (!neighbor->visited && edge->capacity > edge->flow) {
                neighbor->visited = true;
                count++;
                queue_enqueue(&queue, edge->target_key);
            }
        }
    }
    
    return count;
}

/* Find minimum cut by testing all vertex pairs */
long find_min_cut(Graph *g) {
    DictItem *items = dict_items(&g->vertices, g->arena);
    int vertex_count = g->vertices.length;
    int i, j, k, e;
    for (i = 0; i < vertex_count; i++) {
        for (j = i + 1; j < vertex_count; j++) {
            char *source = (*(Vertex**)items[i].data)->key;
            char *sink = (*(Vertex**)items[j].data)->key;
            
            for (k = 0; k < vertex_count; k++) {
                Vertex *vertex = *(Vertex**)items[k].data;
                for (e = 0; e < vertex->edge_count; e++) {
                    vertex->edges[e].flow = 0;
                }
            }
            
            int max_flow = ford_fulkerson(g, source, sink);
            
            if (max_flow == 3) {
                int reachable = count_reachable(g, source);
                int non_reachable = vertex_count - reachable;
                return (long)reachable * non_reachable;
            }
        }
    }
    
    return -1;
}

int main(int argc, char **argv) {
    Arena arena = arena_create(1000 * 1024 * 1024);
    Graph graph = graph_create(&arena);
    
    FILE *fd;
    char line[256];
    char key[4];
    char values_str[256];
    long value_count, i;
    char **values;
    
    const char *filename = (argc > 1) ? argv[1] : "day_25.txt";
    fd = fopen(filename, "r");
    
    if (!fd) {
        printf("Failed to open file: %s\n", filename);
        perror("Error details");
        return 1;
    }
    
    clock_t start = clock();
    
    while (fgets(line, sizeof(line), fd)) {
        if (sscanf(line, "%3s: %[^\n]", key, values_str) == 2) {
            values = aoc_split_values(&arena, values_str, &value_count);
            
            for (i = 0; i < value_count; i++) {
                graph_add_edge(&graph, key, values[i], 1);
                graph_add_edge(&graph, values[i], key, 1);
            }
        }
    }
    
    fclose(fd);
    
    long result = find_min_cut(&graph);
    
    clock_t end_time = clock();
    double elapsed_time = ((double)(end_time - start)) * 1000 / CLOCKS_PER_SEC;
    
    printf("Result: %ld\n", result);
    printf("Elapsed time: %.3f milliseconds\n", elapsed_time);
    
    arena_destroy(&arena);
    return 0;
}
