#ifndef AOC_H_
#define AOC_H_
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/errno.h>
#define MAX_INPUT_FAILED 50
#define all_directions ((Vec2[]){{-1, 0}, {1, 0}, {0, -1}, {0, 1}})

typedef struct Grid
{
  size_t c;
  size_t r;
  size_t size;
  char *data;
} Grid;

typedef struct Vec2
{
  size_t r;
  size_t c;
} Vec2;


int aoc_parse_grid_from_input(Grid *grid, const char *input);
int aoc_grid_append(Grid *grid, const char elem);
char aoc_grid_set(Grid *grid, size_t r, size_t c, char chr);
void aoc_grid_destroy(Grid *grid);
bool aoc_grid_get_at(const Grid *grid, const size_t r, const size_t c, char *out);
void aoc_grid_print(const Grid *grid);
bool aoc_grid_find(const Grid *grid, char chr, Vec2 *out);
bool aoc_grid_find_at_row(const Grid *grid, size_t r, const char chr, Vec2 *out);
bool aoc_find_shortest_path(const Grid *grid, Vec2 start, Vec2 end, char **out);
bool aoc_get_neighbours(const Grid *grid, Vec2 pos, const char wall, const Vec2 *directions, const size_t dir_count, Vec2 *neighbours, size_t *count);

#endif // AOC_H_

#ifdef AOC_IMPLEMENTATION
int aoc_parse_grid_from_input(Grid *grid, const char *input)
{
  int result = 0;

  FILE *fd = fopen(input, "r");
  if (!fd)
  {
    char msg[MAX_INPUT_FAILED] = "failed to open input file ";
    strlcat(msg, input, MAX_INPUT_FAILED);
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
      aoc_grid_append(grid, current);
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

int aoc_grid_append(Grid *grid, const char elem)
{
  grid->data = realloc(grid->data, ++grid->size);
  grid->data[grid->size - 1] = elem;
  return 0;
}

char aoc_grid_set(Grid *grid, size_t r, size_t c, char chr)
{
  if (r < 0 || grid->r <= r || c < 0 || grid->c <= c)
  {
    return 0;
  }
  char old = grid->data[(r * grid->c) + c];
  grid->data[(r * grid->c) + c] = chr;
  return old;
}

void aoc_grid_destroy(Grid *grid) { free(grid->data); }

bool aoc_grid_get_at(const Grid *grid, const size_t r, const size_t c, char *out)
{
  if (r < 0 || grid->r <= r || c < 0 || grid->c <= c)
  {
    printf("[ERROR] r:%zu c:%zu one of both of them is/are invalid.\n", r, c);
    return false;
  }

  *out = grid->data[(r * grid->c) + c];
  return true;
}

void aoc_grid_print(const Grid *grid)
{
  size_t r = 0;
  size_t c = 0;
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

bool aoc_grid_find(const Grid *grid, const char chr, Vec2 *out)
{
  size_t r = 0;
  for (r = 0; r < grid->r; r++)
  {
    if (aoc_grid_find_at_row(grid, r, chr, out))
    {
      return true;
    }
  }
  return false;
}

bool aoc_grid_find_at_row(const Grid *grid, size_t r, const char chr, Vec2 *out)
{
  size_t c = 0;
  for (c = 0; c < grid->c; c++)
  {
    if (grid->data[(r * grid->c) + c] == chr)
    {
      *out = (Vec2){r, c};
      return true;
    }
  }
  return false;
}

bool aoc_get_neighbours(const Grid *grid, Vec2 pos, const char wall, const Vec2 *directions, const size_t dir_count, Vec2 *neighbours, size_t *count) {
  if (!grid || !neighbours || !count) return false;
  size_t n = 0;
  size_t i = 0;

  for (i = 0; i < dir_count; i++) {
    char cell;
    Vec2 new_pos = {pos.r + directions[i].r, pos.c + directions[i].c};

    if (aoc_grid_get_at(grid, new_pos.r, new_pos.c, &cell) && cell != wall) {
      neighbours[n++] = new_pos;
    }
  }

  *count = n;
  return n > 0;
}

bool aoc_find_shortest_path(const Grid *grid, Vec2 start, Vec2 end, char **out)
{
  // implement dijkstra
  
  return false;
}

#endif // AOC_IMPLEMENTATION
