/* Advent of Code Template for day_8
 * Generated template for solving AoC problems
 * Keep this file C89 compatible!
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ARENA_IMPLEMENTATION
#include "../../../libs/arena.h"

#define AOC_REALLOC(A, P, N)                                                   \
  arena_realloc(A, P, N, sizeof(*(P)), __alignof__(*(P)))

// #define malloc(A, P, N) arena_malloc(A, N, sizeof(*(P)), __alignof__(*(P)))

#define PCH_DS_IMPLEMENTATION
#define PCH_INIT_CAP 1
#include "../../../libs/pch_ds.h"

/* Problem-specific data structures */
typedef int *Numbers;

typedef struct Node {
  Numbers metadata;
  struct Node *children;
} Node;

Node parse_node(int **arr, Arena *arena) {
  int children = 0;
  int metadata_count = 0;
  int current_metadata_val = 0;
  int i = 0;
  Node currentNode = {0};
  currentNode.children = NULL;

  arrinit(currentNode.children, arena);

  children = *(*arr)++;
  metadata_count = *(*arr)++;

  if (children == 0) {
    for (i = 0; i < metadata_count; i++) {
      current_metadata_val = *(*arr)++;
      arrpush(currentNode.metadata, current_metadata_val);
    }
    return currentNode;
  } else {
    for (i = 0; i < children; i++) {
      arrpush(currentNode.children, parse_node(arr, arena));
    }
  }

  for (i = 0; i < metadata_count; i++) {
    current_metadata_val = *(*arr)++;
    arrpush(currentNode.metadata, current_metadata_val);
  }

  return currentNode;
}

int sum_metada(Node currentNode) {
  int sum = 0;
  int val = 0;
  size_t i = 0;
  Node cur;
  if (arrlen(currentNode.children) > 0) {
    arrforeach(i, cur, currentNode.children) { sum += sum_metada(cur); }
  }

  arrforeach(i, val, currentNode.metadata) { sum += val; }
  return sum;
}

int sum_metada_v2(Node currentNode) {
  int sum = 0;
  int val = 0;
  size_t i = 0;

  if (arrlen(currentNode.children) == 0) {
    arrforeach(i, val, currentNode.metadata) { sum += val; }
  } else {
    arrforeach(i, val, currentNode.metadata) {
      val -= 1;
      if (val < (int)arrlen(currentNode.children)) {
        sum += sum_metada_v2(currentNode.children[val]);
      }
    }
  }

  return sum;
}

/* Function prototypes */
static int solve_part1(FILE *file);
static int solve_part2(FILE *file);
static void print_solution(int part1_result, int part2_result, double time_ms);

/* Part 1 implementation */
static int solve_part1(FILE *file) {
  Arena arena = arena_create(1024 * 1024 * 40); /* 2MB arena */
  Numbers arr = NULL;
  Node root = {0};
  int result = 0;
  int value;
  arrinit(arr, &arena);

  while (fscanf(file, "%d", &value) == 1) {
    arrpush(arr, value);
  }

  root = parse_node(&arr, &arena);

  result = sum_metada(root);
  arena_destroy(&arena);
  return result;
}

/* Part 2 implementation */
static int solve_part2(FILE *file) {
  Arena arena = arena_create(1024 * 1024 * 2); /* 4MB arena */
  Numbers arr = {0};
  Node root;
  int result = 0;

  int value;
  while (fscanf(file, "%d", &value) == 1) {
    arrpush(arr, value);
  }

  root = parse_node(&arr, &arena);

  result = sum_metada_v2(root);
  arena_destroy(&arena);
  return result;
}

/* Print formatted solution */
static void print_solution(int part1_result, int part2_result, double time_ms) {
  printf("=== day_8 Results ===\n");
  printf("Part 1: %d\n", part1_result);
  printf("Part 2: %d\n", part2_result);
  printf("Time: %.3f ms\n", time_ms);
  printf("===================\n");
}

/* Main function */
int main(int argc, char **argv) {
  const char *filename;
  FILE *file;
  clock_t start, end;
  double time_spent;
  int part1_result, part2_result;

  /* Determine input filename */
  if (argc > 1) {
    filename = argv[1];
  } else {
    /* Default to input.txt in the same directory as this solution */
    filename =
        "/Users/alfonso.alvarez/github/ponchoalv/aocc/src/2018/day08/input.txt";
  }

  /* Open input file */
  file = fopen(filename, "r");
  if (!file) {
    printf("Error: Could not open file '%s'\n", filename);
    return 1;
  }

  /* Solve part 1 */
  start = clock();
  part1_result = solve_part1(file);

  /* Reset file pointer for part 2 */
  rewind(file);

  /* Solve part 2 */
  part2_result = solve_part2(file);
  end = clock();

  fclose(file);

  /* Calculate time */
  time_spent = ((double)(end - start)) * 1000.0 / CLOCKS_PER_SEC;

  /* Print results */
  if (part1_result >= 0 && part2_result >= 0) {
    print_solution(part1_result, part2_result, time_spent);
  } else {
    printf("Error: Failed to solve problem\n");
    return 1;
  }

  return 0;
}
