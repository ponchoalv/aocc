/* Advent of Code Template for day_2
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

/* Function prototypes */
static int solve_part1(FILE *file);
static int solve_part2(FILE *file);
static void print_solution(int part1_result, int part2_result, double time_ms);

int get_distance(const int distances[32][32], const char *program, char current)
{
    int result = 0;
    while(*program)
    {
        int distance = distances[current - 'a'][*program-'a']; 
        result += distance;
        current = *program;
        program += 1;
    }

    return result;
}

/* Part 1 implementation */
static int solve_part1(FILE *file)
{   
    int distances[32][32] = {0};
    char line[1000];
    int result = 0;
    const char *colors = "roygbv";
    int i, j;
    
    for (i = 0; i < 6; ++i) {
        for (j = 0; j < 6; ++j) {
            char from = colors[i];
            char to = colors[j];
            int distance = 6;
            int from_pos = strchr(colors, from) - colors;
            int to_pos = strchr(colors, to) - colors;

            if (from_pos == to_pos) distance = 6;
            else if (to_pos > from_pos) distance = to_pos - from_pos;
            else distance = 6 + (to_pos - from_pos);
            distances[colors[i]-'a'][colors[j]-'a'] = distance;
        }
    }

    fgets(line, sizeof(line), file);
    
    // printf("%s\n", line);

    result = get_distance(distances, line, 'r');

    // 3411
    return result;
}

int sort_program(void *distances_void, const void *left_void, const void *right_void)
{
    const char *left = left_void, *right = right_void;
    int (*distances)[32] = distances_void;

    int dl = distances['r' - 'a'][*left - 'a'];
    int dr = distances['r' - 'a'][*right - 'a'];

    return (dl < dr) - (dl > dr);
}

/* Part 2 implementation */
static int solve_part2(FILE *file)
{
    int distances[32][32] = {0};
    char line[1000];
    // char current = 'r';
    int result = 0;
    const char *colors = "roygbv";
    int i, j;
    int line_length = 0;
    
    for (i = 0; i < 6; ++i) {
        for (j = 0; j < 6; ++j) {
            char from = colors[i];
            char to = colors[j];
            int distance = 6;
            int from_pos = strchr(colors, from) - colors;
            int to_pos = strchr(colors, to) - colors;

            if (from_pos == to_pos) distance = 6;
            else if (to_pos > from_pos) distance = to_pos - from_pos;
            else distance = 6 + (to_pos - from_pos);
            distances[colors[i]-'a'][colors[j]-'a'] = distance;
            // printf("distance[%c][%c] = %d\n", from, to, distance);
        }
    }

    fgets(line, sizeof(line), file);
    line_length = strlen(line);
    // printf("%s\n", line);
    // for (i = 0; i < line_length-1; ++i) {
    //     for(j = i +1; j < line_length; ++j) {
    //         if(distances[current-'a'][line[i]-'a'] < distances[current-'a'][line[j]-'a']) {
    //             char temp = line[i];
    //             line[i] = line[j];
    //             line[j] = temp;
    //         }
    //     }
    // }

    qsort_r(line, line_length, sizeof(*line), distances, sort_program);
    // printf("%s\n", line);
    
    result = get_distance(distances, line, 'r');

    // 3411
    return result;
}

/* Print formatted solution */
static void print_solution(int part1_result, int part2_result, double time_ms)
{
    printf("=== day_2 Results ===\n");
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
