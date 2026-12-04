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

typedef struct
{
    int part1;
    int part2;
} Result;

/* Function prototypes */
static Result solve(FILE *file);

// I increase this value from 11 to 20000 for part2
// #define MAX_LEN 20000
// char ptrn[MAX_LEN];

// static void cm(int l)
// {
//     int i;
//     for(i = 0; i<l; ++i) {
//         ptrn[i] = '?';
//     }
// }

// static int cssi(const char *barcode, int len)
// {
//     int l = 1;
//     int i = 0;
//     int matched = 1;
//     for (l = 1; l <= len; ++l, matched = 1) {
//         cm(l);
//         for (i = 0; i < len && matched; ++i) {
//             char c = barcode[i];

//             if(c == '?') continue;
//             if(ptrn[i % l] == '?')
//             {
//                 ptrn[i % l] = c;
//             }
//             else if (ptrn[i % l] != c)
//             {
//                 matched = 0;
//                 break;
//             }
//         }
//         if (matched) return l;
//     }
//     return -1;
// }

static int cssi(const char *barcode, int len)
{
    int l, col, i;
    int matched = 1;
    char expected_in_col = '?';

    // we check in each col all char match or are '?'... for a patter of l=3 and barcode of len=6
    // first we check the values in 0 and 3, then in 1 and 4, and lastly in 2 and 5.
    // this way I don't need to allocate the pattern gound so far and then check with ptrn[i % l] against the value.
    for (l = 1; l <= len; ++l, matched = 1)
    {
        for (col = 0, expected_in_col = '?'; col < l; ++col, expected_in_col = '?')
        {
            for (i = col; i < len; i += l)
            {
                // if we are looking at '?' we ignore
                if (barcode[i] != '?')
                {
                    // if in that col we saw a '?' (we can set the constraint barcode[i] for us, we already know is not
                    // a '?'') we set it, and then the next char in that col should match.
                    if (expected_in_col == '?')
                    {
                        expected_in_col = barcode[i];
                    }
                    else if (barcode[i] != expected_in_col) // barcode[i] in for col is not the expected value for the
                                                            // pattern, we must short circuit
                    {
                        matched = 0;
                        break;
                    }
                }
            }
            if (!matched)
                break;
        }

        if (matched)
            return l;
    }
    return -1;
}

/* Part 1 implementation */
static Result solve(FILE *file)
{
    PchArena arena = {0};
    Result result = {0};
    char line[256];
    char *lines = NULL;
    arrinit(lines, &arena);
    /* Remove this placeholder code and implement your solution */
    while (fgets(line, sizeof(line), file))
    {
        int len = strlen(line);
        // line[len-1]='\0';
        // printf("%d\n", cssi(line, len-1));
        arrpushn(lines, line, len - 1);
        result.part1 += cssi(line, len - 1);
        // printf("%d\n",len);
    }
    // printf("%lu\n",arrlen(lines));
    result.part2 = cssi(lines, arrlen(lines));

    // {
    //     size_t idx;
    //     char *l;
    //     arrforeach(idx, l, lines) {
    //         printf("%s\n", l);
    //     }
    // }

    pch_arena_destroy(&arena);
    // p1: 7973
    // p2: 1919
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
