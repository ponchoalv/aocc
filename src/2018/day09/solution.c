/* Advent of Code Template for day_9
 * Generated template for solving AoC problems
 * Keep this file C89 compatible!
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define AOC_IMPLEMENTATION
#include "../../../libs/aoc.h"

/* Problem-specific data structures */
typedef struct Marbles {
  long int *items;
  size_t count;
  size_t capacity;
} Marbles;

/* Function prototypes */
static int solve_part1(FILE *file);
static int solve_part2(FILE *file);
static void print_solution(int part1_result, int part2_result, double time_ms);

void print_marbles(Marbles *marbles, size_t lmi, int player) {
  size_t i;
  long int value;
  printf("[%d]", player >= 0 ? player: -1);
  aoc_da_foreach(i, value, marbles) {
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
  Arena arena = arena_create(1024 * 1024 * 1024); /* 1MB arena */
  Marbles marbles = {0};
  int result = 0;
  int players;
  int last_marble_worth;
  size_t i;
  long int value;
  long int max_score;
  long int last_marble_score = 0;
  long int last_marble_idx = 0;
  long int *players_arr = NULL;

  fscanf(file, "%d players; last marble is worth %d points", &players,
         &last_marble_worth);

  printf("players: %d, last marble is worth %d\n", players, last_marble_worth);
  players = 10;
  last_marble_worth = 1618;

  aoc_da_append(&marbles, last_marble_score, &arena);
  players_arr = realloc(&arena, players_arr, sizeof(long int));
  /*print_marbles(&marbles, (size_t)last_marble_idx, -1);*/
  for (i = 0; last_marble_score < last_marble_worth; i++) {
    if (last_marble_score == 0) {
      last_marble_idx++;
      last_marble_score++;
      aoc_da_append(&marbles, last_marble_score, &arena);
    } else if ((last_marble_score + 1) % 23 == 0) {
      printf("last_marble_score: %ld, last_marble_idx: %ld, mables.count :%zu, mables.capacity: %zu\n", last_marble_score, last_marble_idx, marbles.count, marbles.capacity);
      last_marble_idx -= 7;
      last_marble_idx = last_marble_idx < 0
                            ? (long int)marbles.count + last_marble_idx
                            : last_marble_idx;
      printf("last_marble_score: %ld, last_marble_idx: %ld, mables.count :%zu, mables.capacity: %zu\n", last_marble_score, last_marble_idx, marbles.count, marbles.capacity);
      print_marbles(&marbles, (size_t)last_marble_idx, i%players);
      players_arr[i % players] += last_marble_score + 1;
      aoc_da_delat(&marbles, (size_t)last_marble_idx, value);
      players_arr[i % players] += value;
      if (players_arr[i % players] > max_score) {
        max_score = players_arr[i % players];
      }
      last_marble_score += 1;
      printf("last_marble_score: %ld, last_marble_idx: %ld, mables.count :%zu, mables.capacity: %zu\n", last_marble_score, last_marble_idx, marbles.count, marbles.capacity);
      print_marbles(&marbles, (size_t)last_marble_idx, i%players);
    } else if ((size_t)last_marble_idx + 2 == marbles.count) {
      last_marble_score++;  
      aoc_da_append(&marbles, last_marble_score, &arena);
      last_marble_idx = marbles.count - 1;
    } else {
      last_marble_idx = (last_marble_idx + 2) % marbles.count;
      last_marble_score++;
      aoc_da_insat(&marbles, (size_t)last_marble_idx, last_marble_score,
                   &arena);
    }
    /*print_marbles(&marbles, (size_t)last_marble_idx, i%players);*/
  }

  /*3921594 is too high*/
  /*453403 */
  /*33409 must be too low */
  /*112530 is too low*/
  /*194501 is too low*/
  /*192935 is too low*/
  printf("player turn: %zu\n", i % players);
  printf("max score %ld\n", max_score);

  arena_destroy(&arena);
  return result;
}

/* Part 2 implementation */
static int solve_part2(FILE *file) {
  Arena arena = arena_create(1024 * 1024); /* 1MB arena */
  int result = 0;
  char line[256];

  /* TODO: Implement part 2 solution here */

  /* Remove this placeholder code and implement your solution */
  while (fgets(line, sizeof(line), file)) {
    /* TODO: Process each line */
    result++;
  }

  arena_destroy(&arena);
  return result;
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
