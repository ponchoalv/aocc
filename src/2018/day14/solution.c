/* Advent of Code Template for day_14
 * Generated template for solving AoC problems
 * Keep this file C89 compatible!
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>

#define ARENA_IMPLEMENTATION
#include "arena.h"

#define PCH_REALLOC(A, P, N) (arena_realloc(A, P, N, sizeof(void *)))
#define PCH_FREE(A, P) ((void)0)

#define PCH_DS_IMPLEMENTATION
#include "pch_ds.h"

#define N_RECIPES 306281
#define TARGETLEN 6

static const int target[TARGETLEN] = {3, 0, 6, 2, 8, 1};
/* static const uint8_t target[TARGETLEN] = {5, 1, 5, 8, 9}; */
/* static const uint8_t target[TARGETLEN] = {5, 9, 4, 1, 4}; */
/* static const uint8_t target[TARGETLEN] = {0, 1, 2, 4, 5}; */
/* static const uint8_t target[TARGETLEN] = {9, 2, 5, 1, 0}; */

/* Problem-specific data structures */
typedef struct
{
    /* TODO: Define your data structure here */
    int placeholder;
} ProblemData;

/* Function prototypes */
static int solve_part1(void);
static int solve_part2(void);
static void print_solution(int part1_result, int part2_result, double time_ms);

void update_position(size_t *first, size_t *second, uint8_t recipes[])
{
    size_t fval = (size_t)(recipes[*first]) + 1;
    size_t sval = (size_t)(recipes[*second]) + 1;

    *first += fval;
    *first %= arrlen(recipes);
    *second += sval;
    *second %= arrlen(recipes);
}

void print_recipes(size_t first, size_t second, uint8_t *recipes)
{
    size_t i = 0;
    for (i = 0; i < arrlen(recipes); i++)
    {
        if (i == first)
        {
            printf("(%d)", recipes[i]);
        }
        else if (i == second)
        {
            printf("[%d]", recipes[i]);
        }
        else
        {
            printf("%d", recipes[i]);
        }

        if (i < arrlen(recipes) - 1)
        {
            printf(" ");
        }
    }
    printf("\n");
}

/* Part 1 implementation */
/*
 *
 *  (3)[7]
 *  (3)[7] 1  0
 *   3  7  1 [0](1) 0
 *   3  7  1  0 [1] 0 (1)
 *  (3) 7  1  0  1  0 [1] 2
 *   3  7  1  0 (1) 0  1  2 [4]
 *   3  7  1 [0] 1  0 (1) 2  4  5
 *   3  7  1  0 [1] 0  1  2 (4) 5  1
 *   3 (7) 1  0  1  0 [1] 2  4  5  1  5
 *   3  7  1  0  1  0  1  2 [4](5) 1  5  8
 *   3 (7) 1  0  1  0  1  2  4  5  1  5  8 [9]
 *   3  7  1  0  1  0  1 [2] 4 (5) 1  5  8  9  1  6
 *   3  7  1  0  1  0  1  2  4  5 [1] 5  8  9  1 (6) 7
 *   3  7  1  0 (1) 0  1  2  4  5  1  5 [8] 9  1  6  7  7
 *   3  7 [1] 0  1  0 (1) 2  4  5  1  5  8  9  1  6  7  7  9
 *   3  7  1  0 [1] 0  1  2 (4) 5  1  5  8  9  1  6  7  7  9  2
 */
static int solve_part1(void)
{
    Arena arena = arena_create(mega_byte); /* 1MB arena */
    int result = 0;
    uint8_t *recipes = NULL;
    char *score = NULL;
    size_t first = 0, second = 1;
    size_t partial_val = 0;
    size_t i = 0, j = 0;

    arrinit(recipes, &arena);
    arrinit(score, &arena);

    arrpush(recipes, 3);
    arrpush(recipes, 7);
    /* arrpush(recipes, 1); */
    /* arrpush(recipes, 0); */

    /* print_recipes(first, second, recipes); */

    for (i = 0; i < N_RECIPES + 9; i++)
    {
        partial_val = recipes[first] + recipes[second];
        if (partial_val < 10)
        {
            arrpush(recipes, partial_val);
        }
        else
        {
            arrpush(recipes, (uint8_t)(partial_val / 10));
            arrpush(recipes, (uint8_t)(partial_val % 10));
            i++;
        }
        update_position(&first, &second, recipes);
        /* print_recipes(first, second, recipes); */
    }

    for (j = 0; j < 10; j++)
    {
        arrpush(score, recipes[(N_RECIPES + j) % arrlen(recipes)] + '0');
    }
    arrpush(score, '\0');

    printf("result part 1 is %s\n", score);

    arena_destroy(&arena);
    return result;
}

