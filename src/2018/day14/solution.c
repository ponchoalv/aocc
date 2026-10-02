/* Advent of Code Template for day_14
 * Generated template for solving AoC problems
 * Keep this file C89 compatible!
 */

#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>

#define PCH_DS_IMPLEMENTATION
#include "pch_ds.h"

/* Keep the original digits for Part 2, including leading zeros. */
static int read_input(FILE *file, size_t *after, uint8_t **target)
{
    int c;
    *after = 0;
    do
    {
        c = fgetc(file);
    } while (c != EOF && isspace(c));

    while (c >= '0' && c <= '9')
    {
        unsigned digit = (unsigned)(c - '0');
        if (*after > ((size_t)-1 - digit) / 10)
            return 0;
        *after = *after * 10 + digit;
        arrpush(*target, (uint8_t)digit);
        c = fgetc(file);
    }
    while (c != EOF && isspace(c))
        c = fgetc(file);
    return arrlen(*target) > 0 && c == EOF && !ferror(file) && *after <= (size_t)-1 - 10;
}

static void update_position(size_t *first, size_t *second, uint8_t recipes[])
{
    size_t fval = (size_t)(recipes[*first]) + 1;
    size_t sval = (size_t)(recipes[*second]) + 1;

    *first += fval;
    while (*first >= arrlen(recipes))
        *first -= arrlen(recipes);
    *second += sval;
    while (*second >= arrlen(recipes))
        *second -= arrlen(recipes);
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
static void solve_part1(size_t after, char result[11])
{
    uint8_t *recipes = NULL;
    size_t first = 0, second = 1;
    unsigned sum;
    size_t j;

    arrpush(recipes, 3);
    arrpush(recipes, 7);
    while (arrlen(recipes) < after + 10)
    {
        sum = recipes[first] + recipes[second];
        if (sum >= 10)
        {
            arrpush(recipes, 1);
            sum -= 10;
        }
        arrpush(recipes, (uint8_t)sum);
        update_position(&first, &second, recipes);
    }
    for (j = 0; j < 10; j++)
        result[j] = (char)(recipes[after + j] + '0');
    result[10] = '\0';
    arrfree(recipes);
}

static int matches_target(const uint8_t *recipes, const uint8_t *target, size_t length, size_t end)
{
    return end >= length && recipes[end - length] == target[0] &&
           memcmp(recipes + end - length, target, length) == 0;
}

/* Part 2 implementation */
static size_t solve_part2(const uint8_t *target, size_t length)
{
    uint8_t *recipes = NULL;
    size_t first = 0, second = 1;
    unsigned sum;
    size_t end, result;

    arrpush(recipes, 3);
    arrpush(recipes, 7);
    /* The target can already occur in the initial scoreboard. */
    for (end = length; end <= arrlen(recipes); end++)
        if (matches_target(recipes, target, length, end))
            goto found;

    while (1)
    {
        sum = recipes[first] + recipes[second];
        if (sum >= 10)
        {
            arrpush(recipes, 1);
            end = arrlen(recipes);
            if (matches_target(recipes, target, length, end))
                break;
            sum -= 10;
        }
        arrpush(recipes, (uint8_t)sum);
        end = arrlen(recipes);
        if (matches_target(recipes, target, length, end))
            break;
        update_position(&first, &second, recipes);
    }
found:
    result = end - length;
    arrfree(recipes);
    return result;
}

/* Print formatted solution */
static void print_solution(const char *part1_result, size_t part2_result, double time_ms)
{
    printf("=== day_14 Results ===\n");
    printf("Part 1: %s\n", part1_result);
    printf("Part 2: %zu\n", part2_result);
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
    char part1_result[11];
    size_t after, part2_result;
    uint8_t *target = NULL;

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

    if (!read_input(file, &after, &target))
    {
        printf("Error: Expected one decimal recipe count in '%s'\n", filename);
        arrfree(target);
        fclose(file);
        return 1;
    }
    fclose(file);

    /* Solve part 1 */
    gettimeofday(&start, NULL);
    solve_part1(after, part1_result);

    /* Solve part 2 */
    part2_result = solve_part2(target, arrlen(target));
    gettimeofday(&end, NULL);
    arrfree(target);

    /* Calculate time */
    time_spent = (end.tv_sec - start.tv_sec) * 1000.0;
    time_spent += (end.tv_usec - start.tv_usec) / 1000.0;

    print_solution(part1_result, part2_result, time_spent);
    return 0;
}
