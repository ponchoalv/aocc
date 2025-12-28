#ifndef AOC_H_
#define AOC_H_
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/errno.h>
#include <assert.h>
#define ARENA_IMPLEMENTATION
#include "arena.h"
#define MAX_INPUT_FAILED 50
#define all_directions ((AOC_Vec2[]){{-1, 0}, {1, 0}, {0, -1}, {0, 1}})

typedef struct
{
  int c;
  int r;
  size_t count;
  size_t capacity;
  char *items;
} AOC_Grid;

typedef struct
{
  int r;
  int c;
} AOC_Vec2;

typedef struct
{
  int dr;
  int dc;
} AOC_Direction;


typedef struct
{
  size_t count;
  size_t capacity;
  size_t *items;
} AOC_Path_leghts;

typedef struct {
    AOC_Vec2 pos;
    size_t *neighbors;
    size_t *distances;
    size_t neighbor_count;
    size_t neighbor_capacity;
} AOC_Graph_Node;

typedef struct {
    AOC_Graph_Node *nodes;
    size_t count;
    size_t capacity;
} AOC_Contracted_Graph;

typedef size_t (*aoc_get_neighbours_fn)(const AOC_Grid *grid, AOC_Vec2 pos, const char *wall, const AOC_Vec2 *directions, const size_t dir_count, AOC_Vec2 *neighbours, void *user_data);

typedef struct
{
  aoc_get_neighbours_fn get_neighbours; /* Custom neighbor function */
  const char *wall_chars;               /* Characters considered as walls */
  const AOC_Vec2 *directions;           /* Available movement directions */
  size_t direction_count;               /* Number of directions */
  void *user_data;                      /* User-defined data for neighbor function */
} AOC_PathfindConfig;

typedef struct AOC_QueueNode AOC_QueueNode;
typedef struct AOC_Queue AOC_Queue;

struct AOC_QueueNode
{
  char tile;
  AOC_Vec2 pos;
  AOC_QueueNode *next;
};

struct AOC_Queue
{
  AOC_QueueNode *head;
  AOC_QueueNode *tail;
  size_t size;
};

/* AOC GRID FUNCTIONS */
/* TODO: use an arean allocator for the grid */
AOC_Grid aoc_grid_create(int r, int c, char elem);
int aoc_parse_grid_from_input(AOC_Grid *grid, const char *input, Arena *arena);
bool aoc_grid_append(AOC_Grid *grid, const char elem, Arena *arena);
char aoc_grid_set(AOC_Grid *grid, int r, int c, char chr);
void aoc_grid_destroy(AOC_Grid *grid);
bool aoc_grid_get_at(const AOC_Grid *grid, const int r, const int c, char *out);
void aoc_grid_print(const AOC_Grid *grid);
bool aoc_grid_find(const AOC_Grid *grid, char chr, AOC_Vec2 *out);
bool aoc_grid_find_at_row(const AOC_Grid *grid, int r, const char chr, AOC_Vec2 *out);
size_t aoc_walkable_neighbors_count(const AOC_Grid *grid, AOC_Vec2 pos);

/* Generic pathfinding function */
size_t aoc_grid_paths_find(AOC_Grid *grid, AOC_Vec2 start, AOC_Vec2 end, const AOC_PathfindConfig *config, AOC_Path_leghts *out, Arena *arena);

/* Built-in neighbor functions */
size_t aoc_get_neighbours_basic(const AOC_Grid *grid, AOC_Vec2 pos, const char *wall, const AOC_Vec2 *directions, const size_t dir_count, AOC_Vec2 *neighbours, void *user_data);

/* Contracted graph functions */
AOC_Contracted_Graph aoc_contracted_build_from_grid(const AOC_Grid *grid, AOC_Vec2 start, AOC_Vec2 end, Arena *arena);
size_t aoc_contracted_find_pos_index(const AOC_Contracted_Graph *graph, AOC_Vec2 pos);
size_t aoc_contracted_dfs(const AOC_Contracted_Graph *graph, size_t current_node, size_t target_node, bool *visited, size_t current_length, size_t *best_global);