/* Part 2 implementation */
static int solve_part2(void)
{
    Arena arena = arena_create(mega_byte * 1024); /* 1MB arena */
    int result = 0;
    uint8_t *recipes = NULL;
    /* char *score = NULL; */
    size_t first = 0, second = 1;
    size_t partial_val = 0;
    size_t i = 0, j = 0;
    size_t check = 0;
    size_t count_match = 0;

    arrinit(recipes, &arena);
    /* arrinit(score, &arena); */

    arrpush(recipes, 3);
    arrpush(recipes, 7);
    /* arrpush(recipes, 1); */
    /* arrpush(recipes, 0); */

    /* print_recipes(first, second, recipes); */

    /* for (i = 0; i < 6; i++) */
    /* { */
    /*     printf("%d ", target[i]); */
    /* } */
    /* printf("\n"); */

    while (1)
    {
        partial_val = recipes[first] + recipes[second];
        if (partial_val < 10)
        {
            arrpush(recipes, partial_val);
        }
        else
        {
            arrpush(recipes, (uint8_t)(partial_val / 10));
            arrpush(recipes, (uint8_t)(partial_val % 10));
            check = check > 0 ? check - 1 : check;
            /* if (check > 0) */
            /* { */
            /*     check--; */
            /* } */
            /* i++; */
        }

        update_position(&first, &second, recipes);

        /* if (check > 0) */
        /* { */
        /*     check--; */
        /* } */
        /* i++; */
        check = check > 0 ? check - 1 : check;
        if (arrlen(recipes) >= TARGETLEN)
        {
            i = arrlen(recipes) - 1;
            for (j = TARGETLEN; j > 0; j--)
            {

                /* printf("%d == %d ", recipes[i - j], target[TARGETLEN - j]); */
                if (recipes[i - j] == target[TARGETLEN - j])
                {
                    count_match += 1;
                    /* printf("%zu, %d\n", count_match, TARGETLEN); */
                }
                else
                {
                    break;
                }
            }
            /* printf("\n"); */
            /* if (i > 5 && i < 15) */
            /* { */

            /*     printf("count_match: %zu, i:%zu\n", count_match, i); */
            /* } */
            if (count_match != TARGETLEN)
            {
                check = count_match;
                count_match = 0;
            }
            else
            {
                break;
            }
        }
    }

    // 20298300
    printf("result part 2 is %zu\n", i - TARGETLEN);

    arena_destroy(&arena);
    return result;
}

/* Print formatted solution */
static void print_solution(int part1_result, int part2_result, double time_ms)
{
    printf("=== day_14 Results ===\n");
    printf("Part 1: %d\n", part1_result);
    printf("Part 2: %d\n", part2_result);
    printf("Time: %.3f ms\n", time_ms);
    printf("===================\n");
}

/* Main function */
int main(int argc, char **argv)
{
    const char *filename;
    FILE *file;
    struct timeval start, end;
    double time_spent;
    int part1_result, part2_result;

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
    gettimeofday(&start, NULL);
    part1_result = solve_part1();

    /* Reset file pointer for part 2 */
    rewind(file);

    /* Solve part 2 */
    part2_result = solve_part2();
    gettimeofday(&end, NULL);

    fclose(file);

    /* Calculate time */
    time_spent = (end.tv_sec - start.tv_sec) * 1000.0;
    time_spent += (end.tv_usec - start.tv_usec) / 1000.0;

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
