/* Advent of Code Template for day_3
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

#define PCH_ARENA_IMPLEMENTATION
#define PCH_DS_IMPLEMENTATION
#define PCH_DS_USE_ARENA
#include "pch_ds.h"

/* Problem-specific data structures */
typedef struct
{
    char *data;
    int width;
    int height;
} Grid;

typedef struct
{
    int part1;
    int part2;
} Result;

/* Function prototypes */
static Result solve(FILE *file);

// count squares in grid for pos x y from left to right, up to down.
int csig(Grid *grid, int x, int y)
{
    int xmd = grid->width - x;
    int ymd = grid->height - y;
    // max size of the sq sides.
    int msqs = xmd < ymd ? xmd : ymd;
    int sqcnt = 0;
    int i = 0;
    for (i = 1; i <= msqs; ++i)
    {
        int tl = grid->data[y * grid->width + x] == '#';
        int tr = grid->data[y * grid->width + (x + i)] == '#';
        int bl = grid->data[(y + i) * grid->width + x] == '#';
        int br = grid->data[(y + i) * grid->width + (x + i)] == '#';

        if (tl && tr && bl && br)
            sqcnt++;
    }

    return sqcnt;
}

// count squares and any rorated square in grid for pos x y from left to right, up to down.
int csigd(Grid *grid, int x, int y)
{
    int dy = 0;
    int dx = 1;
    int sqcnt = 0;

    for (dy = 0; y + dy < grid->height; ++dy)
    {
        for (dx = 1; x + dx < grid->width; ++dx)
        {
            // to the top right
            int x2 = x + dx; // x:1, y:1 -> x2:2 (dx=1)
            int y2 = y + dy; // x:1, y:1 -> y2:1 (dy=0)
            // to the botom left
            int x3 = x - dy; // x:1, y:1 -> x3:1 (dy=0)
            int y3 = y + dx; // x:1, y:1 -> y3:2 (dx=1)
            // to the bottom right
            int x4 = x + dx - dy; // x:1, y:1 -> x4:2 (dy=0, dx=1)
            int y4 = y + dy + dx; // x:1, y:1 -> x3:2 (dy=0, dx=1)

            // I don't need to keep looking into dx if dy (y4) already out of bounds.
            if (y4 > grid->height) break;

            if (x3 >= 0 && x4 >= 0 && x4 < grid->width && y4 < grid->height)
            {
                if (grid->data[y * grid->width + x] == '#' && grid->data[y2 * grid->width + x2] == '#' &&
                    grid->data[y3 * grid->width + x3] == '#' && grid->data[y4 * grid->width + x4] == '#')
                {
                    sqcnt++;
                }
            }
        }
    }

    return sqcnt;
}

/* Part 1 implementation */
static Result solve(FILE *file)
{
    PchArena arena = {0};
    Result result = {0};
    char line[256];
    Grid grid = {0};

    arrinit(grid.data, &arena);

    /* Remove this placeholder code and implement your solution */
    while (fgets(line, sizeof(line), file))
    {
        int line_size = strlen(line);
        arrpushn(grid.data, line, line_size - 1);
        if (grid.width == 0)
        {
            grid.width = line_size - 1;
        }
        grid.height++;
    }

    // printf("grid height %d and width %d\n", grid.height, grid.width);

    {
        int y = 0;
        int x = 0;
        for (y = 0; y < grid.height; ++y)
        {
            for (x = 0; x < grid.width; ++x)
            {
                // printf("%c", grid.data[y * grid.width + x]);
                if (grid.data[y * grid.width + x] == '#')
                {
                    result.part1 += csig(&grid, x, y);
                    result.part2 += csigd(&grid, x, y);
                }
            }
            // puts("");
        }
    }

    pch_arena_destroy(&arena);
    
    // 329 part1
    // 1622 part2
    return result;
}

/* Main function */
int main(int argc, char **argv)
{
    const char *filename;
    FILE *file;
    double time_spent;
    Result result;

#if defined(_WIN32)
    LARGE_INTEGER frequency, start, end;
    QueryPerformanceFrequency(&frequency);
#else
    struct timeval start, end;
#endif

    if (argc > 1)
    {
        filename = argv[1];
    }
    else
    {
        filename = "input.txt";
    }

    if (!OPEN_FILE(file, filename, "r"))
    {
        printf("Error: Could not open file '%s'\n", filename);
        return 1;
    }

#if defined(_WIN32)
    QueryPerformanceCounter(&start);
#else
    gettimeofday(&start, NULL);
#endif

    result = solve(file);

#if defined(_WIN32)
    QueryPerformanceCounter(&end);
    time_spent = (double)(end.QuadPart - start.QuadPart) * 1000.0 / (double)frequency.QuadPart;
#else
    gettimeofday(&end, NULL);
    time_spent = (end.tv_sec - start.tv_sec) * 1000.0;
    time_spent += (end.tv_usec - start.tv_usec) / 1000.0;
#endif

    fclose(file);

    printf("part1: %d\npart2: %d\ntime spent: %.3fms\n", result.part1, result.part2, time_spent);
    return 0;
}
