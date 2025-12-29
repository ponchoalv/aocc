/* Advent of Code Template for day_8
 * Generated template for solving AoC problems
 * Keep this file C89 compatible!
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define AOC_IMPLEMENTATION
#define AOC_DA_INIT_CAP 256
#include "../../../libs/aoc.h"

/* Problem-specific data structures */
typedef struct {
  int *items;
  size_t capacity;
  size_t count;
} Numbers;

typedef struct Node {
  Numbers metadata;
  struct Node **items;
  size_t capacity;
  size_t count;
} Node;

Node *parse_nodes(Node *currentNode, Numbers *arr, Arena *arena) {
  int children;
  int metadata_count;
  int current_metadata_val;
  int i = 0;
  if (currentNode == NULL) {
    currentNode = malloc(arena, currentNode, 1);
  }

  aoc_da_shift(arr, children);
  aoc_da_shift(arr, metadata_count);

  if (children == 0) {
    for (i = 0; i < metadata_count; i++) {
      aoc_da_shift(arr, current_metadata_val);
      aoc_da_append(&currentNode->metadata, current_metadata_val, arena);
    }
    return currentNode;
  } else {
    for (i = 0; i < children; i++) {
      aoc_da_append(currentNode, parse_nodes(NULL, arr, arena), arena);
    }
  }

  for (i = 0; i < metadata_count; i++) {
    aoc_da_shift(arr, current_metadata_val);
    aoc_da_append(&currentNode->metadata, current_metadata_val, arena);
  }

  return currentNode;
}

int sum_metada(Node *currentNode) {
  int sum = 0;
  int val = 0;
  size_t i = 0;
  Node *cur;
  if (currentNode->count > 0) {
    aoc_da_foreach(i, cur, currentNode) { sum += sum_metada(cur); }
  }

  aoc_da_foreach(i, val, &currentNode->metadata) { sum += val; }
  return sum;
}

int sum_metada_v2(Node *currentNode) {
  int sum = 0;
  int val = 0;
  size_t i = 0;

  if (currentNode->count == 0) {
    aoc_da_foreach(i, val, &currentNode->metadata) { sum += val; }
  } else {
    aoc_da_foreach(i, val, &currentNode->metadata) {
      val -= 1;
      if (val < (int)currentNode->count && currentNode->items[val]) {
        sum += sum_metada_v2(currentNode->items[val]);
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
  Arena arena = arena_create(1024 * 1024 * 100); /* 100MB arena */
  Numbers arr = {0};
  Node *root = NULL;
  int result = 0;

  int value;
  while (fscanf(file, "%d", &value) == 1) {
    aoc_da_append(&arr, value, &arena);
  }

  root = parse_nodes(NULL, &arr, &arena);
  if (root == NULL) {
    return -1;
  }

  result = sum_metada(root);
  arena_destroy(&arena);
  return result;
}

/* Part 2 implementation */
static int solve_part2(FILE *file) {
  Arena arena = arena_create(1024 * 1024 * 101); /* 101MB arena */
  Numbers arr = {0};
  Node *root = NULL;
  int result = 0;

  int value;
  while (fscanf(file, "%d", &value) == 1) {
    aoc_da_append(&arr, value, &arena);
  }

  root = parse_nodes(NULL, &arr, &arena);
  if (root == NULL) {
    return -1;
  }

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
    filename = "input.txt";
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