#define AOC_IMPLEMENTATION
#include "aoc.h"
#include <time.h>

/* Helper function to check if movement direction is allowed on a slope */
static bool aoc_can_move_on_slope(char tile, AOC_Direction move_dir)
{
  switch (tile)
  {
    case '>': return move_dir.dr == 0 && move_dir.dc == 1;  /* Right only */
    case '<': return move_dir.dr == 0 && move_dir.dc == -1; /* Left only */
    case '^': return move_dir.dr == -1 && move_dir.dc == 0; /* Up only */
    case 'v': return move_dir.dr == 1 && move_dir.dc == 0;  /* Down only */
    case '.': return true; /* Free movement on open ground */
    case '#': return false; /* Walls block movement */
    default: return true; /* Allow movement on other tiles */
  }
}

/* Slope-aware neighbor function */
static size_t aoc_get_neighbours_with_slopes(const AOC_Grid *grid, AOC_Vec2 pos, const char *wall, const AOC_Vec2 *directions, const size_t dir_count, AOC_Vec2 *neighbours, void *user_data)
{
  (void)user_data; /* Unused parameter */
  if (!grid || !neighbours)
    return 0;
  size_t n = 0;
  char cell;
  size_t i = 0;
  AOC_Vec2 new_pos;
  AOC_Direction move_dir;
  
  for (i = 0; i < dir_count; i++)
  {
    /* Calculate new position */
    int new_r = (int)pos.r + (int)directions[i].r;
    int new_c = (int)pos.c + (int)directions[i].c;
    
    /* Check bounds */
    if (new_r < 0 || new_r >= (int)grid->r || new_c < 0 || new_c >= (int)grid->c)
      continue;
      
    new_pos.r = (size_t)new_r;
    new_pos.c = (size_t)new_c;
    
    if (aoc_grid_get_at(grid, new_pos.r, new_pos.c, &cell) && (strchr(wall, cell) == NULL))
    {
      /* Check if movement direction is allowed on the target tile */
      move_dir.dr = (int)directions[i].r;
      move_dir.dc = (int)directions[i].c;
      if (aoc_can_move_on_slope(cell, move_dir))
      {
        if (n >= dir_count)
        {
          fprintf(stderr, "Error: Too many neighbours found.\n");
          return 0;
        }
        neighbours[n++] = new_pos;
      }
    }
  }

  return n;
}

/* Graph contraction structures and functions */
typedef struct {
    AOC_Vec2 pos;
    size_t *neighbors;  /* indices into nodes array */
    size_t *distances;  /* distances to each neighbor */
    size_t neighbor_count;
    size_t neighbor_capacity;
} GraphNode;

typedef struct {
    GraphNode *nodes;
    size_t count;
    size_t capacity;
} ContractedGraph;

static size_t count_walkable_neighbors(const AOC_Grid *grid, AOC_Vec2 pos) {
    size_t count = 0;
    AOC_Vec2 dirs[4] = {{0,1}, {1,0}, {0,-1}, {-1,0}};
    size_t i;
    
    for (i = 0; i < 4; i++) {
        int new_r = (int)pos.r + (int)dirs[i].r;
        int new_c = (int)pos.c + (int)dirs[i].c;
        
        if (new_r >= 0 && new_r < (int)grid->r && new_c >= 0 && new_c < (int)grid->c) {
            char cell;
            if (aoc_grid_get_at(grid, (size_t)new_r, (size_t)new_c, &cell) && cell != '#') {
                count++;
            }
        }
    }
    return count;
}

static size_t find_node_index(const ContractedGraph *graph, AOC_Vec2 pos) {
    size_t i;
    for (i = 0; i < graph->count; i++) {
        if (graph->nodes[i].pos.r == pos.r && graph->nodes[i].pos.c == pos.c) {
            return i;
        }
    }
    return SIZE_MAX;  /* Not found */
}

static size_t bfs_distance_shared(const AOC_Grid *grid, AOC_Vec2 start, AOC_Vec2 end, const ContractedGraph *graph,
                                  bool *visited, AOC_Vec2 *queue, size_t *distances) {
    if (!grid || !graph || !visited || !queue || !distances) return 0;
    
    size_t queue_start = 0, queue_end = 0;
    AOC_Vec2 dirs[4] = {{0,1}, {1,0}, {0,-1}, {-1,0}};
    size_t i, j;
    
    /* Reset visited array */
    for (i = 0; i < grid->r * grid->c; i++) {
        visited[i] = false;
    }
    
    /* Initialize */
    queue[queue_end++] = start;
    visited[start.r * grid->c + start.c] = true;
    distances[start.r * grid->c + start.c] = 0;
    
    while (queue_start < queue_end) {
        AOC_Vec2 current = queue[queue_start++];
        
        /* If we reached the end */
        if (current.r == end.r && current.c == end.c) {
            return distances[current.r * grid->c + current.c];
        }
        
        /* If we hit another intersection (not start/end), stop this path */
        if (!((current.r == start.r && current.c == start.c) || (current.r == end.r && current.c == end.c))) {
            if (find_node_index(graph, current) != SIZE_MAX) {
                continue;
            }
        }
        
        /* Explore neighbors */
        for (j = 0; j < 4; j++) {
            int new_r = (int)current.r + (int)dirs[j].r;
            int new_c = (int)current.c + (int)dirs[j].c;
            
            if (new_r >= 0 && new_r < (int)grid->r && new_c >= 0 && new_c < (int)grid->c) {
                size_t r = (size_t)new_r;
                size_t c = (size_t)new_c;
                char cell;
                
                if (!visited[r * grid->c + c] && aoc_grid_get_at(grid, r, c, &cell) && cell != '#') {
                    visited[r * grid->c + c] = true;
                    distances[r * grid->c + c] = distances[current.r * grid->c + current.c] + 1;
                    queue[queue_end++] = (AOC_Vec2){r, c};
                }
            }
        }
    }
    
    return 0;  /* No path found */
}

