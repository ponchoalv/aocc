/* Advent of Code Template for day_20
 * Generated template for solving AoC problems
 * Keep this file C89 compatible!
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <sys/time.h>
#endif

#if defined(_WIN32)
#define OPEN_FILE(file_ptr, filename, mode) (fopen_s(&(file_ptr), (filename), (mode)) == 0)
#define sscanf sscanf_s
#else
#define OPEN_FILE(file_ptr, filename, mode) (((file_ptr) = fopen((filename), (mode))) != NULL)
#endif

#define ARENA_IMPLEMENTATION
#include "arena.h"

#define PCH_REALLOC(A, P, N) (arena_realloc(A, P, N, sizeof(void *)))
#define PCH_FREE(A, P) ((void)0)

#define PCH_DS_IMPLEMENTATION
#include "pch_ds.h"

typedef struct
{
    int x;
    int y;
} Vec2;

typedef struct
{
    Vec2 key;
    int value;
} TileElement;


Vec2 up(Vec2 point)
{
    Vec2 p = point;
    p.y -= 1;
    return p;
}

Vec2 down(Vec2 point)
{
    Vec2 p = point;
    p.y += 1;
    return p;
}

Vec2 left(Vec2 point)
{
    Vec2 p = point;
    p.x -= 1;
    return p;
}

Vec2 right(Vec2 point)
{
    Vec2 p = point;
    p.x += 1;
    return p;
}

/* Function prototypes */
static int solve_part1(FILE *file);
static int solve_part2(FILE *file);
static void print_solution(int part1_result, int part2_result, double time_ms);
static int get_doors_further(char *regex, Arena *arena);
static void walk_regex(char *regex, Vec2 **from, TileElement **tiles);

static void walk_regex(char *regex, Vec2 **stack, TileElement **tiles)
{
    Vec2 current = {0};
    int next_distance = 0;
    int idx = 0;

    current = arrpop(*stack);
    // esto lo tengo que cambiar por un BSF me parece.
    while (*regex != '$')
    {
        switch (*regex++)
        {
        case '^':
            bhput(*tiles, current, 0);
            break;
        case 'N':
            next_distance = bhget(*tiles, current) + 1;
            current = up(current);
            idx = bhgeti(*tiles, current);
            if(idx >= 0) {
                int dist_next_door = (*tiles)[idx].value;
                bhput(*tiles, current, next_distance < dist_next_door ? next_distance : dist_next_door);
            } else {
                bhput(*tiles, current, next_distance);
            }
            break;
        case 'S':
            next_distance = bhget(*tiles, current) + 1;
            current = down(current);
            idx = bhgeti(*tiles, current);
            if(idx >= 0) {
                int dist_next_door = (*tiles)[idx].value;
                bhput(*tiles, current, next_distance < dist_next_door ? next_distance : dist_next_door);
            } else {
                bhput(*tiles, current, next_distance);
            }
            break;
        case 'E':
            next_distance = bhget(*tiles, current) + 1;
            current = right(current);
            idx = bhgeti(*tiles, current);
            if(idx >= 0) {
                int dist_next_door = (*tiles)[idx].value;
                bhput(*tiles, current, next_distance < dist_next_door ? next_distance : dist_next_door);
            } else {
                bhput(*tiles, current, next_distance);
            }
            break;
        case 'W':
            next_distance = bhget(*tiles, current) + 1;
            current = left(current);
            idx = bhgeti(*tiles, current);
            if(idx >= 0) {
                int dist_next_door = (*tiles)[idx].value;
                bhput(*tiles, current, next_distance < dist_next_door ? next_distance : dist_next_door);
            } else {
                bhput(*tiles, current, next_distance);
            }
            break;
        case '(':
            arrpush(*stack, current);
            break;
        case '|': {
            current = arrlast(*stack);
            break;
        case ')':
            current = arrpop(*stack);
            break;
        case '$':
            return;
            }
        }
    }
}
// SW(NN|S)WW
// V<(NN)WW
// VW(S)WW

static int get_doors_further(char *regex, Arena *arena)
{
    TileElement *tiles = NULL;
    TileElement tile = {0};
    size_t idx = 0;
    Vec2 init_pos = {0, 0};
    Vec2 *stack = NULL;
    int result = 0;

    arrinit(stack, arena);
    bhinit(tiles, arena);
    arrpush(stack, init_pos);

    walk_regex(regex, &stack, &tiles);

    arrforeach(idx, tile, tiles)
    {
        if (tile.value > result) result = tile.value;
    }

    return result;
}


static int get_rooms_more_than_1000(char *regex, Arena *arena)
{
    TileElement *tiles = NULL;
    TileElement tile = {0};
    size_t idx = 0;
    Vec2 init_pos = {0, 0};
    Vec2 *stack = NULL;
    int result = 0;

    arrinit(stack, arena);
    bhinit(tiles, arena);
    arrpush(stack, init_pos);

    walk_regex(regex, &stack, &tiles);

    arrforeach(idx, tile, tiles)
    {
        if (tile.value >= 1000) result++;
    }

    return result;
}

/* Part 1 implementation */
static int solve_part1(FILE *file)
{
    Arena arena = arena_create(mega_byte * 8); /* 1MB arena */
    int result = 0;
    char line[14031];

    /* Remove this placeholder code and implement your solution */
    while (fgets(line, sizeof(line), file))
    {
        result = get_doors_further(line, &arena);
        break;
    }

    arena_destroy(&arena);
    // Your puzzle answer was 4239.
    return result;
}

/* Part 2 implementation */
static int solve_part2(FILE *file)
{
   Arena arena = arena_create(mega_byte * 8); /* 1MB arena */
    int result = 0;
    char line[14031];

    /* Remove this placeholder code and implement your solution */
    while (fgets(line, sizeof(line), file))
    {
        result = get_rooms_more_than_1000(line, &arena);
        break;
    }

    arena_destroy(&arena);
    // Your puzzle answer was 8205.
    return result;
}

/* Print formatted solution */
static void print_solution(int part1_result, int part2_result, double time_ms)
{
    printf("=== day_20 Results ===\n");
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
    double time_spent;
    int part1_result, part2_result;

#if defined(_WIN32)
    LARGE_INTEGER frequency, start, end;
    QueryPerformanceFrequency(&frequency);
#else
    struct timeval start, end;
#endif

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
    if (!OPEN_FILE(file, filename, "r"))
    {
        printf("Error: Could not open file '%s'\n", filename);
        return 1;
    }

    /* Solve part 1 */
#if defined(_WIN32)
    QueryPerformanceCounter(&start);
#else
    gettimeofday(&start, NULL);
#endif

    part1_result = solve_part1(file);

    /* Reset file pointer for part 2 */
    rewind(file);

    /* Solve part 2 */
    part2_result = solve_part2(file);

#if defined(_WIN32)
    QueryPerformanceCounter(&end);
    time_spent = (double)(end.QuadPart - start.QuadPart) * 1000.0 / (double)frequency.QuadPart;
#else
    gettimeofday(&end, NULL);
    time_spent = (end.tv_sec - start.tv_sec) * 1000.0;
    time_spent += (end.tv_usec - start.tv_usec) / 1000.0;
#endif

    fclose(file);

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
