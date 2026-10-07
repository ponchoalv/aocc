/* Advent of Code Template for day_17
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

/* Problem-specific data structures */
typedef struct
{
    Vec2 key;
    char value;
} Tile;

/* Function prototypes */
static int solve_part1(FILE *file);
static int solve_part2(void);
static void print_solution(int part1_result, int part2_result, double time_ms);
static void parse_input(FILE *file, Tile **clay, char **grid, int *mixx, int *maxx, int *miny, int *maxy, int *width,
                        int *spring_pos);
/* static void print_grid(char *grid, int width); */
static void simulate_spring_water_fall(char *grid, int width, int height, Vec2 spring_pos, Arena *arena);
static size_t count_water_spring(const char *grid, const char *ws);

static char *grid = NULL;
static Arena arena = {0};

/* Part 1 implementation */
static int solve_part1(FILE *file)
{

    int maxx = 0;
    int maxy = 0;
    int miny = INT_MAX;
    int minx = INT_MAX;
    int width;
    int spring_pos_x;
    Vec2 spring_pos = {0};
    Tile *clay = NULL;

    arena = arena_create(mega_byte * 2); /* 2MB arena */
    bhinit(clay, &arena);
    arrinit(grid, &arena);

    parse_input(file, &clay, &grid, &minx, &maxx, &miny, &maxy, &width, &spring_pos_x);


    spring_pos.x = spring_pos_x;
    spring_pos.y = miny;
    simulate_spring_water_fall(grid, width, maxy + 1, spring_pos, &arena);
    return (int)count_water_spring(grid, "~|");
}

/* Part 2 implementation */
static int solve_part2(void)
{
    return (int)count_water_spring(grid, "~");
}