static ContractedGraph build_contracted_graph(const AOC_Grid *grid, AOC_Vec2 start, AOC_Vec2 end, Arena *arena) {
    ContractedGraph graph = {0};
    size_t r, c;
    
    /* Allocate shared BFS arrays once for all distance calculations */
    bool *shared_visited = malloc(arena, shared_visited, grid->r * grid->c);
    AOC_Vec2 *shared_queue = malloc(arena, shared_queue, grid->r * grid->c);
    size_t *shared_distances = malloc(arena, shared_distances, grid->r * grid->c);
    
    if (!shared_visited || !shared_queue || !shared_distances) {
        printf("Error: Failed to allocate shared BFS arrays\n");
        return graph;
    }
    
    /* Find all key points: start, end, and intersections (3+ neighbors) */
    for (r = 0; r < grid->r; r++) {
        for (c = 0; c < grid->c; c++) {
            AOC_Vec2 pos = {r, c};
            char cell;
            if (aoc_grid_get_at(grid, r, c, &cell) && cell != '#') {
                size_t neighbor_count = count_walkable_neighbors(grid, pos);
                
                /* Add start, end, or intersections */
                if ((r == start.r && c == start.c) || 
                    (r == end.r && c == end.c) || 
                    neighbor_count >= 3) {
                    
                    GraphNode node = {0};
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
    
    printf("Graph contracted from %zu cells to %zu nodes\n", grid->r * grid->c, graph.count);
    
    if (graph.count == 0) {
        printf("Error: No nodes found in contracted graph\n");
        return graph;
    }
    
    /* For each node, find direct connections to other nodes */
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
        
        printf("Finding connections for node %zu at (%zu,%zu)...\n", 
               i, graph.nodes[i].pos.r, graph.nodes[i].pos.c);
        
        for (j = 0; j < graph.count; j++) {
            if (i != j) {
                size_t distance = bfs_distance_shared(grid, graph.nodes[i].pos, graph.nodes[j].pos, &graph, 
                                                     shared_visited, shared_queue, shared_distances);
                if (distance > 0) {
                    graph.nodes[i].neighbors[graph.nodes[i].neighbor_count] = j;
                    graph.nodes[i].distances[graph.nodes[i].neighbor_count] = distance;
                    graph.nodes[i].neighbor_count++;
                }
            }
        }
        printf("Node %zu at (%zu,%zu) has %zu connections\n", 
               i, graph.nodes[i].pos.r, graph.nodes[i].pos.c, graph.nodes[i].neighbor_count);
    }
    
    return graph;
}

static size_t dfs_contracted_graph(const ContractedGraph *graph, size_t current_node, size_t target_node,
                                   bool *visited, size_t current_length, size_t *best_global) {
    size_t i;
    
    /* Base case: reached target */
    if (current_node == target_node) {
        if (current_length > *best_global) {
            *best_global = current_length;
            printf("New best path found: %zu\n", current_length);
        }
        return current_length;
    }
    
    /* Mark current node as visited */
    visited[current_node] = true;
    
    /* Try all neighbors */
    for (i = 0; i < graph->nodes[current_node].neighbor_count; i++) {
        size_t neighbor = graph->nodes[current_node].neighbors[i];
        size_t distance = graph->nodes[current_node].distances[i];
        
        if (!visited[neighbor]) {
            dfs_contracted_graph(graph, neighbor, target_node, visited, 
                               current_length + distance, best_global);
        }
    }
    
    /* Backtrack */
    visited[current_node] = false;
    
    return *best_global;
}

/* DFS approach for part 2 - simple version without aggressive pruning */
static size_t dfs_longest_path(const AOC_Grid *grid, AOC_Vec2 current, AOC_Vec2 target, 
                               bool *visited, size_t current_length, size_t *best_global) {
    size_t r, c, i;
    AOC_Vec2 directions[4] = {{0,1}, {1,0}, {0,-1}, {-1,0}};
    char cell;
    
    /* Base case: reached target */
    if (current.r == target.r && current.c == target.c) {
        if (current_length > *best_global) {
            *best_global = current_length;
            printf("New best path found: %zu\n", current_length);
        }
        return current_length;
    }
    
    /* Mark current position as visited */
    visited[current.r * grid->c + current.c] = true;
    
    /* Try all four directions */
    for (i = 0; i < 4; i++) {
        int new_r = (int)current.r + (int)directions[i].r;
        int new_c = (int)current.c + (int)directions[i].c;
        
        /* Check bounds */
        if (new_r < 0 || new_r >= (int)grid->r || new_c < 0 || new_c >= (int)grid->c)
            continue;
            
        r = (size_t)new_r;
        c = (size_t)new_c;
        
        /* Check if walkable and not visited */
        if (aoc_grid_get_at(grid, r, c, &cell) && cell != '#' && !visited[r * grid->c + c]) {
            dfs_longest_path(grid, (AOC_Vec2){r, c}, target, visited, current_length + 1, best_global);
        }
    }
    
    /* Backtrack: unmark current position */
    visited[current.r * grid->c + current.c] = false;
    
    return *best_global;
}

int main() {
  Arena arena = arena_create(10 * mega_byte);  /* Test with just 10MB to see where it fails */
  int result = 0;
  AOC_Grid grid = {0};

  clock_t start = clock();
  result = aoc_parse_grid_from_input(&grid, "input_large.txt", &arena);

  if (result) {
    goto clean;
  }

  AOC_Vec2 start_pos = {0};
  aoc_grid_find(&grid, '.', &start_pos);
  printf("Start position: r:%zu, c:%zu\n", start_pos.r, start_pos.c);

  AOC_Vec2 dest_pos = {0};
  aoc_grid_find_at_row(&grid, grid.r - 1, '.', &dest_pos);
  printf("End position: r:%zu, c:%zu\n", dest_pos.r, dest_pos.c);
  
  printf("Grid size: %zu x %zu\n", grid.r, grid.c);

  clock_t stop = clock();
  double time_spent = (double)(stop - start) * 1000 / CLOCKS_PER_SEC;

  printf("Time spent reading input %f ms\n", time_spent);

  clock_t start_2 = clock();
  /* Configure pathfinding for slopes */
  AOC_PathfindConfig config = {
    .get_neighbours = aoc_get_neighbours_with_slopes,
    .wall_chars = "#O",
    .directions = all_directions,
    .direction_count = 4,
    .user_data = NULL
  };

  AOC_Path_leghts all_paths = {0};

  size_t count = aoc_grid_paths_find(&grid, start_pos, dest_pos, &config, &all_paths, &arena);

  printf("Found %zu paths:\n", count);

  size_t max_path = 0;
  size_t *it;
  for (it = all_paths.items; it < all_paths.items + all_paths.count; ++it) {
    if (*it > max_path) {
      max_path = *it;
    }
  }

  printf("Max path length: %zu\n", max_path);

  clock_t end_2 = clock();
  double time_spent_2 = (double)(end_2 - start_2) * 1000 / CLOCKS_PER_SEC;
  printf("Time spent solving %f ms\n", time_spent_2);
  /* aoc_da_free(all_paths); /\* Free the array of pointers *\/ */

  clock_t start_3 = clock();
  
  /* Part 2: Graph contraction approach for optimal performance */
  printf("\n--- Part 2: Without slope constraints (Graph Contraction) ---\n");
  
  printf("Building contracted graph...\n");
  ContractedGraph contracted = build_contracted_graph(&grid, start_pos, dest_pos, &arena);
  
  /* Find start and end node indices */
  size_t start_node = find_node_index(&contracted, start_pos);
  size_t end_node = find_node_index(&contracted, dest_pos);
  
  if (start_node == SIZE_MAX || end_node == SIZE_MAX) {
      printf("Error: Could not find start or end node in contracted graph\n");
      goto clean;
  }
  
  printf("Start node: %zu, End node: %zu\n", start_node, end_node);
  
  /* Create visited array for contracted graph DFS */
  bool *graph_visited = malloc(&arena, graph_visited, contracted.count);
  size_t k;
  for (k = 0; k < contracted.count; k++) {
      graph_visited[k] = false;
  }
  
  size_t best_contracted = 0;
  printf("Starting contracted graph DFS...\n");
  printf("Target answer: 6526\n");
  
  dfs_contracted_graph(&contracted, start_node, end_node, graph_visited, 0, &best_contracted);
  
  printf("Part 2 longest path (contracted): %zu\n", best_contracted);
  if (best_contracted == 6526) {
      printf("✅ Correct answer found!\n");
  } else {
      printf("❌ Answer %zu does not match expected 6526\n", best_contracted);
  }
  
  clock_t end_3 = clock();
  double time_spent_3 = (double)(end_3 - start_3) * 1000 / CLOCKS_PER_SEC;
  printf("Time spent on part 2: %f ms\n", time_spent_3);

clean:
  arena_destroy(&arena);
  return result;
}
