#define AOC_IMPLEMENTATION
#include "aoc.h"

int main() {
  int result = 0;
  Grid grid = {0};

  result = aoc_parse_grid_from_input(&grid, "input_large.txt");
  if (result) {
    goto clean;
  }

  printf("rows: %zu, chars: %zu\n", grid.r, grid.c);
  aoc_grid_print(&grid);
  printf("\n");

  Vec2 pos_dot = aoc_grid_find(&grid, 'v');
  printf("pos were dot was found r:%zu, c:%zu\n", pos_dot.r, pos_dot.c);

  char found = aoc_grid_get_at(&grid, pos_dot.r, pos_dot.c);
  printf("char found at r:%zu,c:%zu is %c\n", pos_dot.r, pos_dot.c, found);

clean:
  aoc_grid_destoy(&grid);
  return result;
}
