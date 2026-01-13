/* Advent of Code Template for day_10
 * Generated template for solving AoC problems
 * Keep this file C89 compatible!
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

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
} Point;

/* Problem-specific data structures */
typedef struct
{
    Point p;
    Point v;
} PV;

typedef struct
{
    Point key;
    char value;
} PSet;

/* Function prototypes */
static int solve_part1(FILE *file);
static int solve_part2(FILE *file);
static void print_solution(int part1_result, int part2_result, double time_ms);

/* Part 1 implementation */
static int solve_part1(FILE *file)
{
    Arena arena = arena_create(mega_byte); /* 1MB arena */
    int result = 0;
    PV pv;
    PV *pvs = NULL;
    PSet *pts = NULL;
    char *grid =NULL;
    size_t i;
    int minx = INT_MAX, miny = INT_MAX, maxx = INT_MIN, maxy = INT_MIN;
    int x = 0, y = 0;
    int height = 0, width = 0;

    arrinit(pvs, &arena);
    bhinit(pts, &arena);

    while (fscanf(file, "position=<%d,%d> velocity=<%d,%d>\n", &pv.p.x, &pv.p.y, &pv.v.x, &pv.v.y) == 4)
    {
        arrpush(pvs, pv);
    }

    while (1)
    {
        maxy = INT_MIN;
        miny = INT_MAX;
        for (i = 0; i < arrlen(pvs); i++)
        {
            pvs[i].p.x += pvs[i].v.x;
            pvs[i].p.y += pvs[i].v.y;

            maxy = maxy < pvs[i].p.y ? pvs[i].p.y : maxy;
            miny = miny > pvs[i].p.y ? pvs[i].p.y : miny;
        }

        if ((maxy - miny) == 9)
            break;
    }

    arrforeach(i, pv, pvs)
    {
        if (minx > pv.p.x)
            minx = pv.p.x;
        if (miny > pv.p.y)
            miny = pv.p.y;
        if (maxx < pv.p.x)
            maxx = pv.p.x;
        if (maxy < pv.p.y)
            maxy = pv.p.y;
    }

    printf("minx: %d, maxx: %d, miny: %d, maxy: %d\n", minx, maxx, miny, maxy);
    height = maxy - miny;
    width = maxx - minx;

    grid = arena_malloc(&arena, sizeof(char) * height * width, sizeof(void *));

    for (y = 0; y <= maxy-miny; y++)
    {
        for (x = 0; x <= maxx-minx; x++)
        {
            grid[y*width+x]= '.';
        }
    }

    arrforeach(i, pv, pvs)
    {
        grid[(pv.p.y - miny) * width + (pv.p.x - minx)] = '#';
    }

    for (y = 0; y <= maxy-miny; y++)
    {
        for (x = 0; x <= maxx-minx; x++)
        {
            printf("%c", grid[(y*width+x)]);
        }
        printf("\n");
    }

    arena_destroy(&arena);
    return result;
}

/* Part 2 implementation */
static int solve_part2(FILE *file)
{
    Arena arena = arena_create(mega_byte); /* 1MB arena */
    int result = 0;
    PV pv;
    PV *pvs = NULL;
    PSet *pts = NULL;
    size_t i;
    int allpos = 0;
    int miny = INT_MAX, maxy = INT_MIN;

    arrinit(pvs, &arena);
    bhinit(pts, &arena);

    while (fscanf(file, "position=<%d,%d> velocity=<%d,%d>\n", &pv.p.x, &pv.p.y, &pv.v.x, &pv.v.y) == 4)
    {
        arrpush(pvs, pv);
    }

    while (!allpos)
    {
        maxy = INT_MIN;
        miny = INT_MAX;
        result++;
        arrforeach(i, pv, pvs)
        {
            pvs[i].p.x += pvs[i].v.x;
            pvs[i].p.y += pvs[i].v.y;

            maxy = maxy < pvs[i].p.y ? pvs[i].p.y : maxy;
            miny = miny > pvs[i].p.y ? pvs[i].p.y : miny;
        }

        if ((maxy - miny) == 9)
            break;
    }

    arena_destroy(&arena);
    return result;
}

/* Print formatted solution */
static void print_solution(int part1_result, int part2_result, double time_ms)
{
    printf("=== day_10 Results ===\n");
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
    clock_t start, end;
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
    start = clock();
    part1_result = solve_part1(file);

    /* Reset file pointer for part 2 */
    rewind(file);

    /* Solve part 2 */
    part2_result = solve_part2(file);
    end = clock();

    fclose(file);

    /* Calculate time */
    time_spent = ((double)(end - start)) * 1000.0 / CLOCKS_PER_SEC;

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
