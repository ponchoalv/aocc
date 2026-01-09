/* Advent of Code Template for day_23
 * Generated template for solving AoC problems
 * Keep this file C89 compatible!
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define AOC_IMPLEMENTATION
#include "../../../libs/aoc.h"

#define PCH_REALLOC(A, P, N) (realloc(A, P, N))
#define PCH_FREE(A, P) ((void)0)

// #define PCH_RING_INIT_CAP 16
#define PCH_DS_IMPLEMENTATION
#include "../../../libs/pch_ds.h"

/* Problem-specific data structures */
typedef struct
{
    /* TODO: Define your data structure here */
    int placeholder;
} ProblemData;

/* Function prototypes */
static int solve_part1(void);
static int solve_part2(FILE *file);
static void print_solution(int part1_result, int part2_result, double time_ms);

size_t aoc_get_neighbours_basic(const AOC_Grid *grid, AOC_Vec2 pos, const char *wall, const AOC_Vec2 *directions,
                                const size_t dir_count, AOC_Vec2 *neighbours, void *user_data)
{
    (void)user_data; /* Unused parameter */
    if (!grid || !neighbours)
        return 0;
    {
        size_t n = 0;
        char cell;
        size_t i;
        for (i = 0; i < dir_count; i++)
        {
            AOC_Vec2 new_pos;
            int new_r = pos.r + directions[i].r;
            int new_c = pos.c + directions[i].c;

            if (new_r < 0 || new_r >= grid->r || new_c < 0 || new_c >= grid->c)
                continue;

            new_pos.c = new_c;
            new_pos.r = new_r;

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
}

size_t aoc_walkable_neighbors_count(const AOC_Grid *grid, AOC_Vec2 pos)
{
    size_t count = 0;
    size_t i;
    int new_r;
    int new_c;

    for (i = 0; i < 4; i++)
    {
        new_r = pos.r + all_directions[i].r;
        new_c = pos.c + all_directions[i].c;

        if (new_r >= 0 && new_r < grid->r && new_c >= 0 && new_c < grid->c)
        {
            char cell;
            if (aoc_grid_get_at(grid, new_r, new_c, &cell) && cell != '#')
            {
                count++;
            }
        }
    }
    return count;
}

size_t aoc_contracted_find_pos_index(const AOC_Contracted_Graph *graph, AOC_Vec2 pos)
{
    size_t i;
    for (i = 0; i < graph->count; i++)
    {
        if (graph->nodes[i].pos.r == pos.r && graph->nodes[i].pos.c == pos.c)
        {
            return i;
        }
    }

    /* Not found */
    return SIZE_MAX;
}

/**
 * @brief Performs BFS to find shortest distance between two positions in a
 * contracted graph context
 *
 * This function implements a specialized breadth-first search algorithm
 * designed for use in contracted graph construction. It finds the shortest path
 * distance between two positions on a grid while respecting the constraints of
 * the contracted graph structure.
 *
 * Key behaviors:
 * - Stops exploration when encountering other key nodes (intersections) that
 * aren't the target
 * - Only traverses through walkable cells (non-'#' characters)
 * - Uses shared arrays for memory efficiency during bulk distance calculations
 * - Resets the visited array before each search to ensure clean state
 *
 * The function is specifically optimized for contracted graph building where
 * you need to compute direct distances between key nodes without going through
 * other key nodes.
 *
 * @param grid Pointer to the source grid containing the maze/pathfinding data
 * @param start Starting position for the BFS search
 * @param end Target position to reach
 * @param graph Pointer to the contracted graph (used to identify intermediate
 * key nodes to avoid)
 * @param visited Pre-allocated boolean array for tracking visited cells (size:
 * grid->r * grid->c)
 * @param queue Pre-allocated array used as BFS queue (size: grid->r * grid->c)
 * @param distances Pre-allocated array for storing distances from start (size:
 * grid->r * grid->c)
 *
 * @return The shortest distance from start to end if a direct path exists, or 0
 * if no path found or if the path must go through another key node
 *
 * @note This function modifies the visited and distances arrays but resets
 * visited at the start
 * @note The queue array contents are undefined after the function returns
 * @note Uses 4-directional movement (up, down, left, right) defined in
 * all_directions
 *
 * @warning All array parameters must be pre-allocated with size grid->r *
 * grid->c
 * @warning Null pointer checks are performed but caller should ensure valid
 * pointers
 *
 * @see aoc_contracted_build_from_grid() for the primary use case of this
 * function
 * @see aoc_contracted_find_pos_index() for the key node detection mechanism
 */
static size_t aoc_contracted_distance(const AOC_Grid *grid, AOC_Vec2 start, AOC_Vec2 end,
                                      const AOC_Contracted_Graph *graph, int *visited, AOC_Vec2 **queue,
                                      size_t *distances)
{
    size_t i, j;
    if (!grid || !graph || !visited || !queue || !distances)
        return 0;

    /* Reset visited array */
    for (i = 0; i < (size_t)(grid->r * grid->c); i++)
    {
        visited[i] = 0;
    }

    /* Initialize */
    renq(*queue, start);
    visited[start.r * grid->c + start.c] = 1;
    distances[start.r * grid->c + start.c] = 0;

    while (!rempty(*queue))
    {
        AOC_Vec2 current = rdeq(*queue);
        // printf("value current: (%d,%d)\n", current.c, current.r);
        if (current.r == end.r && current.c == end.c)
        {
            return distances[current.r * grid->c + current.c];
        }

        /* If we hit another intersection (not start/end), stop this path */
        if (!((current.r == start.r && current.c == start.c) || (current.r == end.r && current.c == end.c)))
        {
            if (aoc_contracted_find_pos_index(graph, current) != SIZE_MAX)
            {
                continue;
            }
        }

        for (j = 0; j < 4; j++)
        {
            int new_r = current.r + all_directions[j].r;
            int new_c = current.c + all_directions[j].c;

            if (new_r >= 0 && new_r < grid->r && new_c >= 0 && new_c < grid->c)
            {
                int r = new_r;
                int c = new_c;
                char cell;

                /* TODO: implement an alternative to make more than '#' not walkable */
                if (!visited[r * grid->c + c] && aoc_grid_get_at(grid, r, c, &cell) && cell != '#')
                {
                    {
                        AOC_Vec2 pos;
                        visited[r * grid->c + c] = 1;
                        distances[r * grid->c + c] = distances[current.r * grid->c + current.c] + 1;
                        pos.r = r;
                        pos.c = c;
                        renq(*queue, pos);
                    }
                }
            }
        }
    }

    /* No path found */
    return 0;
}

/**
 * @brief Builds a contracted graph from a grid by identifying key nodes and
 * their connections
 *
 * This function creates a contracted representation of a grid-based maze or
 * pathfinding problem by identifying key points (start, end, and intersections
 * with 3+ neighbors) and computing the direct distances between them using BFS.
 * This dramatically reduces the search space for pathfinding algorithms like
 * DFS.
 *
 * The function performs the following steps:
 * 1. Allocates shared arrays for BFS operations to minimize memory usage
 * 2. Scans the entire grid to identify key nodes (start, end, intersections)
 * 3. For each key node, computes direct distances to all other reachable key
 * nodes
 * 4. Builds an adjacency list representation of the contracted graph
 *
 * @param grid Pointer to the source grid containing the maze/pathfinding data
 * @param start Starting position in the grid (will always be included as a key
 * node)
 * @param end Ending position in the grid (will always be included as a key
 * node)
 * @param arena Pointer to arena allocator for memory management
 *
 * @return AOC_Contracted_Graph structure containing the contracted
 * representation. Returns an empty graph (count=0) if allocation fails or no
 * nodes are found.
 *
 * @note This function uses shared BFS arrays to minimize memory allocations.
 * For a 141x141 grid with 36 key nodes, this optimization reduces memory usage
 * from ~2GB to ~10MB.
 *
 * @note The function assumes '#' characters represent walls/obstacles in the
 * grid.
 *
 * @note Time complexity: O(N * K^2) where N is grid size and K is number of key
 * nodes. Space complexity: O(N + K^2) for the shared arrays and adjacency
 * lists.
 *
 * @warning The caller must ensure the arena has sufficient memory for:
 *          - 3 shared arrays of size grid->r * grid->c
 *          - K nodes with K neighbors/distances each
 *          Typical requirement: ~10MB for large grids (141x141)
 */
AOC_Contracted_Graph aoc_contracted_build_from_grid(const AOC_Grid *grid, AOC_Vec2 start, AOC_Vec2 end, Arena *arena)
{
    AOC_Contracted_Graph graph = {0};
    int r, c;
    size_t i, j;

    int *shared_visited = malloc(arena, shared_visited, grid->r * grid->c * sizeof(int));
    AOC_Vec2 *shared_queue = NULL;
    size_t *shared_distances = malloc(arena, shared_distances, grid->r * grid->c * sizeof(size_t));

    rinit(shared_queue, arena);
    // rsetcap(shared_queue, 16);

    if (!shared_visited || !shared_queue || !shared_distances)
    {
        printf("Error: Failed to allocate shared BFS arrays\n");
        return graph;
    }

    for (r = 0; r < grid->r; r++)
    {
        for (c = 0; c < grid->c; c++)
        {
            {
                AOC_Vec2 pos;
                char cell;
                pos.r = r;
                pos.c = c;
                /* TODO: implement an alternative to make more than '#' not walkable */
                if (aoc_grid_get_at(grid, r, c, &cell) && cell != '#')
                {
                    size_t neighbor_count = aoc_walkable_neighbors_count(grid, pos);
                    if ((r == start.r && c == start.c) || (r == end.r && c == end.c) || neighbor_count >= 3)
                    {

                        AOC_Graph_Node node = {0};
                        node.pos = pos;
                        if (graph.count >= graph.capacity)
                        {
                            graph.capacity = graph.capacity ? graph.capacity * 2 : 8;
                            graph.nodes = realloc(arena, graph.nodes, graph.capacity * sizeof(AOC_Graph_Node));
                        }
                        graph.nodes[graph.count++] = node;
                    }
                }
            }
        }
    }

#ifdef NDEBUG
    printf("Graph contracted from %d cells to %zu nodes\n", grid->r * grid->c, graph.count);

    if (graph.count == 0)
    {
        printf("Error: No nodes found in contracted graph\n");
        return graph;
    }
#endif

    /* For each node, find direct (straight lines) connections to other nodes */
    for (i = 0; i < graph.count; i++)
    {
        if (!graph.nodes)
        {
            printf("Error: graph.nodes is NULL\n");
            return graph;
        }

        graph.nodes[i].neighbors = malloc(arena, graph.nodes[i].neighbors, graph.count * sizeof(size_t));
        graph.nodes[i].distances = malloc(arena, graph.nodes[i].distances, graph.count * sizeof(size_t));

        if (!graph.nodes[i].neighbors || !graph.nodes[i].distances)
        {
            printf("Error: Failed to allocate neighbors/distances for node %zu\n", i);
            return graph;
        }

        graph.nodes[i].neighbor_capacity = graph.count;
        graph.nodes[i].neighbor_count = 0;

#ifdef NDEBUG
        printf("Finding connections for node %zu at (%d,%d)...\n", i, graph.nodes[i].pos.r, graph.nodes[i].pos.c);
#endif

        for (j = 0; j < graph.count; j++)
        {
            if (i != j)
            {
                size_t distance = aoc_contracted_distance(grid, graph.nodes[i].pos, graph.nodes[j].pos, &graph,
                                                          shared_visited, &shared_queue, shared_distances);
                if (distance > 0)
                {
                    graph.nodes[i].neighbors[graph.nodes[i].neighbor_count] = j;
                    graph.nodes[i].distances[graph.nodes[i].neighbor_count] = distance;
                    graph.nodes[i].neighbor_count++;
                }
            }
        }
#ifdef NDEBUG
        printf("Node %zu at (%d,%d) has %zu connections\n", i, graph.nodes[i].pos.r, graph.nodes[i].pos.c,
               graph.nodes[i].neighbor_count);
#endif
    }

    return graph;
}

size_t aoc_contracted_dfs(const AOC_Contracted_Graph *graph, size_t current_node, size_t target_node, int *visited,
                          size_t current_length, size_t *best_global)
{
    size_t i;

    if (current_node == target_node)
    {
        if (current_length > *best_global)
        {
            *best_global = current_length;
#ifdef NDEBUG
            printf("New best path found: %zu\n", current_length);
#endif
        }
        return current_length;
    }

    visited[current_node] = 1;

    for (i = 0; i < graph->nodes[current_node].neighbor_count; i++)
    {
        size_t neighbor = graph->nodes[current_node].neighbors[i];
        size_t distance = graph->nodes[current_node].distances[i];

        if (!visited[neighbor])
        {
            aoc_contracted_dfs(graph, neighbor, target_node, visited, current_length + distance, best_global);
        }
    }

    visited[current_node] = 0;

    return *best_global;
}

static void aoc_dfs_all_paths(AOC_Grid *grid, AOC_Vec2 current, AOC_Vec2 end, size_t path_len,
                              AOC_Path_leghts *all_paths, size_t *path_count, const AOC_PathfindConfig *config,
                              Arena *arena)
{
    char original;
    AOC_Vec2 neighbors[4];
    size_t neighbor_count;
    size_t i;

    if (current.r == end.r && current.c == end.c)
    {

#ifdef NDEBUG
        size_t str_len = 100;
        char *path_str = malloc(arena, path_str, 100 * sizeof(char));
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

    original = aoc_grid_set(grid, current.r, current.c, 'O');
    neighbor_count = config->get_neighbours(grid, current, config->wall_chars, config->directions,
                                            config->direction_count, neighbors, config->user_data);

    for (i = 0; i < neighbor_count; i++)
    {
        aoc_dfs_all_paths(grid, neighbors[i], end, path_len + 1, all_paths, path_count, config, arena);
    }

    aoc_grid_set(grid, current.r, current.c, original);
}

size_t aoc_grid_paths_find(AOC_Grid *grid, AOC_Vec2 start, AOC_Vec2 end, const AOC_PathfindConfig *config,
                           AOC_Path_leghts *out, Arena *arena)
{
    size_t path_count;

    if (!grid || !out || !config)
    {
        return 0;
    }

    aoc_dfs_all_paths(grid, start, end, 0, out, &path_count, config, arena);

    return path_count;
}

static int aoc_can_move_on_slope(char tile, AOC_Direction move_dir)
{
    switch (tile)
    {
    case '>':
        return move_dir.dr == 0 && move_dir.dc == 1; /* Right only */
    case '<':
        return move_dir.dr == 0 && move_dir.dc == -1; /* Left only */
    case '^':
        return move_dir.dr == -1 && move_dir.dc == 0; /* Up only */
    case 'v':
        return move_dir.dr == 1 && move_dir.dc == 0; /* Down only */
    case '.':
        return 1; /* Free movement on open ground */
    case '#':
        return 0; /* Walls block movement */
    default:
        return 1; /* Allow movement on other tiles */
    }
}

static size_t aoc_get_neighbours_with_slopes(const AOC_Grid *grid, AOC_Vec2 pos, const char *wall,
                                             const AOC_Vec2 *directions, const size_t dir_count, AOC_Vec2 *neighbours,
                                             void *user_data)
{
    (void)user_data; /* Unused parameter */
    if (!grid || !neighbours)
        return 0;
    {
        size_t n = 0;
        char cell;
        size_t i = 0;
        AOC_Vec2 new_pos;
        AOC_Direction move_dir;

        for (i = 0; i < dir_count; i++)
        {
            /* Calculate new position */
            int new_r = pos.r + directions[i].r;
            int new_c = pos.c + directions[i].c;

            /* Check bounds */
            if (new_r < 0 || new_r >= grid->r || new_c < 0 || new_c >= grid->c)
                continue;

            new_pos.r = new_r;
            new_pos.c = new_c;

            if (aoc_grid_get_at(grid, new_pos.r, new_pos.c, &cell) && (strchr(wall, cell) == NULL))
            {
                /* Check if movement direction is allowed on the target tile */
                move_dir.dr = directions[i].r;
                move_dir.dc = directions[i].c;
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
}

/* Part 1 implementation */
static int solve_part1(void)
{
    clock_t start;
    clock_t stop;
    clock_t start_2;
    clock_t end_2;
    clock_t start_3;
    clock_t end_3;
    double time_spent_3;
    double time_spent;
    double time_spent_2;
    AOC_PathfindConfig config;
    size_t count;
    size_t max_path;
    size_t *it;
    size_t start_node;
    size_t end_node;
    size_t k;
    size_t best_contracted;
    AOC_Contracted_Graph contracted;
    int *graph_visited;

    Arena arena = arena_create(1024 * mega_byte); /* Test with just 10MB to see where it fails */
    int result = 0;
    AOC_Grid grid = {0};
    AOC_Vec2 start_pos = {0};
    AOC_Vec2 dest_pos = {0};
    AOC_Path_leghts all_paths = {0};

    start = clock();
    result = aoc_parse_grid_from_input(&grid, "/Users/alfonso.alvarez/github/ponchoalv/aocc/src/2023/day23/input.txt",
                                       &arena);

    if (result)
    {
        goto clean;
    }

    aoc_grid_find(&grid, '.', &start_pos);
    printf("Start position: r:%d, c:%d\n", start_pos.r, start_pos.c);

    aoc_grid_find_at_row(&grid, grid.r - 1, '.', &dest_pos);
    printf("End position: r:%d, c:%d\n", dest_pos.r, dest_pos.c);

    printf("Grid size: %d x %d\n", grid.r, grid.c);

    stop = clock();
    time_spent = (double)(stop - start) * 1000 / CLOCKS_PER_SEC;

    printf("Time spent reading input %f ms\n", time_spent);

    start_2 = clock();
    /* Configure pathfinding for slopes */
    config.get_neighbours = aoc_get_neighbours_with_slopes;
    config.wall_chars = "#O";
    config.directions = all_directions;
    config.direction_count = 4;
    config.user_data = NULL;

    count = aoc_grid_paths_find(&grid, start_pos, dest_pos, &config, &all_paths, &arena);

    printf("Found %zu paths:\n", count);

    max_path = 0;
    for (it = all_paths.items; it < all_paths.items + all_paths.count; ++it)
    {
        if (*it > max_path)
        {
            max_path = *it;
        }
    }
    printf("Max path length: %zu\n", max_path);
    end_2 = clock();
    time_spent_2 = (double)(end_2 - start_2) * 1000 / CLOCKS_PER_SEC;
    printf("Time spent solving %f ms\n", time_spent_2);

    /* PART 2 STARTS HERE */
    start_3 = clock();
    contracted = aoc_contracted_build_from_grid(&grid, start_pos, dest_pos, &arena);
    start_node = aoc_contracted_find_pos_index(&contracted, start_pos);
    end_node = aoc_contracted_find_pos_index(&contracted, dest_pos);

    if (start_node == SIZE_MAX || end_node == SIZE_MAX)
    {
        printf("Error: Could not find start or end node in contracted graph\n");
        goto clean;
    }

    printf("Start node: %zu, End node: %zu\n", start_node, end_node);

    graph_visited = malloc(&arena, graph_visited, contracted.count * sizeof(int));
    for (k = 0; k < contracted.count; k++)
    {
        graph_visited[k] = 0;
    }

    best_contracted = 0;
    aoc_contracted_dfs(&contracted, start_node, end_node, graph_visited, 0, &best_contracted);

    printf("Part 2 longest path (contracted): %zu\n", best_contracted);

    end_3 = clock();
    time_spent_3 = (double)(end_3 - start_3) * 1000 / CLOCKS_PER_SEC;
    printf("Time spent on part 2: %f ms\n", time_spent_3);

clean:
    arena_destroy(&arena);
    return result;
}

/* Part 2 implementation */
static int solve_part2(FILE *file)
{
    Arena arena = arena_create(1024 * 1024); /* 1MB arena */
    int result = 0;
    char line[256];

    /* TODO: Implement part 2 solution here */

    /* Remove this placeholder code and implement your solution */
    while (fgets(line, sizeof(line), file))
    {
        /* TODO: Process each line */
        result++;
    }

    arena_destroy(&arena);
    return result;
}

/* Print formatted solution */
static void print_solution(int part1_result, int part2_result, double time_ms)
{
    printf("=== day_23 Results ===\n");
    printf("Part 1: %d\n", part1_result);
    printf("Part 2: %d\n", part2_result);
    printf("Time: %.3f ms\n", time_ms);
    printf("===================\n");
}

/* Main function */
int main(int argc, char **argv)
{
    const char *filename;
    FILE *file;
    clock_t start, end;
    double time_spent;
    int part1_result, part2_result;

    /* Determine input filename */
    if (argc > 1)
    {
        filename = argv[1];
    }
    else
    {
        /* Default to input.txt in the same directory as this solution */
        filename = "/Users/alfonso.alvarez/github/ponchoalv/aocc/src/2023/day23/input.txt";
    }

    /* Open input file */
    file = fopen(filename, "r");
    if (!file)
    {
        printf("Error: Could not open file '%s'\n", filename);
        return 1;
    }

    /* Solve part 1 */
    start = clock();
    part1_result = solve_part1();

    /* Reset file pointer for part 2 */
    rewind(file);

    /* Solve part 2 */
    part2_result = solve_part2(file);
    end = clock();

    fclose(file);

    /* Calculate time */
    time_spent = ((double)(end - start)) * 1000.0 / CLOCKS_PER_SEC;

    /* Print results */
    if (part1_result >= 0 && part2_result >= 0)
    {
        print_solution(part1_result, part2_result, time_spent);
    }
    else
    {
        printf("Error: Failed to solve problem\n");
        return 1;
    }

    return 0;
}
