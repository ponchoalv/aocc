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
static int solve_part2(FILE *file);
static void print_solution(int part1_result, int part2_result, double time_ms);

/* Part 1 implementation */
static int solve_part1(FILE *file)
{
    Arena arena = arena_create(mega_byte * 2); /* 1MB arena */
    int result = 0;
    char line[256];
    int single = 0;
    int lh = 0, rh = 0;
    int maxx = 0;
    int maxy = 0;
    int minx = INT_MAX;
    Tile *grid = NULL;
    int i = 0;

    bhinit(grid, &arena);

    /* TODO: Implement part 1 solution here
     * Example: reading line by line
     * while (fgets(line, sizeof(line), file)) {
     *     // Process each line
     *     // Use sscanf to parse structured data: sscanf(line, "%d %d", &a, &b);
     * }
     *
     * Example: reading integers directly
     * int value;
     * while (fscanf(file, "%d", &value) == 1) {
     *     // Process each integer
     * }
     */

    /* Remove this placeholder code and implement your solution */
    while (fgets(line, sizeof(line), file))
    {
        // printf("%s", line);
        if (sscanf(line, "x=%d, y=%d..%d\n", &single, &lh, &rh) == 3)
        {
            // printf("en x tenes = %d, en y (%d, %d)\n", single, lh, rh);
            for (i = lh; i <= rh; i++)
            {
                Vec2 pos = {0};

                pos.x = single;
                pos.y = i;
                bhput(grid, pos, '#');
            }
            if (rh > maxy)
            {
                maxy = rh;
            }

            if (single > maxx)
            {
                maxx = single;
            }

            if (single < minx)
            {
                minx = single;
            }
        }
        else if (sscanf(line, "y=%d, x=%d..%d\n", &single, &lh, &rh) == 3)
        {
            // printf("en y tenes = %d, en x (%d, %d)\n", single, lh, rh);
            for (i = lh; i <= rh; i++)
            {
                Vec2 pos = {0};

                pos.y = single;
                pos.x = i;

                bhput(grid, pos, '#');
            }
            if (rh > maxx)
            {
                maxx = rh;
            }

            if (single > maxy)
            {
                maxy = single;
            }

            if (lh < minx)
            {
                minx = lh;
            }
        }
        result++;
    }

    {
        Vec2 pos = {0};
        char *rendered = NULL;
        char c = {0};
        int width = (maxx + 2) - (minx - 1);
        int x = 0, y = 0;
        size_t idx = 0;

        arrinit(rendered, &arena);

        for (y = 0; y < maxy+1; y++)
        {
            for (x = minx - 1; x < maxx + 2; x++)
            {
                pos.x = x;
                pos.y = y;
                // printf("%s", bhgeti(grid, pos) == -1 ? "." : "#");
                if (x == 500 && y == 0)
                {
                    arrpush(rendered, '+');
                } else {
                    arrpush(rendered, bhgeti(grid, pos) == -1 ? '.' : '#');
                }
            }
        }
            // arrpush(rendered, '\n');
            // printf("\n");

        arrforeach(idx, c, rendered)
        {
            if ((idx+1) % width == 0) {
                    printf("%c\n", c);
            } else {
                printf("%c", c);
            }
        }
    }

    arena_destroy(&arena);
    return result;
}

/* Part 2 implementation */
static int solve_part2(FILE *file)
{
    Arena arena = arena_create(mega_byte); /* 1MB arena */
    int result = 0;
    char line[256];

    /* TODO: Implement part 2 solution here */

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
    part2_result = solve_part2(file);

#if defined(_WIN32)
    QueryPerformanceCounter(&end);
    time_spent = (double)(end.QuadPart - start.QuadPart) * 1000.0 / (double)frequency.QuadPart;
#else
    gettimeofday(&end, NULL);
    time_spent = (double)(end.tv_sec - start.tv_sec) * 1000.0;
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