/* String utility functions */
char** aoc_split_values(Arena *arena, const char *values_str, long *count);

/* AOC QUEUE FUNCTIONS */
void aoc_queue_init(AOC_Queue *queue);
AOC_QueueNode *aoc_queue_pop(AOC_Queue *queue);
AOC_QueueNode *aoc_queue_peek(const AOC_Queue *queue);
size_t aoc_queue_size(const AOC_Queue *queue);
bool aoc_queue_is_empty(const AOC_Queue *queue);
void aoc_queue_push(AOC_Queue *queue, AOC_QueueNode *node);

/* memory management */
static const long mega_byte = 1 << 20;
/* C89 compatible macros - use default alignment for portability */
#define malloc(A, P, N) arena_malloc(A, N, sizeof(*(P)), sizeof(void*))
/* #define calloc(A, P, N) arena_calloc(A, N, sizeof(*(P)), sizeof(void*)) */
#define realloc(A, P, N) arena_realloc(A, P, N, sizeof(*(P)), sizeof(void*))
#define memdup(A, P, N) arena_memdup(A, P, N, sizeof(*(P)), sizeof(void*))
#define strdup(A, S) memdup(A, S, strlen(S) + 1)
#define strapp(A, S1, S2) strcat(realloc(A, S1, strlen(S1) + strlen(S2) + 1), S2)

/* Dynamic Array Implementation took it from https://github.com/tsoding/nob.h */
#ifndef AOC_DA_INIT_CAP
#define AOC_DA_INIT_CAP 256
#endif

#define aoc_da_reserve(da, expected_capacity, arena)                          \
  do {                                                                        \
    if ((expected_capacity) > (da)->capacity) {                               \
      if ((da)->capacity == 0) {                                              \
        (da)->capacity = AOC_DA_INIT_CAP;                                     \
      }                                                                       \
      while ((expected_capacity) > (da)->capacity) {                          \
        (da)->capacity *= 2;                                                  \
      }                                                                       \
      (da)->items =                                                           \
          realloc(arena, (da)->items, (da)->capacity * sizeof(*(da)->items)); \
      assert((da)->items != NULL && "No more ram for you");                   \
    }                                                                         \
  } while (0)


/* Append an item to a dynamic array */
#define aoc_da_append(da, item, arena)                                        \
  do {                                                                        \
    aoc_da_reserve((da), (da)->count + 1, arena);                             \
    (da)->items[(da)->count++] = (item);                                      \
  } while (0)

#define aoc_da_free(da) free((da).items)

/* Append several items to a dynamic array */
#define aoc_da_append_many(da, new_items, new_items_count, arena)             \
  do {                                                                        \
    aoc_da_reserve((da), (da)->count + (new_items_count), arena);             \
    memcpy((da)->items + (da)->count, (new_items),                            \
           (new_items_count) * sizeof(*(da)->items));                         \
    (da)->count += (new_items_count);                                         \
  } while (0)

#define aoc_da_resize(da, new_size, arena)                                    \
  do {                                                                        \
    aoc_da_reserve((da), new_size, arena);                                    \
    (da)->count = (new_size);                                                 \
  } while (0)

#define aoc_da_last(da)                                                       \
  (da)->items[(assert((da)->count > 0), (da)->count - 1)]

#define aoc_da_remove_unordered(da, i)                                        \
  do {                                                                        \
    size_t j = (i);                                                           \
    assert(j < (da)->count);                                                  \
    (da)->items[j] = (da)->items[--(da)->count];                              \
  } while (0)

#define aoc_da_shift(da, item)                                                \
do {                                                                          \
  assert((da)->count > 1);                                                    \
  item = (da)->items[0];                                                      \
  memmove((da)->items, &((da)->items[1]), sizeof(item) * --(da)->count);                     \
} while (0)                                                                   

/* Foreach over Dynamic Arrays. Example: */
/* ```c */
/* typedef struct { */
/*     int *items; */
/*     size_t count; */
/*     size_t capacity; */
/* } Numbers; */

/* Numbers xs = {0}; */