/* Print formatted solution */
static void print_solution(int part1_result, int part2_result, double time_ms)
{
    printf("=== day_17 Results ===\n");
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
    part2_result = solve_part2();

#if defined(_WIN32)
    QueryPerformanceCounter(&end);
    time_spent = (double)(end.QuadPart - start.QuadPart) * 1000.0 / (double)frequency.QuadPart;
#else
    gettimeofday(&end, NULL);
    time_spent = (double)(end.tv_sec - start.tv_sec) * 1000.0;
    time_spent += (end.tv_usec - start.tv_usec) / 1000.0;
#endif

    fclose(file);
    arena_destroy(&arena);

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

static void parse_input(FILE *file, Tile **clay, char **grid, int *minx, int *maxx, int *miny, int *maxy, int *width,
                        int *spring_pos)
{
    char line[256] = {0};
    int single = 0;
    int lh = 0;
    int rh = 0;
    Vec2 pos = {0};
    int x = 0, y = 0, i = 0;

    while (fgets(line, sizeof(line), file))
    {
        // printf("%s", line);
        if (sscanf(line, "x=%d, y=%d..%d\n", &single, &lh, &rh) == 3)
        {
            // printf("en x tenes = %d, en y (%d, %d)\n", single, lh, rh);
            for (i = lh; i <= rh; i++)
            {
                pos.x = single;
                pos.y = i;
                bhput(*clay, pos, '#');
            }
            if (rh > *maxy)
            {
                *maxy = rh;
            }

            if (lh < *miny)
            {
                *miny = lh;
            }

            if (single > *maxx)
            {
                *maxx = single;
            }

            if (single < *minx)
            {
                *minx = single;
            }
        }
        else if (sscanf(line, "y=%d, x=%d..%d\n", &single, &lh, &rh) == 3)
        {
            // printf("en y tenes = %d, en x (%d, %d)\n", single, lh, rh);
            for (i = lh; i <= rh; i++)
            {
                pos.y = single;
                pos.x = i;

                bhput(*clay, pos, '#');
            }
            if (rh > *maxx)
            {
                *maxx = rh;
            }

            if (single > *maxy)
            {
                *maxy = single;
            }

            if (single < *miny)
            {
                *miny = single;
            }

            if (lh < *minx)
            {
                *minx = lh;
            }
        }
    }

    *width = (*maxx + 2) - (*minx - 1);
    *spring_pos = 500 - (*minx - 1);
    for (y = 0; y < *maxy + 1; y++)
    {
        for (x = *minx - 1; x < *maxx + 2; x++)
        {
            pos.x = x;
            pos.y = y;
            // printf("%s", bhgeti(grid, pos) == -1 ? "." : "#");
            if (x == 500 && y == 0)
            {
                arrpush(*grid, '+');
            }
            else
            {
                arrpush(*grid, bhgeti(*clay, pos) == -1 ? '.' : '#');
            }
        }
    }
}

/* static void print_grid(char *grid, int width) */
/* { */
/*     char c; */
/*     size_t idx; */
/*     arrforeach(idx, c, grid) */
/*     { */
/*         if ((idx + 1) % width == 0) */
/*         { */
/*             printf("%c\n", c); */
/*         } */
/*         else */
/*         { */
/*             printf("%c", c); */
/*         } */
/*     } */
/* } */

static void simulate_spring_water_fall(char *grid, int width, int height, Vec2 spring_pos, Arena *arena)
{
    Vec2 *queue = NULL;

    rinit(queue, arena);
    rsetcap(queue, 16);

    renq(queue, spring_pos);

    while (!rempty(queue))
    {
        Vec2 new_pos = {0};
        Vec2 pos = rdeq(queue);

        // check downwards
        if (pos.y >= height)
            continue;

        // if already resting water, do not do anything
        if (grid[pos.y * width + pos.x] == '~')
            continue;

        // if it is the initial + do not change to |
        if (grid[pos.y * width + pos.x] != '+')
            grid[pos.y * width + pos.x] = '|';

        // if the next tile is outside the range do not continue
        if (pos.y + 1 >= height)
            continue;

        // if you can go downwards and is empty or in a spring, go
        if (grid[(pos.y + 1) * width + pos.x] == '.' || grid[(pos.y + 1) * width + pos.x] == '|')
        {
            new_pos.x = pos.x;
            new_pos.y = pos.y + 1;
            if (new_pos.y != height)
                renq(queue, new_pos);
        }
        // if we are in the last row do not try to move to the sides
        else if (pos.y != height)
        {
            int x = 0;
            int rx = pos.x;
            int lx = pos.x;
            // we need to move to the sides and track if we have wall on each side, not sure about the drop_
            int right_wall = 0;
            int left_wall = 0;
            int drop_left = 0;
            int drop_right = 0;

            // go right
            for (rx = pos.x; rx < width; ++rx)
            {
                // if we reach a clay on the right, stop moving and record that.
                if (grid[pos.y * width + rx] == '#' && grid[(pos.y + 1) * width + rx] != '.')
                {
                    right_wall = 1;
                    break;
                }
                // | or . won't prevent water to drop / we don't need else if due the break in previous statement
                if (pos.y != height && (grid[(pos.y + 1) * width + rx] == '.' || grid[(pos.y + 1) * width + rx] == '|'))
                {
                    drop_right = 1;
                    break;
                }
            }

            // go left
            for (lx = pos.x; lx >= 0; --lx)
            {
                if (grid[pos.y * width + lx] == '#' && grid[(pos.y + 1) * width + lx] != '.')
                {
                    left_wall = 1;
                    break;
                }

                // | or . won't prevent water to drop
                if (pos.y != height && (grid[(pos.y + 1) * width + lx] == '.' || grid[(pos.y + 1) * width + lx] == '|'))
                {
                    drop_left = 1;
                    break;
                }
            }

            // water is trapped within walls and should rest and we mod the grid with (~) in those tiles
            if (right_wall && left_wall)
            {
                if (pos.y - 1 >= 0)
                {
                    new_pos.x = pos.x;
                    new_pos.y = pos.y - 1;
                    renq(queue, new_pos);
                }

                for (x = lx + 1; x < rx; ++x)
                {
                    grid[pos.y * width + x] = '~';
                }
            }

            // water is dropping from left or right the grid would be (|) in those tiles and it should drop from right or left
            if (drop_right || drop_left)
            {
                // if drops from both sides we should enque a drop on right side (rx) and left side (lx)
                if (drop_right && drop_left)
                {
                    new_pos.x = rx;
                    new_pos.y = pos.y;
                    renq(queue, new_pos);

                    new_pos.x = lx;
                    new_pos.y = pos.y;
                    renq(queue, new_pos);
                }
                else if (drop_right)
                {
                    new_pos.x = rx;
                    new_pos.y = pos.y;
                    renq(queue, new_pos);
                }
                else if (drop_left)
                {
                    new_pos.x = lx;
                    new_pos.y = pos.y;
                    renq(queue, new_pos);
                }

                // if the water is dropping in that level and it wasn't set as ~ it should be |
                for (x = lx + 1; x < rx; ++x)
                {
                    if (grid[pos.y * width + x] == '.')
                        grid[pos.y * width + x] = '|';
                }
            }
        }
    }
}

static size_t count_water_spring(const char *grid, const char *ws)
{
    size_t result = 0;
    char c = {0};
    size_t idx = 0;
    arrforeach(idx, c, grid)
    {
        if (strchr(ws, c))
            ++result;
    }
    return result;
}
