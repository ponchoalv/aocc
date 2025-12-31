#define AOC_IMPLEMENTATION
#include "../../libs/aoc.h"
#define DICT_IMPLEMENTATION
#include "../../libs/dict.h"
#define SET_IMPLEMENTATION
#include "../../libs/set.h"
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static const size_t KEY_SIZE = (4 * sizeof(char));

typedef struct Vertex Vertex;

typedef struct
{
  Vertex *target;
  int capacity;
  int flow;
} Edge;

struct Vertex
{
  char key[4];
  Edge *edges;
  int edge_count;
  int edge_capacity;
  unsigned int visit_gen;
  Vertex *parent;
};

typedef struct
{
  Dict vertices;
  Arena *arena;
  unsigned int bfs_gen;
} Graph;

typedef struct
{
  Vertex **items;
  int front;
  int rear;
  int capacity;
} Queue;

Graph graph_create(Arena *arena)
{
  Graph g;
  g.vertices = dict_create(arena, sizeof(Vertex *));
  g.arena = arena;
  g.bfs_gen = 0;
  return g;
}

Vertex *graph_get_vertex(Graph *g, const char *key)
{
  Vertex **vertex_ptr = dict_find(&g->vertices, key, KEY_SIZE);
  if (vertex_ptr)
  {
    return *vertex_ptr;
  }

  Vertex *vertex = arena_malloc(g->arena, 1, sizeof(Vertex), 8);
  strncpy(vertex->key, key, 3);
  vertex->key[3] = '\0';
  vertex->edges = NULL;
  vertex->edge_count = 0;
  vertex->edge_capacity = 0;
  vertex->visit_gen = 0;
  vertex->parent = NULL;

  dict_insert(&g->vertices, key, KEY_SIZE, &vertex);
  return vertex;
}

void graph_add_edge(Graph *g, const char *from, const char *to, int capacity)
{
  Vertex *from_vertex = graph_get_vertex(g, from);
  Vertex *to_vertex = graph_get_vertex(g, to);

  if (from_vertex->edge_count >= from_vertex->edge_capacity)
  {
    int new_capacity =
        from_vertex->edge_capacity == 0 ? 4 : from_vertex->edge_capacity * 2;
    Edge *new_edges = arena_malloc(g->arena, new_capacity, sizeof(Edge), 8);

    if (from_vertex->edges)
    {
      memcpy(new_edges, from_vertex->edges,
             from_vertex->edge_count * sizeof(Edge));
    }

    from_vertex->edges = new_edges;
    from_vertex->edge_capacity = new_capacity;
  }

  int i;
  for (i = 0; i < from_vertex->edge_count; i++)
  {
    if (from_vertex->edges[i].target == to_vertex)
    {
      from_vertex->edges[i].capacity += capacity;
      return;
    }
  }

  Edge *edge = &from_vertex->edges[from_vertex->edge_count];
  edge->target = to_vertex;
  edge->capacity = capacity;
  edge->flow = 0;
  from_vertex->edge_count++;
}

Queue queue_create(Arena *arena, int capacity)
{
  Queue q;
  q.items = arena_malloc(arena, capacity, sizeof(Vertex *), 8);
  q.front = 0;
  q.rear = -1;
  q.capacity = capacity;
  return q;
}

bool queue_empty(Queue *q) { return q->rear < q->front; }

void queue_enqueue(Queue *q, Vertex *item)
{
  if (q->rear < q->capacity - 1)
  {
    q->items[++q->rear] = item;
  }
}

Vertex *queue_dequeue(Queue *q)
{
  if (!queue_empty(q))
  {
    return q->items[q->front++];
  }
  return NULL;
}

static void graph_begin_bfs(Graph *g)
{
  g->bfs_gen++;
}

bool bfs_find_path(Graph *g, Vertex *source, Vertex *sink)
{
  graph_begin_bfs(g);

  Queue queue = queue_create(g->arena, g->vertices.length);

  source->visit_gen = g->bfs_gen;
  source->parent = NULL;
  queue_enqueue(&queue, source);

  while (!queue_empty(&queue))
  {
    Vertex *current = queue_dequeue(&queue);

    if (current == sink)
    {
      return true;
    }

    int i;
    for (i = 0; i < current->edge_count; i++)
    {
      Edge *edge = &current->edges[i];
      Vertex *neighbor = edge->target;

      if (neighbor->visit_gen != g->bfs_gen && edge->capacity > edge->flow)
      {
        neighbor->visit_gen = g->bfs_gen;
        neighbor->parent = current;
        queue_enqueue(&queue, neighbor);
      }
    }
  }

  return false;
}