/* aoc_da_append(&xs, 69); */
/* aoc_da_append(&xs, 420); */
/* aoc_da_append(&xs, 1337); */
#define aoc_da_foreach(i, it, da) \
  for (i = 0, it = (da)->items[i]; i < (da)->count; i++, it = (da)->items[i])

#endif /* AOC_H_ */

#ifdef AOC_IMPLEMENTATION
AOC_Grid aoc_grid_create(int r, int c, char elem) 
{
  AOC_Grid grid;
  grid.r = r;
  grid.c = c;
  grid.count = 0;
  grid.items = calloc(r * c, sizeof(elem));
  memset(grid.items, elem, r * c);
  return grid;
}

int aoc_parse_grid_from_input(AOC_Grid *grid, const char *input, Arena *arena)
{
  int result = 0;

  FILE *fd = fopen(input, "r");
  if (!fd)
  {
    char msg[MAX_INPUT_FAILED] = "failed to open input file ";
    strncat(msg, input, MAX_INPUT_FAILED - strlen(msg) - 1);
    perror(msg);
    result = errno;
    goto clean;
  }

  char current;
  size_t char_count = 0;
  while ((current = fgetc(fd)) != EOF)
  {
    if (current != '\n')
    {
      aoc_grid_append(grid, current, arena);
      char_count++;
    }
    else
    {
      grid->r++;
      grid->c = char_count;
      char_count = 0;
    }
  }

clean:
  if (fd)
  {
    fclose(fd);
  }
  return result;
}

bool aoc_grid_append(AOC_Grid *grid, const char elem, Arena *arena)
{
  if (grid->count >= grid->capacity)
  {
    size_t new_capacity = grid->capacity ? grid->capacity * 2 : AOC_DA_INIT_CAP;
    
    char *tmp = realloc(arena, grid->items, new_capacity);
    if (!tmp)
    {
      printf("ERROR: Grid allocation failed! arena=%p, items=%p, new_capacity=%zu\n",
             (void*)arena, (void*)grid->items, new_capacity);
      return false;
    }
    grid->items = tmp;
    grid->capacity = new_capacity;
  }
  
  grid->items[grid->count] = elem;
  grid->count++;
  return true;
}

char aoc_grid_set(AOC_Grid *grid, int r, int c, char chr) {
  if (grid->r <= r || grid->c <= c)
  {
    return 0;
  }
  char old = grid->items[(r * grid->c) + c];
  grid->items[(r * grid->c) + c] = chr;
  return old;
}

void aoc_grid_destroy(AOC_Grid *grid) { 
  /* Arena memory is freed when arena is destroyed, no individual free needed */
  (void)grid;
}

bool aoc_grid_get_at(const AOC_Grid *grid, const int r, const int c, char *out)
{
  if (grid->r <= r || grid->c <= c)
  {
#ifndef NDEBUG
    printf("[DEBUG] r:%d c:%d one of both of them is/are invalid.\n", r, c);
#endif
    return false;
  }

  *out = grid->items[(r * grid->c) + c];
  return true;
}

void aoc_grid_print(const AOC_Grid *grid)
{
  int r = 0;
  int c = 0;
  char found;
  for (r = 0; r < grid->r; r++)
  {
    for (c = 0; c < grid->c; c++)
    {
      if (aoc_grid_get_at(grid, r, c, &found))
      {
        putchar(found);
      }
    }
    putchar('\n');
  }
}

bool aoc_grid_find(const AOC_Grid *grid, const char chr, AOC_Vec2 *out)
{
  int r = 0;
  for (r = 0; r < grid->r; r++)
  {
    if (aoc_grid_find_at_row(grid, r, chr, out))
    {
      return true;
    }
  }
  return false;
}

bool aoc_grid_find_at_row(const AOC_Grid *grid, int r, const char chr, AOC_Vec2 *out)
{
  int c = 0;
  for (c = 0; c < grid->c; c++)
  {
    if (grid->items[(r * grid->c) + c] == chr)
    {
      *out = (AOC_Vec2){r, c};
      return true;
    }
  }
  return false;
}

