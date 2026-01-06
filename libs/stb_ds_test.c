#include <stdio.h>

#define ARENA_IMPLEMENTATION
#include "arena.h"

/* if we want to keep some structs in the the (global) heap and other in our
 * arena the user should decide */
#define PCH_REALLOC(A, P, N)                                                   \
  (A) == NULL ? realloc(P, N) : arena_realloc(A, P, N, sizeof(void *))
#define PCH_FREE(A, P) (A) == NULL ? free(P) : ((void)0)

#define PCH_DS_IMPLEMENTATION
#include "pch_ds.h"

/*
typedef struct {
    int data[MAX_SIZE];
    int head;
    int tail;
} ring_buffer_t;

int is_empty(ring_buffer_t *q) {
    return q->head == q->tail;
}

int is_full(ring_buffer_t *q) {
    return ((q->tail + 1) & MASK) == q->head;
}

void enqueue(ring_buffer_t *q, int value) {
    if (!is_full(q)) {
        q->data[q->tail] = value;
        q->tail = (q->tail + 1) & MASK;
    }
}

int dequeue(ring_buffer_t *q) {
    if (!is_empty(q)) {
        int value = q->data[q->head];
        q->head = (q->head + 1) & MASK;
        return value;
    }
    return -1;
}
*/

/*typedef struct Map {
  char *key;
  int value;
} Map;*/

typedef struct Point {
  int x;
  int y;
} Point;

typedef char **StringArray;
typedef Point *Points;
typedef int *Numbers;

