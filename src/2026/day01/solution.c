/* Advent of Code Template for day_1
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

#define PCH_ARENA_IMPLEMENTATION
#define PCH_DS_IMPLEMENTATION
#define PCH_DS_USE_ARENA
#include "pch_ds.h"

/* Problem-specific data structures */
typedef struct
{
    int key;
    long value;
} Freq;

/* Function prototypes */
static int solve_part1(FILE *file);
static int solve_part2(FILE *file);
static void print_solution(int part1_result, int part2_result, double time_ms);

int top(const void *left_void, const void *right_void)
{
    const Freq *left = left_void, *right = right_void;
    
    return (int)(left->value < right->value) - (int)(left->value > right->value);
}

int bottom(const void *left_void, const void *right_void)
{
    const Freq *left = left_void, *right = right_void;
    
    return (int)(left->value > right->value) - (int)(left->value < right->value);
}

/* Part 1 implementation */
static int solve_part1(FILE *file)
{
    PchArena arena = {0};
    int result = 1;

    Freq *nfq = NULL;
    int key;
    bhinit(nfq, &arena);

    while (fscanf(file, "%d", &key) == 1) {
        int found = bhgeti(nfq, key);
        if (found >= 0)
        {
           nfq[found].value++; 
        } else {
           bhput(nfq, key, 1);
        }
    }
     
    qsort(nfq, mlen(nfq), sizeof(Freq), top);

    {
       size_t idx = 0;
       Freq cur = {0};
       arrforeach(idx, cur, nfq) {
           // printf("%d\n", cur.key);
           result *= cur.key;
           if (idx == 2) break;
       }
    }

    pch_arena_destroy(&arena);
    return result;
}

/* Part 2 implementation */
static int solve_part2(FILE *file)
{
    // Arena arena = arena_create(mega_byte); /* 1MB arena */
    PchArena arena = {0};
    int result = 1;

    Freq *nfq = NULL;
    int key;
    bhinit(nfq, &arena);

    while (fscanf(file, "%d", &key) == 1) {
        int found = bhgeti(nfq, key);
        if (found >= 0)
        {
           nfq[found].value++; 
        } else {
           bhput(nfq, key, 1);
        }
    }
     
    qsort(nfq, mlen(nfq), sizeof(Freq), bottom);

    {
       size_t idx = 0;
       Freq cur = {0};
       arrforeach(idx, cur, nfq) {
           result *= cur.key;
           if (idx == 2) break;
       }
    }

    pch_arena_destroy(&arena);
    return result;
}

/* Print formatted solution */
static void print_solution(int part1_result, int part2_result, double time_ms)
{
    printf("=== day_1 Results ===\n");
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
