#define AOC_IMPLEMENTATION
#include "aoc.h"

int main() {
  int result = 0;
  AOC_Grid grid = {0};

  result = aoc_parse_grid_from_input(&grid, "input.txt");

  if (result) {
    goto clean;
  }

  AOC_Grid grid2 = aoc_grid_create(5, 5, '#');
  aoc_grid_print(&grid2);

  printf("rows: %zu, chars: %zu\n", grid.r, grid.c);
  aoc_grid_print(&grid);
  printf("\n");
  
  AOC_Vec2 start_pos = {0};
  aoc_grid_find(&grid, '.', &start_pos);
  printf("pos were dot was found r:%zu, c:%zu\n", start_pos.r, start_pos.c);

  AOC_Vec2 dest_pos = {0};
  aoc_grid_find_at_row(&grid, grid.r - 1, '.', &dest_pos);
  printf("pos were dot was found r:%zu, c:%zu\n", dest_pos.r, dest_pos.c);

  /* Configure pathfinding for slopes */
  AOC_PathfindConfig config = {
    .get_neighbours = aoc_get_neighbours_with_slopes,
    .wall_chars = "#O",
    .directions = all_directions,
    .direction_count = 4,
    .user_data = NULL
  };

  char **all_paths = NULL;
  size_t count = aoc_grid_paths_find(&grid, start_pos, dest_pos, &config, &all_paths);

  printf("Found %zu paths:\n", count);
  for (size_t i = 0; i < count; i++) {
    printf("Path %zu: %s\n", i + 1, all_paths[i]);
    free(all_paths[i]); /* Free each path string */
  }
  free(all_paths); /* Free the array of pointers */

  /* Example: Using basic neighbor function (no slopes) */
  printf("\n--- Without slope constraints ---\n");
  AOC_PathfindConfig basic_config = {
    .get_neighbours = aoc_get_neighbours_basic,
    .wall_chars = "#O",
    .directions = all_directions,
    .direction_count = 4,
    .user_data = NULL
  };

  char **basic_paths = NULL;
  size_t basic_count = aoc_grid_paths_find(&grid, start_pos, dest_pos, &basic_config, &basic_paths);

  printf("Found %zu paths (without slopes):\n", basic_count);
  for (size_t i = 0; i < basic_count; i++) {
    printf("Path %zu: %s\n", i + 1, basic_paths[i]);
    free(basic_paths[i]);
  }
  free(basic_paths);

  aoc_grid_print(&grid);
clean:
  aoc_grid_destroy(&grid);
  return result;
}
