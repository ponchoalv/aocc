#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NODES 2000
#define MAX_EDGES 10000

typedef struct {
    char *name;
    int index;
} NodeMap;

typedef struct {
    int u;
    int v;
} Edge;

NodeMap node_map[MAX_NODES];
int node_count = 0;
Edge edges[MAX_EDGES];
int edge_count = 0;
int graph[MAX_NODES][MAX_NODES];
int degree[MAX_NODES];

int get_index(char *name) {
    int i;
    for (i = 0; i < node_count; i++) {
        if (strcmp(node_map[i].name, name) == 0) {
            return i;
        }
    }
    node_map[node_count].name = strdup(name);
    node_map[node_count].index = node_count;
    return node_count++;
}

void add_edge(int u, int v) {
    graph[u][v] = 1;
    graph[v][u] = 1;
    edges[edge_count].u = u;
    edges[edge_count].v = v;
    edge_count++;
    degree[u]++;
    degree[v]++;
}

void parse_input() {
    char line[1000];
    while (fgets(line, sizeof(line), stdin)) {
        if (line[0] == '\n') continue;
        char *token = strtok(line, ": \n");
        char *from = token;
        int u = get_index(from);
        token = strtok(NULL, " \n");
        while (token != NULL) {
            int v = get_index(token);
            add_edge(u, v);
            token = strtok(NULL, " \n");
        }
    }
}

int contract_nodes(int n, int *super_node_size) {
    int temp_graph[MAX_NODES][MAX_NODES];
    int temp_degree[MAX_NODES];
    int super_node_count = n;
    int i = 0;
    int j = 0;

    for (i = 0; i < n; i++) {
        super_node_size[i] = 1;
        temp_degree[i] = degree[i];
        for (j = 0; j < n; j++) {
            temp_graph[i][j] = graph[i][j];
        }
    }

    int in_component[MAX_NODES];
    for (i = 0; i < n; i++) in_component[i] = i;

    while (super_node_count > 2) {
        int e = rand() % edge_count;
        int u = edges[e].u;
        int v = edges[e].v;

        if (temp_graph[u][v] == 0) continue;

        int super_u = in_component[u];
        int super_v = in_component[v];

        if (super_u == super_v) continue;

        super_node_size[super_u] += super_node_size[super_v];

        for (i = 0; i < n; i++) {
            if (in_component[i] == super_v) {
                in_component[i] = super_u;
            }
            if (temp_graph[super_v][i] > 0 && i != super_u) {
                temp_graph[super_u][i] += temp_graph[super_v][i];
                temp_graph[i][super_u] = temp_graph[super_u][i];
            }
            temp_graph[super_v][i] = 0;
            temp_graph[i][super_v] = 0;
        }
        super_node_count--;
    }

    int cut_size = 0;
    for (i = 0; i < n; i++) {
        for (j = i+1; j < n; j++) {
            if (in_component[i] != in_component[j] && temp_graph[i][j] > 0) {
                cut_size += temp_graph[i][j];
            }
        }
    }
    return cut_size;
}

int main() {
    srand(time(0));
    parse_input();
    int n = node_count;
    int super_node_size[n];

    int cut_size = 0;
    int comp1_size = 0, comp2_size = 0;
    while (cut_size != 3) {
        cut_size = contract_nodes(n, super_node_size);
        if (cut_size == 3) {
            int comp1_index = -1;
            int i = 0;
            for (i = 0; i < n; i++) {
                if (comp1_index == -1) {
                    comp1_index = super_node_size[i];
                } else {
                    comp2_size = super_node_size[i];
                }
            }
            comp1_size = comp1_index;
        }
    }

    printf("%d\n", comp1_size * comp2_size);
    return 0;
}