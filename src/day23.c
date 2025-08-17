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

  char **all_paths = NULL;

  size_t count = aoc_grid_paths_find(&grid, start_pos, dest_pos, &all_paths);

  printf("Found %zu paths:\n", count);
  for (size_t i = 0; i < count; i++) {
    printf("Path %zu: %s\n", i + 1, all_paths[i]);
    free(all_paths[i]); // Free each path string
  }
  free(all_paths); // Free the array of pointers
  /* size_t c = 0;
  *  char old = '\0';
  */

  /* AOC_Vec2 neighbours[4] = {0};
  *   size_t i = 0;
  *   pos_dot.r = 0;
  *   pos_dot.c = 1;
  *   size_t neighbour_count = aoc_get_neighbours(&grid, pos_dot, "#O", all_directions, 4, neighbours);
  *   for (i = 0; i < neighbour_count; i++) {
  *     printf("neighbour %zu: r:%zu, c:%zu\n", i, neighbours[i].r, neighbours[i].c);
  *   }
  * */

  /* printf("old line: ");
  *  for (c = 0; c < 23; c++) {
  *    old = aoc_grid_set(&grid, 3, c, 'Z');
  *    printf("%c", old);
  *  }
  *  printf("\n\n"); 
  * */

  aoc_grid_print(&grid);
clean:
  aoc_grid_destroy(&grid);
  return result;
}
