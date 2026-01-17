/* Advent of Code Template for day_12
 * Generated template for solving AoC problems
 * Keep this file C89 compatible!
 */

// #..#.#..##......###...###
// 1001010011000000111000111
// 1001010011000000111000111
// 1110001110000001100101001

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

/* Problem-specific data structures */
typedef struct
{
    char *key;
    char value;
} Rules;

typedef struct
{
    int key;
    int value;
} Diffs;

/* Function prototypes */
static int solve_part1(FILE *file);
static size_t solve_part2(FILE *file);
static void print_solution(int part1_result, size_t part2_result, double time_ms);

/* Part 1 implementation */
static int solve_part1(FILE *file)
{
    Arena arena = arena_create(mega_byte * 1024);
    int result = 0;
    char *line = NULL;
    char *buff = NULL;
    char *temp_key = NULL;
    Rules *rules = NULL;
    size_t linecap = 0;
    ssize_t linelen;
    char *bits = NULL;
    char *temp_bits = NULL;
    size_t i = 0, j = 0, bitslen = 0, k = 0;
    int x = 0;
    int total_left = 0;
    int val = 0;
    int parsing_rules = 0;

    shinit(rules, &arena);
    arrinit(bits, &arena);
    arrinit(temp_bits, &arena);

    while ((linelen = getline(&line, &linecap, file)) > 0)
    {
        int len = strlen(line);
        if (isspace(line[0]))
            continue;
        if (!parsing_rules)
        {

            for (i = 0; i < (size_t)len; i++)
            {
                if (line[i] == '.' || line[i] == '#')
                {
                    arrpush(bits, line[i]);
                }
                if (line[i] == '\n')
                    parsing_rules = 1;
            }
        }
        else
        {

            buff = line;
            while (!isspace(*buff++))
                ;
            buff--;
            *buff = '\0';
            buff++;
            temp_key = strdup(line);
            while (!isspace(*buff++))
                ;

            shput(rules, temp_key, *buff);
        }
    }

    temp_key = NULL;
    arrinit(temp_key, &arena);
    bitslen = arrlen(bits);

    for (j = 0; j < 20; j++)
    {
        size_t new_len = bitslen;
        size_t add_left = 0;
        size_t add_right = 0;

        if (bits[0] == '#')
        {
            add_left = 3;
        }
        else if (bits[1] == '#')
        {
            add_left = 2;
        }
        else if (bits[2] == '#')
        {
            add_left = 1;
        }

        total_left += add_left;

        if (bits[bitslen - 1] == '#')
        {
            add_right = 3;
        }
        else if (bits[bitslen - 2] == '#')
        {
            add_right = 2;
        }
        else if (bits[bitslen - 3] == '#')
        {
            add_right = 1;
        }

        new_len = new_len + add_left + add_right;

        arrclear(temp_bits);
        for (i = 0; i < add_left; i++)
        {
            arrpush(temp_bits, '.');
        }
        for (i = 0; i < bitslen; i++)
        {
            arrpush(temp_bits, bits[i]);
        }
        for (i = 0; i < add_right; i++)
        {
            arrpush(temp_bits, '.');
        }

        arrclear(bits);

        for (i = 0; i < new_len; i++)
        {
            if (i < 2 || i > new_len - 2)
            {
                arrpush(bits, '.');
                continue;
            }
            arrclear(temp_key);
            for (k = 0; k < 5; k++)
            {
                arrpush(temp_key, temp_bits[(i - 2 + k)]);
            }

            arrpush(temp_key, '\0');

            if ((val = shgeti(rules, temp_key)) > -1 && rules[val].value == '#')
            {
                arrpush(bits, '#');
            }
            else
            {
                arrpush(bits, '.');
            }
        }

        bitslen = arrlen(bits);
    }

    for (x = 0; x < (int)arrlen(bits); x++)
    {
        val = x - total_left;
        if (bits[x] == '#')
            result += val;
    }

    for (k = 0; k < arrlen(rules); k++)
    {
        if (rules[k].key)
            free(rules[k].key);
    }

    if (line)
        free(line);

    arena_destroy(&arena);
    return result;
}