size_t aoc_get_neighbours_basic(const AOC_Grid *grid, AOC_Vec2 pos, const char *wall, const AOC_Vec2 *directions, const size_t dir_count, AOC_Vec2 *neighbours, void *user_data)
{
  (void)user_data; /* Unused parameter */
  if (!grid || !neighbours)
    return 0;
  size_t n = 0;
  char cell;
  size_t i;
  for (i = 0; i < dir_count; i++)
  {
    int new_r = pos.r + directions[i].r;
    int new_c = pos.c + directions[i].c;
    
    if (new_r < 0 || new_r >= grid->r || new_c < 0 || new_c >= grid->c)
      continue;
      
    AOC_Vec2 new_pos = {new_r, new_c};
    
    if (aoc_grid_get_at(grid, new_pos.r, new_pos.c, &cell) && (strchr(wall, cell) == NULL))
    {
      if (n >= dir_count)
      {
        fprintf(stderr, "Error: Too many neighbours found.\n");
        return 0;
      }
      neighbours[n++] = new_pos;
    }
  }

  return n;
}

static void aoc_dfs_all_paths(AOC_Grid *grid, AOC_Vec2 current, AOC_Vec2 end, size_t path_len, AOC_Path_leghts *all_paths, size_t *path_count, const AOC_PathfindConfig *config, Arena *arena)
{
  if (current.r == end.r && current.c == end.c)
  {

    #ifdef NDEBUG
    size_t str_len = 100;
    char *path_str = malloc(arena, path_str, 100);
    if (path_str)
    {
      snprintf(path_str, str_len, "Length: %zu steps", path_len);
      printf("Found path: %s\n", path_str);
      aoc_grid_print(grid);
    }
    #endif
    aoc_da_append(all_paths, path_len, arena);

    return;
  }
  
  char original = aoc_grid_set(grid, current.r, current.c, 'O');
  
  AOC_Vec2 neighbors[4];
  size_t neighbor_count = config->get_neighbours(grid, current, config->wall_chars, config->directions, config->direction_count, neighbors, config->user_data);
  
  size_t i;
  for (i = 0; i < neighbor_count; i++)
  {
    aoc_dfs_all_paths(grid, neighbors[i], end, path_len + 1, all_paths, path_count, config, arena);
  }
  
  aoc_grid_set(grid, current.r, current.c, original);
}

size_t aoc_grid_paths_find(AOC_Grid *grid, AOC_Vec2 start, AOC_Vec2 end, const AOC_PathfindConfig *config, AOC_Path_leghts *out, Arena *arena)
{
  if (!grid || !out || !config)
  {
    return 0;
  }
  
  size_t path_count = 0;
  
  aoc_dfs_all_paths(grid, start, end, 0, out, &path_count, config, arena);
  
  return path_count;
}

size_t aoc_walkable_neighbors_count(const AOC_Grid *grid, AOC_Vec2 pos) {
    size_t count = 0;
    size_t i;
    
    for (i = 0; i < 4; i++) {
        int new_r = pos.r + all_directions[i].r;
        int new_c = pos.c + all_directions[i].c;
        
        if (new_r >= 0 && new_r < grid->r && new_c >= 0 && new_c < grid->c) {
            char cell;
            if (aoc_grid_get_at(grid, new_r, new_c, &cell) && cell != '#') {
                count++;
            }
        }
    }
    return count;
}

size_t aoc_contracted_find_pos_index(const AOC_Contracted_Graph *graph, AOC_Vec2 pos) {
    size_t i;
    for (i = 0; i < graph->count; i++) {
        if (graph->nodes[i].pos.r == pos.r && graph->nodes[i].pos.c == pos.c) {
            return i;
        }
    }
    
    /* Not found */
    return SIZE_MAX;
}

