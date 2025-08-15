#define AOC_IMPLEMENTATION
#include "aoc.h"

int main() {
  int result = 0;
  Grid grid = {0};

  result = aoc_parse_grid_from_input(&grid, "input.txt");

  if (result) {
    goto clean;
  }

  printf("rows: %zu, chars: %zu\n", grid.r, grid.c);
  aoc_grid_print(&grid);
  printf("\n");

  Vec2 pos_dot = {0};
  aoc_grid_find(&grid, 'v', &pos_dot);
  printf("pos were dot was found r:%zu, c:%zu\n", pos_dot.r, pos_dot.c);

  char found;
  aoc_grid_get_at(&grid, pos_dot.r, pos_dot.c, &found);
  printf("char found at r:%zu,c:%zu is %c\n", pos_dot.r, pos_dot.c, found);

  size_t c = 0;
  char old = '\0';

  size_t count_neighbours = 0;
  Vec2 neighbours[4] = {0};
  size_t i = 0;
  aoc_get_neighbours(&grid, pos_dot, '#', all_directions, 4, neighbours, &count_neighbours);
  for (i = 0; i < count_neighbours; i++) {
    printf("neighbour %zu: r:%zu, c:%zu\n", i, neighbours[i].r, neighbours[i].c);
  }

  printf("old line: ");
  for (c = 0; c < 23; c++) {
    old = aoc_grid_set(&grid, 3, c, 'Z');
    printf("%c", old);
  }
  printf("\n\n");

  aoc_grid_print(&grid);
clean:
  aoc_grid_destroy(&grid);
  return result;
}
