/* Advent of Code Template for day_20
 * Generated template for solving AoC problems
 * Keep this file C89 compatible!
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
    char value;
} TileElement;

/* Function prototypes */
static int solve_part1(FILE *file);
static int solve_part2(FILE *file);
static void print_solution(int part1_result, int part2_result, double time_ms);
static void build_grid(char *grid, char *regex, Vec2 *grid_size, Vec2 *start_pos, Arena *arena);

static void walk_regex(char *regex, Vec2 from, TileElement **tiles, Vec2 **starting_pos)
{
    Vec2 next_door = {0};
    Vec2 next_empty = {0};
    Vec2 prev_from = {0};

    // esto lo tengo que cambiar por un BSF me parece.
    while (*regex != '$')
    {
        switch (*regex++)
        {
        case '^':
            /* printf("at ^ %s\n", regex); */
            bhput(*tiles, from, '.');
            break;
        case 'N':
            /* printf("at N %s\n", regex); */
            next_door.x = from.x;
            next_door.y = from.y - 1;
            next_empty.x = next_door.x;
            next_empty.y = next_door.y - 1;

            bhput(*tiles, next_door, '-');
            bhput(*tiles, next_empty, '.');
            from = next_empty;
            break;
        case 'S':
            /* printf("at S %s\n", regex); */
            next_door.x = from.x;
            next_door.y = from.y + 1;
            next_empty.x = next_door.x;
            next_empty.y = next_door.y + 1;

            bhput(*tiles, next_door, '-');
            bhput(*tiles, next_empty, '.');
            from = next_empty;
            break;
        case 'E':
            /* printf("at E %s\n", regex); */
            next_door.x = from.x + 1;
            next_door.y = from.y;
            next_empty.x = next_door.x + 1;
            next_empty.y = next_door.y;

            bhput(*tiles, next_door, '|');
            bhput(*tiles, next_empty, '.');
            from = next_empty;
            break;
        case 'W':
            /* printf("at W %s\n", regex); */
            next_door.x = from.x - 1;
            next_door.y = from.y;
            next_empty.x = next_door.x - 1;
            next_empty.y = next_door.y;

            bhput(*tiles, next_door, '|');
            bhput(*tiles, next_empty, '.');
            from = next_empty;
            break;
        case '(':
            /* printf("at ( %s\n", regex); */
            arrpush(*starting_pos, from);
            /* printf("from (%d, %d)\n", from.x, from.y); */
            walk_regex(regex, from, tiles, starting_pos);
            return;
            break;
        case '|':
        {
            Vec2 sp = arrlast(*starting_pos);
            /* printf("at | %s\n", regex); */
            walk_regex(regex, sp, tiles, starting_pos);
            return;
            break;
        }
        case ')':
            /* from = prev_from; */
            /* printf("at ) %s\n", regex); */
            arrpop(*starting_pos);
            break;
        case '$':
            return;
        }
    }
}
// SW(NN|S)WW
// V<(NN)WW
// VW(S)WW

static void build_grid(char *grid, char *regex, Vec2 *grid_size, Vec2 *start_pos, Arena *arena)
{
    TileElement *tiles = NULL;
    TileElement tile = {0};
    size_t idx = 0;
    Vec2 init_pos = {0, 0};
    Vec2 *starting_pos = NULL;

    arrinit(starting_pos, arena);
    bhinit(tiles, arena);

    walk_regex(regex, init_pos, &tiles, &starting_pos);

    arrforeach(idx, tile, tiles)
    {
        printf("(%d, %d) -> %c \n", tile.key.x, tile.key.y, tile.value);
    }

    printf("%s\n", regex);
    // create map of Vec2 (key) char Value
    // Add all doors (- or |) and empty . positions with negative / positive values (relative to the starting position)
    // we will need to normalise later to print it / render ir in a grid (if we need a grid at all)
    // I guess due the groups and branching this should be done with recursion
}

/* Part 1 implementation */
static int solve_part1(FILE *file)
{
    Arena arena = arena_create(mega_byte * 8); /* 1MB arena */
    int result = 0;
    char line[14031];
    char grid[50 * 50] = {0};
    Vec2 grid_size = {0};
    Vec2 start_pos = {0};

    /* Remove this placeholder code and implement your solution */
    while (fgets(line, sizeof(line), file))
    {
        // printf("input:\n%s\n", line);
        build_grid(grid, line, &grid_size, &start_pos, &arena);
        result++;
    }

    arena_destroy(&arena);
    return result;
}

/* Part 2 implementation */
static int solve_part2(FILE *file)
{
    Arena arena = arena_create(mega_byte); /* 1MB arena */
    int result = 0;
    char line[14031];

    /* Remove this placeholder code and implement your solution */
    while (fgets(line, sizeof(line), file))
    {
        /* TODO: Process each line */
        result++;
    }

    arena_destroy(&arena);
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
