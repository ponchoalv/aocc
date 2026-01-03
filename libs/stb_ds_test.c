#include <stdio.h>

#define ARENA_IMPLEMENTATION
#include "arena.h"

#define AOC_REALLOC(A, P, N)                                                   \
  arena_realloc(A, P, N, sizeof(*(P)), __alignof__(*(P)))

#define PCH_DS_IMPLEMENTATION
#include "pch_ds.h"

// typedef struct Map {
//   char *key;
//   int value;
// } Map;

typedef struct Point {
  int x;
  int y;
} Point;

typedef char **StringArray;
typedef Point *Points;

int main(void) {
  // Map *map = NULL;
  StringArray strarr = NULL;
  char *poped;
  Arena arena = arena_create(mega_byte * 1);
  Points ps = NULL;
  Point p = {0};
  int x = 0, y = 0;
  size_t i = 0;

  arrinit(strarr, &arena);

  // printf("hslen, %zu\n", shlen(map));
  printf("arrlen, %zu\n", arrlen(strarr));

  arrpush(strarr, "one");
  arrpush(strarr, "two");
  arrpush(strarr, "three");
  arrpush(strarr, "four");
  arrpush(strarr, "five");
  arrpush(strarr, "six");
  arrpush(strarr, "seven");

  printf("arrlen, %zu\n", arrlen(strarr));

  for (x = 0; x < 10; x++) {
    for (y = 0; y < 10; y++) {
      p.x = x;
      p.y = y;
      arrpush(ps, p);
    }
  }

  printf("point arrlen, %zu\n", arrlen(ps));

  for (i = 0; i < arrlen(ps); i++) {
    printf("the point at %zu is (%d, %d)\n", i, ps[i].x, ps[i].y);
  }

  for (i = 0; i < arrlen(strarr); i++) {
    printf("the value is: %s\n", strarr[i]);
  }

  poped = arrpop(strarr);
  printf("poped value is: %s\n", poped);

  arrforeach(i, poped, strarr) {
    printf("the value at %zu is: %s\n", i, poped);
  }

  arrshift(strarr, poped);
  printf("shifted value is: %s\n", poped);
  arrforeach(i, poped, strarr) {
    printf("the value at %zu is: %s\n", i, poped);
  }

  printf("the value to insert is: %s\n", "pepe");
  poped = arrinsat(strarr, arrlen(strarr) - 4, "pepe");
  printf("the value that was in the position we inserted: %s\n", poped);
  arrforeach(i, poped, strarr) {
    printf("the value at %zu is: %s\n", i, poped);
  }
  // shput(map, "one", 1);
  // shput(map, "two", 1);
  // shput(map, "three", 1);

  // printf("hslen, %zu\n", shlen(map));

  // printf("value for one is : %d\n", shget(map, "one"));

  // shfree(map);
  arrfree(strarr);
  arena_destroy(&arena);
  return 0;
}
