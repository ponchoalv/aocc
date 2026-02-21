/* Advent of Code Template for day_9
 * Generated template for solving AoC problems
 * Keep this file C89 compatible!
 */

#include <stdio.h>
#include <string.h>
#include <time.h>

#define ARENA_IMPLEMENTATION
#include "../../../libs/arena.h"

#define PCH_REALLOC(A, P, N) arena_realloc(A, P, N, sizeof(void *))
#define PCH_FREE(A, P) ((void)0)

#define PCH_DS_IMPLEMENTATION
#include "../../../libs/pch_ds.h"

/* Problem-specific data structures */
typedef long int *Marbles;

typedef struct Marble
{
    struct Marble *next;
    struct Marble *previous;
    long int value;
} MarbleList;

/* Function prototypes */
int solve_part1(FILE *file);
size_t solve_part2(FILE *file);
static void print_solution(int part1_result, size_t part2_result, double time_ms);

void print_marbles(Marbles marbles, size_t lmi, int player)
{
    size_t i;
    long int value;
    printf("[%d]", player >= 0 ? player : -1);
    arrforeach(i, value, marbles)
    {
        if (i == lmi)
        {
            printf(" (%ld) ", value);
        }
        else
        {
            printf(" %ld ", value);
        }
    }
    printf("\n");
}

/* Part 1 implementation */
bint solve_part1(FILE *file)
{
    Arena arena = arena_create(mega_byte); /* 1MB arena */
    MarbleList *marbles = NULL;
    MarbleList *marble = NULL;

    size_t players;
    int last_marble_worth;
    size_t i, j;

    int max_score = 0;
    int last_marble_score = 0;
    int *players_arr = NULL;

    fscanf(file, "%zu players; last marble is worth %d points", &players, &last_marble_worth);
    printf("players: %zu, last marble is worth %d\n", players, last_marble_worth);

    marbles = arena_malloc(&arena, sizeof(MarbleList), sizeof(void *));
    marbles->next = marbles;
    marbles->previous = marbles;
    marbles->value = last_marble_score;

    players_arr = arena_calloc(&arena, players, sizeof(int), sizeof(void *));
    for (i = 0; last_marble_score <= last_marble_worth; i++)
    {

        if (last_marble_score == 0)
        {

            last_marble_score++;
            marble = arena_malloc(&arena, sizeof(MarbleList), sizeof(void *));
            marbles->next = marble;
            marbles->previous = marble;
            marble->value = last_marble_score;
            marble->next = marbles;
            marble->previous = marbles;
            marbles = marble;
        }
        else if ((last_marble_score + 1) % 23 == 0)
        {

            for (j = 0; j < 7; j++)
            {
                marbles = marbles->previous;
            }

            players_arr[i % players] += last_marble_score + 1;
            players_arr[i % players] += marbles->value;
            marble = marbles;

            marbles = marbles->next;

            marbles->previous = marbles->previous->previous;
            marbles->previous->next = marbles;

            if (players_arr[i % players] > max_score)
            {
                max_score = players_arr[i % players];
            }

            last_marble_score += 1;
        }
        else
        {

            last_marble_score++;

            marble = arena_malloc(&arena, sizeof(MarbleList), sizeof(void *));
            marbles = marbles->next;
            marble->previous = marbles;
            marble->next = marbles->next;
            marble->value = last_marble_score;
            marbles->next->previous = marble;
            marbles->next = marble;
            marbles = marble;
        }
    }

    arena_destroy(&arena);
    return max_score;
}

/* Part 2 implementation */
size_t solve_part2(FILE *file)
{
    Arena arena = arena_create(mega_byte * 256); /* 256MB arena */
    MarbleList *marbles = NULL;
    MarbleList *marble = NULL;

    size_t players;
    size_t last_marble_worth;
    size_t i, j;

    size_t max_score = 0;
    size_t last_marble_score = 0;
    size_t *players_arr = NULL;

    fscanf(file, "%zu players; last marble is worth %zu points", &players, &last_marble_worth);
    printf("players: %zu, last marble is worth %zu\n", players, last_marble_worth);

    last_marble_worth = last_marble_worth * 100;
    marbles = arena_malloc(&arena, sizeof(MarbleList), sizeof(void *));
    marbles->next = marbles;
    marbles->previous = marbles;
    marbles->value = last_marble_score;

    players_arr = arena_calloc(&arena, players, sizeof(size_t), sizeof(void *));
    for (i = 0; last_marble_score <= last_marble_worth; i++)
    {
        if (last_marble_score == 0)
        {
            last_marble_score++;
            marble = arena_malloc(&arena, sizeof(MarbleList), sizeof(void *));
            marbles->next = marble;
            marbles->previous = marble;
            marble->value = last_marble_score;
            marble->next = marbles;
            marble->previous = marbles;
            marbles = marble;
        }
        else if ((last_marble_score + 1) % 23 == 0)
        {
            for (j = 0; j < 7; j++)
            {
                marbles = marbles->previous;
            }

            players_arr[i % players] += last_marble_score + 1;
            players_arr[i % players] += marbles->value;
            marble = marbles;

            marbles = marbles->next;

            marbles->previous = marbles->previous->previous;
            marbles->previous->next = marbles;
            if (players_arr[i % players] > max_score)
            {
                max_score = players_arr[i % players];
            }
            last_marble_score += 1;
        }
        else
        {
            last_marble_score++;
            marble = arena_malloc(&arena, sizeof(MarbleList), sizeof(void *));
            marbles = marbles->next;

            marble->previous = marbles;
            marble->next = marbles->next;
            marble->value = last_marble_score;
            marbles->next->previous = marble;
            marbles->next = marble;
            marbles = marble;
        }
    }

    arena_destroy(&arena);
    return max_score;
}

/* Print formatted solution */
static void print_solution(int part1_result, size_t part2_result, double time_ms)
{
    printf("=== day_9 Results ===\n");
    printf("Part 1: %d\n", part1_result);
    printf("Part 2: %zu\n", part2_result);
    printf("Time: %.3f ms\n", time_ms);
    printf("===================\n");
}

/* Main function */
int main(int argc, char **argv)
{
    const char *filename;
    FILE *file;
    clock_t start, end;
    double time_spent;
    int part1_result;
    size_t part2_result;

    /* Determine input filename */
    if (argc > 1)
    {
        filename = argv[1];
    }
    else
    {
        /* Default to input.txt in the same directory as this solution */
        filename = "input.txt";
    }

    /* Open input file */
    file = fopen(filename, "r");
    if (!file)
    {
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
    if (part1_result >= 0 && part2_result >= 0)
    {
        print_solution(part1_result, part2_result, time_spent);
    }
    else
    {
        printf("Error: Failed to solve problem\n");
        return 1;
    }

    return 0;
}