int find_path_flow(Vertex *source, Vertex *sink)
{
  int min_flow = INT_MAX;
  Vertex *v;
  for (v = sink; v != source; v = v->parent)
  {
    Vertex *p = v->parent;
    int i;
    for (i = 0; i < p->edge_count; i++)
    {
      Edge *edge = &p->edges[i];
      if (edge->target == v)
      {
        int available_capacity = edge->capacity - edge->flow;
        if (available_capacity < min_flow)
        {
          min_flow = available_capacity;
        }
        break;
      }
    }
  }

  return min_flow;
}

void update_path_flow(Graph *g, Vertex *source, Vertex *sink, int flow)
{
  Vertex *v;
  for (v = sink; v != source; v = v->parent)
  {
    Vertex *p = v->parent;

    int i;
    for (i = 0; i < p->edge_count; i++)
    {
      Edge *edge = &p->edges[i];
      if (edge->target == v)
      {
        /* augment forward */
        edge->flow += flow;
        break;
      }
    }

    bool found_reverse = false;
    for (i = 0; i < v->edge_count; i++)
    {
      Edge *edge = &v->edges[i];
      if (edge->target == p)
      {
        /* reduce backward */
        edge->flow -= flow;
        found_reverse = true;
        break;
      }
    }

    if (!found_reverse)
    {
      /* create reverse edge with 0 capacity to track residual flow */
      graph_add_edge(g, v->key, p->key, 0);
      for (i = 0; i < v->edge_count; i++)
      {
        Edge *edge = &v->edges[i];
        if (edge->target == p)
        {
          edge->flow = -flow;
          break;
        }
      }
    }
  }
}

/* Ford-Fulkerson max flow algorithm */
int ford_fulkerson(Graph *g, Vertex *source, Vertex *sink)
{
  int max_flow = 0;

  while (bfs_find_path(g, source, sink))
  {
    int path_flow = find_path_flow(source, sink);
    update_path_flow(g, source, sink, path_flow);
    max_flow += path_flow;
  }

  return max_flow;
}

/* Find all vertices reachable from source in residual graph */
int count_reachable(Graph *g, Vertex *source)
{
  graph_begin_bfs(g);

  Queue queue = queue_create(g->arena, g->vertices.length);

  source->visit_gen = g->bfs_gen;
  queue_enqueue(&queue, source);

  int count = 1;

  while (!queue_empty(&queue))
  {
    Vertex *current = queue_dequeue(&queue);

    int i;
    for (i = 0; i < current->edge_count; i++)
    {
      Edge *edge = &current->edges[i];
      Vertex *neighbor = edge->target;

      if (neighbor->visit_gen != g->bfs_gen && edge->capacity > edge->flow)
      {
        neighbor->visit_gen = g->bfs_gen;
        count++;
        queue_enqueue(&queue, neighbor);
      }
    }
  }

  return count;
}

/* Find minimum cut by testing all vertex pairs */
long find_min_cut(Graph *g)
{
  DictItem *items = dict_items(&g->vertices, g->arena);
  int vertex_count = g->vertices.length;
  int i, j, k, e;
  for (i = 0; i < vertex_count; i++)
  {
    for (j = i + 1; j < vertex_count; j++)
    {
      Vertex *source = *(Vertex **)items[i].data;
      Vertex *sink = *(Vertex **)items[j].data;

      for (k = 0; k < vertex_count; k++)
      {
        Vertex *vertex = *(Vertex **)items[k].data;
        for (e = 0; e < vertex->edge_count; e++)
        {
          vertex->edges[e].flow = 0;
        }
      }

      int max_flow = ford_fulkerson(g, source, sink);

      if (max_flow == 3)
      {
        int reachable = count_reachable(g, source);
        int non_reachable = vertex_count - reachable;
        return (long)reachable * non_reachable;
      }
    }
  }

  return -1;
}

int main(int argc, char **argv)
{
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

  if (!fd)
  {
    printf("Failed to open file: %s\n", filename);
    perror("Error details");
    return 1;
  }

  clock_t start = clock();

  while (fgets(line, sizeof(line), fd))
  {
    if (sscanf(line, "%3s: %[^\n]", key, values_str) == 2)
    {
      values = aoc_split_values(values_str, &value_count, &arena);

      for (i = 0; i < value_count; i++)
      {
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