int main(void) {
  // Map *map = NULL;
  StringArray strarr = NULL;
  StringArray sfromslice = NULL;
  char *poped;
  Arena arena = arena_create(mega_byte * 1);
  Points ps = NULL;
  Point p = {0};
  int x = 0, y = 0;
  // Numbers ring = NULL;
  // int val;
  size_t i = 0;
  pch_slice slice;

  arrinit(strarr, &arena);
  // rinit(ring, &arena);
  arrsetcap(strarr, 2048);
  arrsetcap(ps, 100);

  // printf("is ring empty? %s\n", rempty(ring) ? "true" : "false");
  // printf("tail is %zu and len is %zu\n", rtail(ring), rlen(ring));
  // val = renq(ring, 1);
  // printf("tail is %zu with value %d and len is %zu\n", rtail(ring), val,
  //        rlen(ring));
  // val = renq(ring, 2);
  // printf("tail is %zu and with value %d len is %zu\n", rtail(ring), val,
  //        rlen(ring));
  // val = renq(ring, 3);
  // printf("tail is %zu and with value %d len is %zu\n", rtail(ring), val,
  //        rlen(ring));
  // val = renq(ring, 4);
  // printf("tail is %zu and with value %d len is %zu\n", rtail(ring), val,
  //        rlen(ring));
  // printf("is ring empty? %s\n", rempty(ring) ? "true" : "false");
  // printf("is ring full? %s\n", rfull(ring) ? "true" : "false");
  // printf("rhead is %zu\n", rhead(ring));
  // val = rdeq(ring);
  // printf("rhead is %zu and val is %d and len is %zu\n", rhead(ring), val,
  //        rlen(ring));
  // val = rdeq(ring);
  // printf("rhead is %zu and val is %d and len is %zu\n", rhead(ring), val,
  //        rlen(ring));
  // val = rdeq(ring);
  // printf("rhead is %zu and val is %d and len is %zu\n", rhead(ring), val,
  //        rlen(ring));
  // val = rdeq(ring);
  // printf("rhead is %zu and val is %d and len is %zu\n", rhead(ring), val,
  //        rlen(ring));
  // printf("is ring empty? %s\n", rempty(ring) ? "true" : "false");
  // renq(ring, 1);
  // printf("tail is %zu and len is %zu\n", rtail(ring), rlen(ring));
  // renq(ring, 2);
  // printf("tail is %zu and len is %zu\n", rtail(ring), rlen(ring));
  // renq(ring, 3);
  // printf("tail is %zu and len is %zu\n", rtail(ring), rlen(ring));
  // renq(ring, 4);
  // printf("tail is %zu and len is %zu\n", rtail(ring), rlen(ring));
  // printf("is ring empty? %s\n", rempty(ring) ? "true" : "false");
  // printf("is ring full? %s\n", rfull(ring) ? "true" : "false");
  // // rsetcap(ring, 128);
  // printf("is ring full? %s\n", rfull(ring) ? "true" : "false");
  // printf("rhead is %zu\n", rhead(ring));
  // val = rdeq(ring);
  // printf("rhead is %zu and val is %d and len is %zu\n", rhead(ring), val,
  //        rlen(ring));
  // val = rdeq(ring);
  // printf("rhead is %zu and val is %d and len is %zu\n", rhead(ring), val,
  //        rlen(ring));
  // // val = rdeq(ring);
  // // printf("rhead is %zu and val is %d and len is %zu\n", rhead(ring), val,
  // //        rlen(ring));
  // // val = rdeq(ring);
  // // printf("rhead is %zu and val is %d and len is %zu\n", rhead(ring), val,
  // //        rlen(ring));
  // renq(ring, 8);
  // printf("tail is %zu and len is %zu\n", rtail(ring), rlen(ring));
  // renq(ring, 9);
  // printf("tail is %zu and len is %zu\n", rtail(ring), rlen(ring));
  // renq(ring, 5);
  // printf("tail is %zu and len is %zu\n", rtail(ring), rlen(ring));
  // renq(ring, 6);
  // printf("tail is %zu and len is %zu\n", rtail(ring), rlen(ring));
  // renq(ring, 7);

  // val = rdeq(ring);
  // printf("rhead is %zu and val is %d and len is %zu\n", rhead(ring), val,
  //        rlen(ring));
  // val = rdeq(ring);
  // printf("rhead is %zu and val is %d and len is %zu\n", rhead(ring), val,
  //        rlen(ring));
  // val = rdeq(ring);
  // printf("rhead is %zu and val is %d and len is %zu\n", rhead(ring), val,
  //        rlen(ring));
  // val = rdeq(ring);
  // printf("rhead is %zu and val is %d and len is %zu\n", rhead(ring), val,
  //        rlen(ring));
  // val = rdeq(ring);
  // printf("rhead is %zu and val is %d and len is %zu\n", rhead(ring), val,
  //        rlen(ring));
  // val = rdeq(ring);
  // printf("rhead is %zu and val is %d and len is %zu\n", rhead(ring), val,
  //        rlen(ring));
  // val = rdeq(ring);
  // printf("rhead is %zu and val is %d and len is %zu\n", rhead(ring), val,
  //        rlen(ring));

  // printf("is ring empty? %s\n", rempty(ring) ? "true" : "false");

  // val = renq(ring, 1);
  // printf("tail is %zu with value %d and len is %zu\n", rtail(ring), val,
  //        rlen(ring));
  // val = renq(ring, 2);
  // printf("tail is %zu and with value %d len is %zu\n", rtail(ring), val,
  //        rlen(ring));
  // val = renq(ring, 3);
  // printf("tail is %zu and with value %d len is %zu\n", rtail(ring), val,
  //        rlen(ring));

  // val = rdeq(ring);
  // printf("rhead is %zu and val is %d and len is %zu\n", rhead(ring), val,
  //        rlen(ring));
  // val = rdeq(ring);
  // printf("rhead is %zu and val is %d and len is %zu\n", rhead(ring), val,
  //        rlen(ring));
  // val = rdeq(ring);
  // printf("rhead is %zu and val is %d and len is %zu\n", rhead(ring), val,
  //        rlen(ring));

  // printf("is ring empty? %s\n", rempty(ring) ? "true" : "false");
  // for (i = 0; i < 512; i++) {
  //   val = renq(ring, i);
  //   printf("tail is %zu and with value %d len is %zu\n", rtail(ring), val,
  //          rlen(ring));
  // }

  // for (i = 0; i < 256; i++) {
  //   val = rdeq(ring);
  //   printf("head is %zu and with value %d len is %zu\n", rhead(ring), val,
  //          rlen(ring));
  // }

  // rclear(ring);

  // for (i = 6000; i < 6512; i++) {
  //   val = renq(ring, i);
  //   printf("tail is %zu and with value %d len is %zu\n", rtail(ring), val,
  //          rlen(ring));
  // }

  // for (i = 0; !rempty(ring); i++) {
  //   val = rdeq(ring);
  //   printf("head is %zu and with value %d len is %zu\n", rhead(ring), val,
  //          rlen(ring));
  // }

  // val = rdeq(ring);
  // printf("rhead is %zu and val is %d\n", rhead(ring), val);
  // printf("the tail is %d, and the head is %d\n", rhead(ring), rtail(ring));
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
  // slice = arrtoslicer(strarr, 2);
  slice = arrtoslice(strarr, 2, 3);

  for (i = 0; i < slice.count; i++) {
    printf("the value at %zu is %s\n", i, ((char **)slice.items)[i]);
  }

  sliceforeach(i, poped, slice, char *) {
    printf("the value at foreach %zu is %s\n", i, poped);
  }

  // slicetoarr(slice, sfromslice, &arena);
  slicetoarr(slice, sfromslice, NULL);
  arrforeach(i, poped, sfromslice) {
    printf("the value in the da from slice at %zu is %s\n", i, poped);
  }

  // arrclone(strarr, sfromslice, &arena);
  arrclone(strarr, sfromslice, NULL);
  arrforeach(i, poped, sfromslice) {
    printf("the value in the cloned da at %zu is %s\n", i, poped);
  }

  for (x = 0; x < 10; x++) {
    for (y = 0; y < 10; y++) {
      p.x = x;
      p.y = y;
      arrpush(ps, p);
    }
  }

  printf("point arrlen, %zu\n", arrlen(ps));

  // for (i = 0; i < arrlen(ps); i++) {
  //   printf("the point at %zu is (%d, %d)\n", i, ps[i].x, ps[i].y);
  // }

  // arrforeach(i, p, ps) {
  //   printf("the point at %zu is (%d, %d)\n", i, p.x, p.y);
  // }

  for (i = 0; i < arrlen(strarr); i++) {
    printf("the value at %zu is: %s\n", i, strarr[i]);
    if (i == 2) {
      arrreplace(strarr, i, "pepitoooo", poped);
    }
  }

  printf("replaced value at 2 is: %s\n", poped);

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
  arrfree(ps);
  arena_destroy(&arena);
  return 0;
}
