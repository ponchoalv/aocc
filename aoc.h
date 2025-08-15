#ifndef AOC_H_
#define AOC_H_
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/errno.h>
#define MAX_INPUT_FAILED 50

typedef struct Grid {
  size_t c;
  size_t r;
  size_t size;
  char *data;
} Grid;

typedef struct Vec2 {
  size_t r;
  size_t c;
} Vec2;

int aoc_parse_grid_from_input(Grid *grid, const char *input);
int aoc_grid_append(Grid *grid, const char elem);
void aoc_grid_destoy(Grid *grid);
char aoc_grid_get_at(const Grid *grid, const size_t r, const size_t c);
void aoc_grid_print(const Grid *grid);
Vec2 aoc_grid_find(const Grid *grid, char chr);

#endif // AOC_H_

#ifdef AOC_IMPLEMENTATION
int aoc_parse_grid_from_input(Grid *grid, const char *input) {
  int result = 0;

  FILE *fd = fopen(input, "r");
  if (!fd) {
    char msg[MAX_INPUT_FAILED] = "failed to open input file ";
    strlcat(msg, input, MAX_INPUT_FAILED);
    perror(msg);
    result = errno;
    goto clean;
  }

  char current;
  size_t char_count = 0;
  while ((current = fgetc(fd)) != EOF) {
    if (current != '\n') {
      aoc_grid_append(grid, current);
      char_count++;
    } else {
      grid->r++;
      grid->c = char_count;
      char_count = 0;
    }
  }

clean:
  if (fd) {
    fclose(fd);
  }
  return result;
}

int aoc_grid_append(Grid *grid, const char elem) {
  grid->data = realloc(grid->data, ++grid->size);
  grid->data[grid->size - 1] = elem;
  return 0;
}

void aoc_grid_destoy(Grid *grid) { free(grid->data); }

char aoc_grid_get_at(const Grid *grid, const size_t r, const size_t c) {
  if (r < 0 || grid->r <= r || c < 0 || grid->c <= c) {
    printf("[ERROR] r:%zu c:%zu one of both of them is/are invalid.\n", r, c);
    return -1;
  }

  return grid->data[(r * grid->c) + c];
}

void aoc_grid_print(const Grid *grid) {
  size_t r = 0;
  size_t c = 0;
  for (r = 0; r < grid->r; r++) {
    for (c = 0; c < grid->c; c++) {
      putchar(aoc_grid_get_at(grid, r, c));
    }
    putchar('\n');
  }
}

Vec2 aoc_grid_find(const Grid *grid, const char chr) {
  size_t r = 0;
  size_t c = 0;
  for (r = 0; r < grid->r; r++) {
    for (c = 0; c < grid->c; c++) {
      if (grid->data[(r * grid->c) + c] == chr) {
        return (Vec2){r, c};
      }
    }
  }
  return (Vec2){-1, -1};
}

#endif // AOC_IMPLEMENTATION
