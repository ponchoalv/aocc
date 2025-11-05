#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#define MAX_NODES 26
#define MAX_WORKERS 2
#define BASE_TIME 0

typedef struct {
    int childs[MAX_NODES];
    int parents[MAX_NODES];
    size_t child_count;
    size_t parent_count;
    int parent_pending;
    bool visited;
    int work_time;
} Node;

int main() {
    Node nodes[MAX_NODES] = {0};
    size_t node_count = 0;
    int i;
    int j;

    FILE *fd = fopen("day_7_ex.txt", "r");
    char p, c;
    while (fscanf(fd, "Step %c must be finished before step %c can begin.\n",
                  &p, &c) != EOF) {
        nodes[p - 'A'].childs[c - 'A'] = 1;
        nodes[p - 'A'].child_count++;
        nodes[c - 'A'].parents[p - 'A'] = 1;
        nodes[c - 'A'].parent_pending++;
        nodes[c - 'A'].parent_count++;
        printf("p=%c c=%c\n", p, c);
    }

    size_t pending = 0;
    for (i = 0; i < MAX_NODES; i++) {
      if (nodes[i].child_count || nodes[i].parent_count) {
        pending++;
        nodes[i].work_time = BASE_TIME + (i + 1);
      }
    }

    printf("pending: %zu\n", pending);
    printf("part 1: ");
    int worker_time[MAX_WORKERS] = {0};
    while (pending) {
        for (i = 0; i < MAX_NODES; i++) {
            if (nodes[i].parent_count || nodes[i].child_count) {                
              if (nodes[i].parent_pending == 0 && !nodes[i].visited && nodes[i].work_time == 0) {
                printf("%c", 'A' + i);
                nodes[i].visited = true;
                for (j = 0; j < MAX_NODES; j++) {
                  if (nodes[i].childs[j]) {
                    nodes[j].parent_pending--;
                  }
                }
                pending--;
                break;
              }
            }
        }
    }
    printf("\n");

    fclose(fd);
    return 0;
}