/**
 * @brief Performs BFS to find shortest distance between two positions in a contracted graph context
 * 
 * This function implements a specialized breadth-first search algorithm designed for use in
 * contracted graph construction. It finds the shortest path distance between two positions
 * on a grid while respecting the constraints of the contracted graph structure.
 * 
 * Key behaviors:
 * - Stops exploration when encountering other key nodes (intersections) that aren't the target
 * - Only traverses through walkable cells (non-'#' characters)
 * - Uses shared arrays for memory efficiency during bulk distance calculations
 * - Resets the visited array before each search to ensure clean state
 * 
 * The function is specifically optimized for contracted graph building where you need to
 * compute direct distances between key nodes without going through other key nodes.
 * 
 * @param grid Pointer to the source grid containing the maze/pathfinding data
 * @param start Starting position for the BFS search
 * @param end Target position to reach
 * @param graph Pointer to the contracted graph (used to identify intermediate key nodes to avoid)
 * @param visited Pre-allocated boolean array for tracking visited cells (size: grid->r * grid->c)
 * @param queue Pre-allocated array used as BFS queue (size: grid->r * grid->c) 
 * @param distances Pre-allocated array for storing distances from start (size: grid->r * grid->c)
 * 
 * @return The shortest distance from start to end if a direct path exists, or 0 if no path found
 *         or if the path must go through another key node
 * 
 * @note This function modifies the visited and distances arrays but resets visited at the start
 * @note The queue array contents are undefined after the function returns
 * @note Uses 4-directional movement (up, down, left, right) defined in all_directions
 * 
 * @warning All array parameters must be pre-allocated with size grid->r * grid->c
 * @warning Null pointer checks are performed but caller should ensure valid pointers
 * 
 * @see aoc_contracted_build_from_grid() for the primary use case of this function
 * @see aoc_contracted_find_pos_index() for the key node detection mechanism
 */
static size_t aoc_contracted_distance(const AOC_Grid *grid, AOC_Vec2 start, AOC_Vec2 end, const AOC_Contracted_Graph *graph,
                                  bool *visited, AOC_Vec2 *queue, size_t *distances) {
    if (!grid || !graph || !visited || !queue || !distances) return 0;
    
    size_t queue_start = 0, queue_end = 0;
    size_t i, j;
    
    /* Reset visited array */
    for (i = 0; i < (size_t)(grid->r * grid->c); i++) {
        visited[i] = false;
    }
    
    /* Initialize */
    queue[queue_end++] = start;
    visited[start.r * grid->c + start.c] = true;
    distances[start.r * grid->c + start.c] = 0;
    
    while (queue_start < queue_end) {
        AOC_Vec2 current = queue[queue_start++];
        
        if (current.r == end.r && current.c == end.c) {
            return distances[current.r * grid->c + current.c];
        }
        
        /* If we hit another intersection (not start/end), stop this path */
        if (!((current.r == start.r && current.c == start.c) || (current.r == end.r && current.c == end.c))) {
            if (aoc_contracted_find_pos_index(graph, current) != SIZE_MAX) {
                continue;
            }
        }
        
        for (j = 0; j < 4; j++) {
            int new_r = current.r + all_directions[j].r;
            int new_c = current.c + all_directions[j].c;

            if (new_r >= 0 && new_r < grid->r && new_c >= 0 && new_c < grid->c) {
                int r = new_r;
                int c = new_c;
                char cell;

                /* TODO: implement an alternative to make more than '#' not walkable */
                if (!visited[r * grid->c + c] && aoc_grid_get_at(grid, r, c, &cell) && cell != '#') {
                    visited[r * grid->c + c] = true;
                    distances[r * grid->c + c] = distances[current.r * grid->c + current.c] + 1;
                    queue[queue_end++] = (AOC_Vec2){r, c};
                }
            }
        }
    }
    
    /* No path found */
    return 0;
}

