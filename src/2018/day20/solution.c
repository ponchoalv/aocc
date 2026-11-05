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
static void build_grid(char *grid, char *regex, Vec2 *grid_size, Arena *arena);


static size_t walk_regex(char *regex, Vec2 **from, TileElement **tiles)
{
    Vec2 next_door = {0};
    Vec2 next_empty = {0};
    size_t idx = 0;
    Vec2 cur_from = {0};

    // esto lo tengo que cambiar por un BSF me parece.
    while (*regex != '$')
    {
        ++idx;
        switch (*regex++)
        {
        case '^':
            /* printf("at ^ %s\n", regex); */

            bhput(*tiles, **from, '.');
            break;
        case 'N':
            /* printf("at N %s\n", regex); */
            arrforeach(idx, cur_from, *from)
            {
                next_door.x = cur_from.x;
                next_door.y = cur_from.y - 1;

                next_empty.x = next_door.x;
                next_empty.y = next_door.y - 1;

                bhput(*tiles, next_door, '-');
                bhput(*tiles, next_empty, '.');
                (*from)[idx] = next_empty;
            }
            break;
        case 'S':
            /* printf("at S %s\n", regex); */
            arrforeach(idx, cur_from, *from)
            {
                next_door.x = cur_from.x;
                next_door.y = cur_from.y + 1;

                next_empty.x = next_door.x;
                next_empty.y = next_door.y + 1;

                bhput(*tiles, next_door, '-');
                bhput(*tiles, next_empty, '.');
                (*from)[idx] = next_empty;
            }
            break;
        case 'E':
            /* printf("at E %s\n", regex); */

            arrforeach(idx, cur_from, *from)
            {
                next_door.x = cur_from.x + 1;
                next_door.y = cur_from.y;

                next_empty.x = next_door.x + 1;
                next_empty.y = next_door.y;

                bhput(*tiles, next_door, '|');
                bhput(*tiles, next_empty, '.');
                (*from)[idx] = next_empty;
            }
            break;
        case 'W':
            /* printf("at W %s\n", regex); */
            arrforeach(idx, cur_from, *from)
            {
                next_door.x = cur_from.x - 1;
                next_door.y = cur_from.y;
                next_empty.x = next_door.x - 1;
                next_empty.y = next_door.y;

                bhput(*tiles, next_door, '|');
                bhput(*tiles, next_empty, '.');
                (*from)[idx] = next_empty;
            }
            break;
        case '(':
            /* printf("at ( %s\n", regex); */
            arrpush(*from, arrlast(*from));
            /* printf("from (%d, %d)\n", from.x, from.y); */
            regex += walk_regex(regex, from, tiles);

            break;
        case '|': {
            if (arrlen(*starting_pos) > 0)
            {
                Vec2 sp = arrlast(*starting_pos);
                walk_regex(regex, sp, tiles);
            }
            /* printf("at | %s\n", regex); */

            break;
        case ')':
            /* from = prev_from; */
            /* printf("at ) %s\n", regex); */
            if (arrlen(*starting_pos) > 0) arrpop(*starting_pos);
            break;
        case '$':
            return idx;
        }
    }
    return  idx;
}
// SW(NN|S)WW
// V<(NN)WW
// VW(S)WW

static void build_grid(char *grid, char *regex, Vec2 *grid_size, Arena *arena)
{
    TileElement *tiles = NULL;
    TileElement tile = {0};
    size_t idx = 0;
    Vec2 init_pos = {0, 0};
    Vec2 *from = NULL;
    int minx = INT_MAX;
    int miny = INT_MAX;
    int maxx = INT_MIN;
    int maxy = INT_MIN;
    int x = 0;
    int y = 0;
    size_t regex_size = 0;

    arrinit(from, arena);
    bhinit(tiles, arena);
    arrpush(from, init_pos);

    regex_size = walk_regex(regex, init_pos, &tiles);

    printf("The walked tokens was %lu\n", regex_size);

    arrforeach(idx, tile, tiles)
    {
        if (tile.key.x < minx)
            minx = tile.key.x;
        if (tile.key.y < miny)
            miny = tile.key.y;
        if (tile.key.x > maxx)
            maxx = tile.key.x;
        if (tile.key.y > maxy)


        /* printf("(%d, %d) -> %c \n", tile.key.x, tile.key.y, tile.value); */
    }

    grid_size->x = maxx - minx;
    grid_size->y = maxy - miny;

    /* printf("width: %d, height: %d\n", grid_size->x, grid_size->y); */
    for (y = 0; y <= grid_size->y; y++)
    {
        for (x = 0; x <= grid_size->x; x++)
        {
            Vec2 cur = {0};
            int idx = -1;
            cur.x = x - grid_size->x / 2;
            cur.y = y - grid_size->y / 2;
            idx = bhgeti(tiles, cur);
            if (cur.x == 0 && cur.y == 0)
                grid[y * grid_size->x + x] = 'X';
            else if (idx > -1)
                grid[y * grid_size->x + x] = tiles[idx].value;
            else
                grid[y * grid_size->x + x] = '#';
        }
        /* printf("\n"); */
    }

    printf("the width is %d and height %d\n", grid_size->x, grid_size->y);

    for (y = 1; y <= grid_size->y; y++)
    {
        for (x = 1; x <= grid_size->x; x++)
        {
            printf("%c", grid[y * grid_size->x + x]);
        }
        printf("\n");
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
    char grid[200 * 200] = {0};
    Vec2 grid_size = {0};

    /* Remove this placeholder code and implement your solution */
    while (fgets(line, sizeof(line), file))
    {
        // printf("input:\n%s\n", line);
        build_grid(grid, line, &grid_size, &arena);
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
