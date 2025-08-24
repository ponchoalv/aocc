#include <stddef.h>
#define AOC_IMPLEMENTATION
#include "aoc.h"
#include <time.h>

/* Helper function to check if movement direction is allowed on a slope */
static inline bool aoc_can_move_on_slope(char tile, AOC_Direction move_dir)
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
  for (i = 0; i < dir_count; i++)
  {
    /* Calculate new position */
    int new_r = (int)pos.r + (int)directions[i].r;
    int new_c = (int)pos.c + (int)directions[i].c;
    
    /* Check bounds */
    if (new_r < 0 || new_r >= (int)grid->r || new_c < 0 || new_c >= (int)grid->c)
      continue;
      
    AOC_Vec2 new_pos = {(size_t)new_r, (size_t)new_c};
    
    if (aoc_grid_get_at(grid, new_pos.r, new_pos.c, &cell) && (strchr(wall, cell) == NULL))
    {
      /* Check if movement direction is allowed on the target tile */
      AOC_Direction move_dir = {(int)directions[i].r, (int)directions[i].c};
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

int main() {
  Arena arena = arena_create(150 * mega_byte);
  int result = 0;
  AOC_Grid grid = {0};

  clock_t start = clock();
  result = aoc_parse_grid_from_input(&grid, "input_large.txt", &arena);

  if (result) {
    goto clean;
  }

  /* AOC_Grid grid2 = aoc_grid_create(5, 5, '#'); */
  /* aoc_grid_print(&grid2); */

  /* printf("rows: %zu, chars: %zu\n", grid.r, grid.c); */
  /* aoc_grid_print(&grid); */
  /* printf("\n"); */

  AOC_Vec2 start_pos = {0};
  aoc_grid_find(&grid, '.', &start_pos);
  printf("pos were dot was found r:%zu, c:%zu\n", start_pos.r, start_pos.c);

  AOC_Vec2 dest_pos = {0};
  aoc_grid_find_at_row(&grid, grid.r - 1, '.', &dest_pos);
  printf("pos were dot was found r:%zu, c:%zu\n", dest_pos.r, dest_pos.c);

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
  aoc_da_foreach(size_t, it, &all_paths) {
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
  /* Example: Using basic neighbor function (no slopes) */
  /* printf("\n--- Without slope constraints ---\n"); */
  AOC_PathfindConfig basic_config = {
    .get_neighbours = aoc_get_neighbours_basic,
    .wall_chars = "#O",
    .directions = all_directions,
    .direction_count = 4,
    .user_data = NULL // dictCreate(DictVec2Ops, DictSizeTOps)
  };

  AOC_Path_leghts basic_paths = {0};
  size_t basic_count = aoc_grid_paths_find(&grid, start_pos, dest_pos, &basic_config, &basic_paths, &arena);
  printf("Found %zu paths:\n", basic_count);

  max_path = 0;
  aoc_da_foreach(size_t, it, &basic_paths) {
    if (*it > max_path) {
      max_path = *it;
    }
  }

  printf("Max path length: %zu\n", max_path);

  clock_t end_3 = clock();
  double time_spent_3 = (double)(end_3 - start_3) * 1000 / CLOCKS_PER_SEC;
  printf("Time spent solving %f ms\n", time_spent_3);
  /* printf("Found %zu paths (without slopes):\n", basic_count); */
  /* for (size_t i = 0; i < basic_count; i++) { */
  /*   printf("Path %zu: %s\n", i + 1, basic_paths[i]); */
  /*   free(basic_paths[i]); */
  /* } */
  /* free(basic_paths); */
  /* aoc_grid_print(&grid); */

  /* typedef struct { */
  /*   size_t count; */
  /*   size_t capacity; */
  /*   char **items; */
  /* } DaPepe; */

  /* DaPepe dapepe = {0}; */

  /* aoc_da_append(&dapepe, "Something here 0"); */
  /* aoc_da_append(&dapepe, "Something here 1"); */
  /* aoc_da_append(&dapepe, "Something here 2"); */
  /* aoc_da_append(&dapepe, "Something here 3"); */

  /* aoc_da_foreach(char*, algo, &dapepe) { */
  /*   printf("%s\n", *algo); */
  /* } */

  /* aoc_da_free(dapepe); */

clean:
  aoc_grid_destroy(&grid);
  return result;
}
