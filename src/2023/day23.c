#define AOC_IMPLEMENTATION
#include "aoc.h"
#include <time.h>

/* Helper function to check if movement direction is allowed on a slope */
static bool aoc_can_move_on_slope(char tile, AOC_Direction move_dir) {
  switch (tile) {
  case '>':
    return move_dir.dr == 0 && move_dir.dc == 1; /* Right only */
  case '<':
    return move_dir.dr == 0 && move_dir.dc == -1; /* Left only */
  case '^':
    return move_dir.dr == -1 && move_dir.dc == 0; /* Up only */
  case 'v':
    return move_dir.dr == 1 && move_dir.dc == 0; /* Down only */
  case '.':
    return true; /* Free movement on open ground */
  case '#':
    return false; /* Walls block movement */
  default:
    return true; /* Allow movement on other tiles */
  }
}

/* Slope-aware neighbor function */
static size_t aoc_get_neighbours_with_slopes(const AOC_Grid *grid, AOC_Vec2 pos,
                                             const char *wall,
                                             const AOC_Vec2 *directions,
                                             const size_t dir_count,
                                             AOC_Vec2 *neighbours,
                                             void *user_data) {
  (void)user_data; /* Unused parameter */
  if (!grid || !neighbours)
    return 0;
  size_t n = 0;
  char cell;
  size_t i = 0;
  AOC_Vec2 new_pos;
  AOC_Direction move_dir;

  for (i = 0; i < dir_count; i++) {
    /* Calculate new position */
    int new_r = pos.r + directions[i].r;
    int new_c = pos.c + directions[i].c;

    /* Check bounds */
    if (new_r < 0 || new_r >= grid->r || new_c < 0 || new_c >= grid->c)
      continue;

    new_pos.r = new_r;
    new_pos.c = new_c;

    if (aoc_grid_get_at(grid, new_pos.r, new_pos.c, &cell) &&
        (strchr(wall, cell) == NULL)) {
      /* Check if movement direction is allowed on the target tile */
      move_dir.dr = directions[i].r;
      move_dir.dc = directions[i].c;
      if (aoc_can_move_on_slope(cell, move_dir)) {
        if (n >= dir_count) {
          fprintf(stderr, "Error: Too many neighbours found.\n");
          return 0;
        }
        neighbours[n++] = new_pos;
      }
    }
  }

  return n;
}

int main() {
  Arena arena = arena_create(
      10 * mega_byte); /* Test with just 10MB to see where it fails */
  int result = 0;
  AOC_Grid grid = {0};

  clock_t start = clock();
  result = aoc_parse_grid_from_input(&grid, "input_large.txt", &arena);

  if (result) {
    goto clean;
  }

  AOC_Vec2 start_pos = {0};
  aoc_grid_find(&grid, '.', &start_pos);
  printf("Start position: r:%d, c:%d\n", start_pos.r, start_pos.c);

  AOC_Vec2 dest_pos = {0};
  aoc_grid_find_at_row(&grid, grid.r - 1, '.', &dest_pos);
  printf("End position: r:%d, c:%d\n", dest_pos.r, dest_pos.c);

  printf("Grid size: %d x %d\n", grid.r, grid.c);

  clock_t stop = clock();
  double time_spent = (double)(stop - start) * 1000 / CLOCKS_PER_SEC;

  printf("Time spent reading input %f ms\n", time_spent);

  clock_t start_2 = clock();
  /* Configure pathfinding for slopes */
  AOC_PathfindConfig config = {.get_neighbours = aoc_get_neighbours_with_slopes,
                               .wall_chars = "#O",
                               .directions = all_directions,
                               .direction_count = 4,
                               .user_data = NULL};

  AOC_Path_leghts all_paths = {0};

  size_t count = aoc_grid_paths_find(&grid, start_pos, dest_pos, &config,
                                     &all_paths, &arena);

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

  /* PART 2 STARTS HERE */
  clock_t start_3 = clock();
  AOC_Contracted_Graph contracted =
      aoc_contracted_build_from_grid(&grid, start_pos, dest_pos, &arena);
  size_t start_node = aoc_contracted_find_pos_index(&contracted, start_pos);
  size_t end_node = aoc_contracted_find_pos_index(&contracted, dest_pos);

  if (start_node == SIZE_MAX || end_node == SIZE_MAX) {
    printf("Error: Could not find start or end node in contracted graph\n");
    goto clean;
  }

  printf("Start node: %zu, End node: %zu\n", start_node, end_node);

  bool *graph_visited = malloc(&arena, graph_visited, contracted.count);
  size_t k;
  for (k = 0; k < contracted.count; k++) {
    graph_visited[k] = false;
  }

  size_t best_contracted = 0;
  aoc_contracted_dfs(&contracted, start_node, end_node, graph_visited, 0,
                     &best_contracted);

  printf("Part 2 longest path (contracted): %zu\n", best_contracted);

  clock_t end_3 = clock();
  double time_spent_3 = (double)(end_3 - start_3) * 1000 / CLOCKS_PER_SEC;
  printf("Time spent on part 2: %f ms\n", time_spent_3);

clean:
  arena_destroy(&arena);
  return result;
}
