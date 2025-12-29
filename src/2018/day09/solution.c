/* Advent of Code Template for day_9
 * Generated template for solving AoC problems
 * Keep this file C89 compatible!
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define AOC_IMPLEMENTATION
#include "aoc.h"

/* Problem-specific data structures */
typedef struct Marbles {
    int *items;
    size_t count;
    size_t capacity;
} Marbles;

/* Function prototypes */
static int solve_part1(FILE* file);
static int solve_part2(FILE* file);
static void print_solution(int part1_result, int part2_result, double time_ms);

/* Part 1 implementation */
static int solve_part1(FILE* file) {
    Arena arena = arena_create(1024 * 1024); /* 1MB arena */
    Marbles marbles = {0};
    int result = 0;
    int players;
    int last_marble_worth;
    size_t i;
    int value;
    int last_marble_score = 0;
    size_t last_marble_idx = 0;

    fscanf(file, "%d players; last marble is worth %d points", &players, &last_marble_worth);

    printf("players: %d, last marble is worth %d\n", players, last_marble_worth);

    aoc_da_append(&marbles, last_marble_score, &arena);

    for (i = 0; i < 9; i++) {
        if (last_marble_score == 0) {
            last_marble_score++;
            last_marble_idx++;
            aoc_da_append(&marbles, last_marble_score, &arena);
        }

        if (last_marble_idx + 2 == marbles.count) {
            aoc_da_append(&marbles, ++last_marble_score, &arena);
            last_marble_idx = marbles.count-1;
        } else {
            last_marble_idx = (last_marble_idx + 2 ) % marbles.count;
            aoc_da_insert_at(&marbles, last_marble_idx, ++last_marble_score, &arena);
        }
    }
    
    aoc_da_foreach(i, value, &marbles) {
        printf("%d ", value);
    }
    printf("\n");

    arena_destroy(&arena);
    return result;
}

/* Part 2 implementation */
static int solve_part2(FILE* file) {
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
int main(int argc, char** argv) {
    const char* filename;
    FILE* file;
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
