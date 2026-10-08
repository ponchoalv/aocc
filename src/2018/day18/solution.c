/* Advent of Code Template for day_18
 * Generated template for solving AoC problems
 * Keep this file C89 compatible!
 */

#include <mach/port.h>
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

/* Problem-specific data structures */
typedef struct
{
    /* TODO: Define your data structure here */
    int placeholder;
} ProblemData;

typedef struct
{
    int x;
    int y;
} Vec2;

#define DIRS_TOTAL 8
const Vec2 DIRS[DIRS_TOTAL] = {{0, 1}, {0, -1}, {1, -1}, {-1, 1}, {-1, -1}, {1, 1}, {1, 0}, {-1, 0}};

/* Function prototypes */
static size_t solve_part1(FILE *file);
static size_t solve_part2(FILE *file);
static void print_solution(size_t part1_result, size_t part2_result, double time_ms);
static void parse_input(FILE *file, char **grid, int *width, int *height);
static void simulate_changes(char **grid, int width, int height, int minutes, Arena *arena);
static size_t count_wood_and_lumberyard(const char *grid);

static void parse_input(FILE *file, char **grid, int *width, int *height)
{
    char lines[256] = {0};
    int i = 0;
    while (fgets(lines, sizeof(lines), file))
    {
        for (i = 0; lines[i] != '\0'; ++i)
        {
            if (lines[i] == '\n' && i > 0)
            {
                *width = i;
                ++*height;
            }
            else
            {
                arrpush(*grid, lines[i]);
            }
        }
    }
}

static void simulate_changes(char **grid, int width, int height, int minutes, Arena *arena)
{
    char *next_grid = NULL;
    int i = 0;
    char **grids = NULL;
    size_t found = PCH_MAX_IDX;

    if (minutes == 1000000000)
    {
        arrinit(grids, arena);
    }

    for (i = 0; i < minutes; ++i)
    {
        int y = 0, x = 0;
        arrclone(*grid, next_grid, arena);
        for (y = 0; y < height; ++y)
        {
            for (x = 0; x < width; ++x)
            {
                int trees_count = 0;
                int lumberyards_count = 0;
                int aidx = 0;
                for (aidx = 0; aidx < DIRS_TOTAL; ++aidx)
                {
                    if (y + DIRS[aidx].y >= 0 && y + DIRS[aidx].y < height && x + DIRS[aidx].x >= 0 &&
                        x + DIRS[aidx].x < width)
                    {
                        switch ((*grid)[(y + DIRS[aidx].y) * width + (x + DIRS[aidx].x)])
                        {
                        case '#':
                            ++lumberyards_count;
                            break;
                        case '|':
                            ++trees_count;
                            break;
                        }
                    }
                }

                switch ((*grid)[y * width + x])
                {
                case '.':
                    if (trees_count >= 3)
                        next_grid[y * width + x] = '|';
                    break;
                case '|':
                    if (lumberyards_count >= 3)
                        next_grid[y * width + x] = '#';
                    break;
                case '#':
                    if (lumberyards_count > 0 && trees_count > 0)
                    {
                        next_grid[y * width + x] = '#';
                    }
                    else
                    {
                        next_grid[y * width + x] = '.';
                    }
                    break;
                }
            }
        }

        if (minutes == 1000000000)
        {
            size_t the_index = 0;
            char *line = NULL;
            char *snapshot = NULL;

            arrforeach(the_index, line, grids)
            {
                if (memcmp(next_grid, line, arrlen(next_grid)) == 0)
                {
                    found = the_index;
                    break;
                }
            }

            arrclone(next_grid, snapshot, arena);
            arrpush(grids, snapshot);

            if (found != PCH_MAX_IDX)
            {
                size_t period = i - found;
                size_t target_index = found + ((minutes - 1 - found) % period);

                /* printf("found %lu, period %lu, target_index %lu\n", found, period, target_index); */

                arrclone(grids[target_index], *grid, arena);
                break;
            }
        }

        arrclone(next_grid, *grid, arena);
    }
}

static size_t count_wood_and_lumberyard(const char *grid)
{
    size_t lumberyards_count = 0;
    size_t trees_count = 0;
    size_t index = 0;
    char c;
    arrforeach(index, c, grid)
    {
        switch (c)
        {
        case '|':
            ++trees_count;
            break;
        case '#':
            ++lumberyards_count;
            break;
        }
    }

    /* printf("lumberyads %lu, trees %lu\n", lumberyards_count, trees_count); */
    return lumberyards_count * trees_count;
}

/* Part 1 implementation */
static size_t solve_part1(FILE *file)
{
    Arena arena = arena_create(mega_byte * 1); /* 1MB arena */
    char *grid = NULL;
    int width = 0, height = 0;
    size_t result = 0;

    arrinit(grid, &arena);

    parse_input(file, &grid, &width, &height);
    printf("width %d, height %d\n", width, height);

    simulate_changes(&grid, width, height, 10, &arena);
    {
        size_t idx = 0;
        char c;
        arrforeach(idx, c, grid)
        {
            printf("%c", c);
            if ((idx + 1) % width == 0)
                printf("\n");
        }
    }

    result = count_wood_and_lumberyard(grid);
    arena_destroy(&arena);
    return result;
}
/* Part 2 implementation */
static size_t solve_part2(FILE *file)
{
    Arena arena = arena_create(mega_byte * 32); /* 1MB arena */
    char *grid = NULL;
    int width = 0, height = 0;
    size_t result = 0;

    arrinit(grid, &arena);

    parse_input(file, &grid, &width, &height);
    printf("width %d, height %d\n", width, height);

    simulate_changes(&grid, width, height, 1000000000, &arena);
    {
        size_t idx = 0;
        char c;
        arrforeach(idx, c, grid)
        {
            printf("%c", c);
            if ((idx + 1) % width == 0)
                printf("\n");
        }
    }

    /* printf("grids len %lu, found at %lu\n", arrlen(grids), found); */
    result = count_wood_and_lumberyard(grid);
    arena_destroy(&arena);

    // 212176 at 999 is the answer
    return result;
}

/* Print formatted solution */
static void print_solution(size_t part1_result, size_t part2_result, double time_ms)
{
    printf("=== day_18 Results ===\n");
    printf("Part 1: %lu\n", part1_result);
    printf("Part 2: %lu\n", part2_result);
    printf("Time: %.3f ms\n", time_ms);
    printf("===================\n");
}

/* Main function */
int main(int argc, char **argv)
{
    const char *filename;
    FILE *file;
    double time_spent;
    size_t part1_result, part2_result;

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