static long int get_sum(char *bits, int offset)
{
    long int val = 0, x = 0, total = 0;
    for (x = 0; x < (long int)arrlen(bits); x++)
    {
        val = x - offset;
        if (bits[x] == '#')
            total += val;
    }
    return total;
}

/* Part 2 implementation */
static size_t solve_part2(FILE *file)
{
    Arena arena = arena_create(mega_byte * 1024);
    size_t result = 0;
    char *line = NULL;
    char *buff = NULL;
    char *temp_key = NULL;
    Rules *rules = NULL;
    size_t linecap = 0;
    ssize_t linelen;
    char *bits = NULL;
    char *temp_bits = NULL;
    size_t i = 0, j = 0, bitslen = 0, k = 0;
    int total_left = 0;
    int val = 0;
    int parsing_rules = 0;
    int last_sum = 0;
    int current_sum = 0;
    Diffs *diffs = NULL;
    int current_diff = 0;
    int last_repeat = 0;

    shinit(rules, &arena);
    arrinit(bits, &arena);
    arrinit(temp_bits, &arena);
    bhinit(diffs, &arena);

    while ((linelen = getline(&line, &linecap, file)) > 0)
    {
        int len = strlen(line);
        if (isspace(line[0]))
            continue;
        if (!parsing_rules)
        {

            for (i = 0; i < (size_t)len; i++)
            {
                if (line[i] == '.' || line[i] == '#')
                {
                    arrpush(bits, line[i]);
                }
                if (line[i] == '\n')
                    parsing_rules = 1;
            }
        }
        else
        {

            buff = line;
            while (!isspace(*buff++))
                ;
            buff--;
            *buff = '\0';
            buff++;
            temp_key = strdup(line);
            while (!isspace(*buff++))
                ;

            shput(rules, temp_key, *buff);
        }
    }

    temp_key = NULL;
    arrinit(temp_key, &arena);
    bitslen = arrlen(bits);

    for (j = 0; j < 50000000000; j++)
    {
        size_t new_len = bitslen;
        size_t add_left = 4;
        size_t add_right = 4;

        total_left += add_left;
        new_len = new_len + add_left + add_right;

        arrclear(temp_bits);
        for (i = 0; i < add_left; i++)
        {
            arrpush(temp_bits, '.');
        }
        for (i = 0; i < bitslen; i++)
        {
            arrpush(temp_bits, bits[i]);
        }
        for (i = 0; i < add_right; i++)
        {
            arrpush(temp_bits, '.');
        }

        arrclear(bits);

        for (i = 0; i < new_len; i++)
        {
            if (i < 2 || i > new_len - 2)
            {
                arrpush(bits, '.');
                continue;
            }
            arrclear(temp_key);
            for (k = 0; k < 5; k++)
            {
                arrpush(temp_key, temp_bits[(i - 2 + k)]);
            }

            arrpush(temp_key, '\0');

            if ((val = shgeti(rules, temp_key)) > -1 && rules[val].value == '#')
            {
                arrpush(bits, '#');
            }
            else
            {
                arrpush(bits, '.');
            }
        }

        bitslen = arrlen(bits);
        current_sum = get_sum(bits, total_left);
        current_diff = current_sum - last_sum;

        if ((val = bhgeti(diffs, current_diff)) > -1)
        {
            diffs[val].value += 1;
            last_repeat = current_diff;
            if (diffs[val].value > 4)
                break;
        }
        else
        {
            bhput(diffs, current_diff, 1);
        }
        last_sum = current_sum;
    }

    result = (50000000000 - (j + 1)) * (size_t)last_repeat + (size_t)current_sum;

    for (k = 0; k < arrlen(rules); k++)
    {
        if (rules[k].key)
            free(rules[k].key);
    }

    if (line)
        free(line);

    arena_destroy(&arena);
    return result;
}

/* Print formatted solution */
static void print_solution(int part1_result, size_t part2_result, double time_ms)
{
    printf("=== day_12 Results ===\n");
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
    struct timeval start, end;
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
        filename = "/Users/alfonso.alvarez/github/ponchoalv/aocc/src/2018/day12/"
                   "example.txt";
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
    part1_result = solve_part1(file);

    /* Reset file pointer for part 2 */
    rewind(file);

    /* Solve part 2 */
    part2_result = solve_part2(file);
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
