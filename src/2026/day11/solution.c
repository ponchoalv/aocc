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
    /* TODO: Define your data structure here */
    int placeholder;
} ProblemData;


typedef struct {
    int64_t part1;
    int part2;
} Result;

/* Function prototypes */
static Result solve(FILE *file);

/* Part 1 implementation */
static Result solve(FILE *file)
{
    PchArena arena = {0};
    Result result = {0};
    int64_t acc = 2026;
    int64_t val = 0;
    int64_t cond = 0;
    char op;
    char c;
    char line[256];

    
    /* Remove this placeholder code and implement your solution */
    while (fgets(line, sizeof(line), file))
    {
        if (sscanf(line, "acc = acc %c %lld if acc %c %lld", &op, &val, &c, &cond) == 4) {
            if ((c == '<' && acc < cond ) || (c == '>' && acc > cond)) {
                if(op == '+') {
                    acc += val;
                } else if (op == '-'){
                    acc -= val;
                }
            }
        } else if (sscanf(line, "acc = %lld %c acc if acc %c %lld", &val, &op, &c, &cond) == 4) {
            if ((c == '<' && acc < cond) || (c == '>' && acc > cond)) {
                if(op == '+') {
                    acc = val + acc;
                } else if (op == '-'){
                    acc = val - acc;
                }
            }
        } else if (sscanf(line, "acc = %lld %c acc", &val, &op) == 2) {
            if(op == '+') {
                acc = val + acc;
            } else if (op == '-'){
                acc = val - acc;
            }
        } else if ((sscanf(line, "acc = acc %c %lld", &op, &val) == 2)) {
            if(op == '+') {
                acc += val;
            } else if (op == '-'){
                acc -= val;
            }
        }
    }

    result.part1 = acc;

    pch_arena_destroy(&arena);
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

    printf("part1: %lld\npart2: %d\ntime spent: %.3fms\n", result.part1, result.part2, time_spent);
    return 0;
}
