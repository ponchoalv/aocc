#include <stdio.h>
#define STB_DS_IMPLEMENTATION
#include "stb_ds.h"

typedef struct Map {
  char *key;
  int value;
} Map;

typedef struct Point {
  int x;
  int y;
} Point;

typedef char **StringArray;
typedef Point *Points;

int main(void) {
  Map *map = NULL;
  StringArray strarr = NULL;
  Points ps = NULL;
  Point p = {0};
  int x = 0, y = 0;

  int i = 0;

  printf("hslen, %zu\n", shlen(map));
  printf("arrlen, %zu\n", arrlen(strarr));

  arrput(strarr, "one");
  arrput(strarr, "two");
  arrput(strarr, "three");

  printf("arrlen, %zu\n", arrlen(strarr));

  for (x = 0; x < 10; x++) {
    for (y = 0; y < 10; y++) {
      p.x = x;
      p.y = y;
      arrput(ps, p);
    }
  }

  printf("point arrlen, %zu\n", arrlen(ps));

  for (i = 0; i < arrlen(ps); i++) {
    printf("the point at %d is (%d, %d)\n", i, ps[i].x, ps[i].y);
  }

  for (i = 0; i < arrlen(strarr); i++) {
    printf("the value is: %s\n", strarr[i]);
  }

  shput(map, "one", 1);
  shput(map, "two", 1);
  shput(map, "three", 1);

  printf("hslen, %zu\n", shlen(map));

  printf("value for one is : %d\n", shget(map, "one"));

  shfree(map);
  arrfree(strarr);
  return 0;
}
