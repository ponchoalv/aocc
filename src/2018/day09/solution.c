/* Advent of Code Template for day_9
 * Generated template for solving AoC problems
 * Keep this file C89 compatible!
 */

#include <stdio.h>
#include <string.h>
#include <time.h>

#define ARENA_IMPLEMENTATION
#include "../../../libs/arena.h"

#define AOC_REALLOC(A, P, N)                                                   \
  arena_realloc(A, P, N, sizeof(*(P)), __alignof__(*(P)))

#define PCH_DS_IMPLEMENTATION
#include "../../../libs/pch_ds.h"

/* Problem-specific data structures */
typedef struct Marbles {
  long int *items;
  size_t count;
  size_t capacity;
  Arena *arena;
} Marbles;

/* Function prototypes */
static int solve_part1(FILE *file);
static int solve_part2(FILE *file);
static void print_solution(int part1_result, int part2_result, double time_ms);

void print_marbles(Marbles *marbles, size_t lmi, int player) {
  size_t i;
  long int value;
  printf("[%d]", player >= 0 ? player : -1);
  arrforeach(i, value, marbles) {
    if (i == lmi) {
      printf(" (%ld) ", value);
    } else {
      printf(" %ld ", value);
    }
  }
  printf("\n");
}

/* Part 1 implementation */
static int solve_part1(FILE *file) {
  Arena arena = arena_create(mega_byte * 1); /* 1MB arena */
  Marbles marbles = {0};
  size_t players;
  size_t last_marble_worth;
  size_t i;
  int value;
  int max_score = 0;
  size_t last_marble_score = 0;
  int last_marble_idx = 0;
  int *players_arr = NULL;
  marbles.arena = &arena;

  fscanf(file, "%zu players; last marble is worth %zu points", &players,
         &last_marble_worth);
  printf("players: %zu, last marble is worth %zu\n", players,
         last_marble_worth);

  arrpush(&marbles, last_marble_score);
  players_arr = arena_calloc(&arena, players, sizeof(long int), sizeof(void *));
  for (i = 0; last_marble_score < last_marble_worth; i++) {
    if (last_marble_score == 0) {
      last_marble_idx++;
      last_marble_score++;
      arrpush(&marbles, last_marble_score);
    } else if ((last_marble_score + 1) % 23 == 0) {
      last_marble_idx -= 7;
      last_marble_idx = last_marble_idx < 0
                            ? (long int)marbles.count + last_marble_idx
                            : last_marble_idx;
      players_arr[i % players] += last_marble_score + 1;
      arrdeli(&marbles, (size_t)last_marble_idx, value);
      players_arr[i % players] += value;
      if (players_arr[i % players] > max_score) {
        max_score = players_arr[i % players];
      }
      last_marble_score += 1;
    } else if ((size_t)last_marble_idx + 2 == marbles.count) {
      last_marble_score++;
      arrpush(&marbles, last_marble_score);
      last_marble_idx = marbles.count - 1;
    } else {
      last_marble_idx = (last_marble_idx + 2) % marbles.count;
      last_marble_score++;
      arrinsat(&marbles, (size_t)last_marble_idx, last_marble_score);
    }
    /*print_marbles(&marbles, (size_t)last_marble_idx, i%players);*/
  }

  arena_destroy(&arena);
  return max_score;
}

/* Part 2 implementation */
static int solve_part2(FILE *file) {
  Arena arena = arena_create(mega_byte * 1); /* 1MB arena */
  Marbles marbles = {0};
  size_t players;
  size_t last_marble_worth;
  size_t i;
  int value;
  int max_score = 0;
  size_t last_marble_score = 0;
  int last_marble_idx = 0;
  int *players_arr = NULL;
  marbles.arena = &arena;

  fscanf(file, "%zu players; last marble is worth %zu points", &players,
         &last_marble_worth);
  printf("players: %zu, last marble is worth %zu\n", players,
         last_marble_worth);

  arrpush(&marbles, last_marble_score);
  players_arr = arena_calloc(&arena, players, sizeof(long int), sizeof(void *));
  for (i = 0; last_marble_score < last_marble_worth; i++) {
    if (last_marble_score == 0) {
      last_marble_idx++;
      last_marble_score++;
      arrpush(&marbles, last_marble_score);
    } else if ((last_marble_score + 1) % 23 == 0) {
      last_marble_idx -= 7;
      last_marble_idx = last_marble_idx < 0
                            ? (long int)marbles.count + last_marble_idx
                            : last_marble_idx;
      players_arr[i % players] += last_marble_score + 1;
      arrdeli(&marbles, (size_t)last_marble_idx, value);
      players_arr[i % players] += value;
      if (players_arr[i % players] > max_score) {
        max_score = players_arr[i % players];
      }
      last_marble_score += 1;
    } else if ((size_t)last_marble_idx + 2 == marbles.count) {
      last_marble_score++;
      arrpush(&marbles, last_marble_score);
      last_marble_idx = marbles.count - 1;
    } else {
      last_marble_idx = (last_marble_idx + 2) % marbles.count;
      last_marble_score++;
      arrinsat(&marbles, (size_t)last_marble_idx, last_marble_score);
    }
    /*print_marbles(&marbles, (size_t)last_marble_idx, i%players);*/
  }

  arena_destroy(&arena);
  return max_score;
}

/* Print formatted solution */
static void print_solution(int part1_result, int part2_result, double time_ms) {
  printf("=== day_9 Results ===\n");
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
        "/Users/alfonso.alvarez/github/ponchoalv/aocc/src/2018/day09/input.txt";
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