/**
 * @brief Builds a contracted graph from a grid by identifying key nodes and their connections
 * 
 * This function creates a contracted representation of a grid-based maze or pathfinding problem
 * by identifying key points (start, end, and intersections with 3+ neighbors) and computing
 * the direct distances between them using BFS. This dramatically reduces the search space
 * for pathfinding algorithms like DFS.
 * 
 * The function performs the following steps:
 * 1. Allocates shared arrays for BFS operations to minimize memory usage
 * 2. Scans the entire grid to identify key nodes (start, end, intersections)
 * 3. For each key node, computes direct distances to all other reachable key nodes
 * 4. Builds an adjacency list representation of the contracted graph
 * 
 * @param grid Pointer to the source grid containing the maze/pathfinding data
 * @param start Starting position in the grid (will always be included as a key node)
 * @param end Ending position in the grid (will always be included as a key node)
 * @param arena Pointer to arena allocator for memory management
 * 
 * @return AOC_Contracted_Graph structure containing the contracted representation.
 *         Returns an empty graph (count=0) if allocation fails or no nodes are found.
 * 
 * @note This function uses shared BFS arrays to minimize memory allocations. For a 141x141 grid
 *       with 36 key nodes, this optimization reduces memory usage from ~2GB to ~10MB.
 * 
 * @note The function assumes '#' characters represent walls/obstacles in the grid.
 * 
 * @note Time complexity: O(N * K^2) where N is grid size and K is number of key nodes.
 *       Space complexity: O(N + K^2) for the shared arrays and adjacency lists.
 * 
 * @warning The caller must ensure the arena has sufficient memory for:
 *          - 3 shared arrays of size grid->r * grid->c
 *          - K nodes with K neighbors/distances each
 *          Typical requirement: ~10MB for large grids (141x141)
 */
AOC_Contracted_Graph aoc_contracted_build_from_grid(const AOC_Grid *grid, AOC_Vec2 start, AOC_Vec2 end, Arena *arena) {
    AOC_Contracted_Graph graph = {0};
    int r, c;

    bool *shared_visited = malloc(arena, shared_visited, grid->r * grid->c);
    AOC_Vec2 *shared_queue = malloc(arena, shared_queue, grid->r * grid->c);
    size_t *shared_distances = malloc(arena, shared_distances, grid->r * grid->c);
    
    if (!shared_visited || !shared_queue || !shared_distances) {
        printf("Error: Failed to allocate shared BFS arrays\n");
        return graph;
    }
    
    for (r = 0; r < grid->r; r++) {
        for (c = 0; c < grid->c; c++) {
            AOC_Vec2 pos = {r, c};
            char cell;
            /* TODO: implement an alternative to make more than '#' not walkable */
            if (aoc_grid_get_at(grid, r, c, &cell) && cell != '#') {
                size_t neighbor_count = aoc_walkable_neighbors_count(grid, pos);
                if ((r == start.r && c == start.c) || 
                    (r == end.r && c == end.c) || 
                    neighbor_count >= 3) {
                    
                    AOC_Graph_Node node = {0};
                    node.pos = pos;
                    if (graph.count >= graph.capacity) {
                        graph.capacity = graph.capacity ? graph.capacity * 2 : 8;
                        graph.nodes = realloc(arena, graph.nodes, graph.capacity);
                    }
                    graph.nodes[graph.count++] = node;
                }
            }
        }
    }

    #ifdef NDEBUG
    printf("Graph contracted from %d cells to %zu nodes\n", grid->r * grid->c, graph.count);

    if (graph.count == 0) {
        printf("Error: No nodes found in contracted graph\n");
        return graph;
    }
    #endif
    
    /* For each node, find direct (straight lines) connections to other nodes */
    size_t i, j;
    for (i = 0; i < graph.count; i++) {
        if (!graph.nodes) {
            printf("Error: graph.nodes is NULL\n");
            return graph;
        }
        
        graph.nodes[i].neighbors = malloc(arena, graph.nodes[i].neighbors, graph.count);
        graph.nodes[i].distances = malloc(arena, graph.nodes[i].distances, graph.count);
        
        if (!graph.nodes[i].neighbors || !graph.nodes[i].distances) {
            printf("Error: Failed to allocate neighbors/distances for node %zu\n", i);
            return graph;
        }
        
        graph.nodes[i].neighbor_capacity = graph.count;
        graph.nodes[i].neighbor_count = 0;

        #ifdef NDEBUG
        printf("Finding connections for node %zu at (%d,%d)...\n", 
               i, graph.nodes[i].pos.r, graph.nodes[i].pos.c);
        #endif

        for (j = 0; j < graph.count; j++) {
            if (i != j) {
                size_t distance = aoc_contracted_distance(grid, graph.nodes[i].pos, graph.nodes[j].pos, &graph,
                                                     shared_visited, shared_queue, shared_distances);
                if (distance > 0) {
                    graph.nodes[i].neighbors[graph.nodes[i].neighbor_count] = j;
                    graph.nodes[i].distances[graph.nodes[i].neighbor_count] = distance;
                    graph.nodes[i].neighbor_count++;
                }
            }
        }
        #ifdef NDEBUG
        printf("Node %zu at (%d,%d) has %zu connections\n", 
               i, graph.nodes[i].pos.r, graph.nodes[i].pos.c, graph.nodes[i].neighbor_count);
        #endif
    }
    
    return graph;
}

size_t aoc_contracted_dfs(const AOC_Contracted_Graph *graph, size_t current_node, size_t target_node,
                                   bool *visited, size_t current_length, size_t *best_global) {
    size_t i;
    
    if (current_node == target_node) {
        if (current_length > *best_global) {
            *best_global = current_length;
            #ifdef NDEBUG
            printf("New best path found: %zu\n", current_length);
            #endif
        }
        return current_length;
    }
    
    visited[current_node] = true;
    
    for (i = 0; i < graph->nodes[current_node].neighbor_count; i++) {
        size_t neighbor = graph->nodes[current_node].neighbors[i];
        size_t distance = graph->nodes[current_node].distances[i];
        
        if (!visited[neighbor]) {
            aoc_contracted_dfs(graph, neighbor, target_node, visited,
                               current_length + distance, best_global);
        }
    }
    
    visited[current_node] = false;
    
    return *best_global;
}

char** aoc_split_values(Arena *arena, const char *values_str, long *count) {
    long len = strlen(values_str);
    char **values;
    char *value_buffer;
    long max_values = 16;
    long value_idx = 0;
    long i, value_start, value_len;
    
    values = arena_malloc(arena, max_values, sizeof(char*), sizeof(void*));
    
    i = 0;
    while (i < len) {
        /* Skip spaces */
        while (i < len && values_str[i] == ' ') {
            i++;
        }
        
        if (i >= len) break;
        
        /* Find value boundaries */
        value_start = i;
        while (i < len && values_str[i] != ' ') {
            i++;
        }
        value_len = i - value_start;
        
        if (value_len > 0) {
            /* Reallocate if needed */
            if (value_idx >= max_values) {
                max_values *= 2;
                values = arena_malloc(arena, max_values, sizeof(char*), sizeof(void*));
            }
            
            /* Copy value to arena-allocated buffer */
            value_buffer = arena_malloc(arena, value_len + 1, sizeof(char), 1);
            memcpy(value_buffer, values_str + value_start, value_len);
            value_buffer[value_len] = '\0';
            
            values[value_idx++] = value_buffer;
        }
    }
    
    *count = value_idx;
    return values;
}

/* // void aoc_queue_init(AOC_Queue *queue)
// {
//   queue->head = NULL;
//   queue->tail = NULL;
//   queue->size = 0;
// }

// AOC_QueueNode *aoc_queue_peek(const AOC_Queue *queue)
// {
//   if (queue->head == NULL)
//   {
//     return NULL;
//   }
//   return queue->head;
// }

// AOC_QueueNode *aoc_queue_pop(AOC_Queue *queue)
// {
//   if (queue->head == NULL)
//   {
//     return NULL;
//   }

//   AOC_QueueNode *node = queue->head;
//   queue->head = queue->head->next;
//   if (queue->head == NULL)
//   {
//     queue->tail = NULL;
//   }
//   queue->size--;
//   return node;
// }

// size_t aoc_queue_size(const AOC_Queue *queue)
// {
//   return queue->size;
// }

// bool aoc_queue_is_empty(const AOC_Queue *queue)
// {
//   return queue->size == 0;
// }

// void aoc_queue_push(AOC_Queue *queue, AOC_QueueNode *node)
// {
//   if (queue->tail)
//   {
//     queue->tail->next = node;
//   }
//   else
//   {
//     queue->head = node;
//   }
//   queue->tail = node;
//   queue->size++;
// }
 */
#endif /* AOC_IMPLEMENTATION */
