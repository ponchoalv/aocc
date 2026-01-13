/* Advent of Code Template for day_11
 * Generated template for solving AoC problems
 * Keep this file C89 compatible!
 */

#include <limits.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>

#define ARENA_IMPLEMENTATION
#include "arena.h"

#define PCH_REALLOC(A, P, N) (arena_realloc(A, P, N, sizeof(void *)))
#define PCH_FREE(A, P) ((void)0)

#define PCH_DS_IMPLEMENTATION
#include "pch_ds.h"

/* Problem-specific data structures */
typedef struct Point
{
    int x;
    int y;
} Point;

typedef struct PointMap
{
    Point key;
    int size;
    int value;
} PointMap;

typedef struct PM
{
    Point key;
    int value;
} PM;

typedef struct pData
{
    int maxidx;
    PM *map;
} pData;

#define WIDTH 300
#define HEIGHT 300
#define SERIAL 1955

/* Function prototypes */
static int solve_part1(void);
int solve_part2(void);
void print_solution(int part1_result, int part2_result, double time_ms);

/* Part 1 implementation */
static int solve_part1(void)
{
    int result = 0;
    int x = 0, y = 0;
    PointMap currentMax = {0};

    currentMax.key.x = 0;
    currentMax.key.y = 0;
    currentMax.value = INT_MIN;

    // bhinit(grid, &arena);

    for (y = 1; y <= WIDTH - 3; y++)
    {
        for (x = 1; x <= HEIGHT - 3; x++)
        {
            // Point p;
            int val11 = (((((((x + 10) * y)) + SERIAL) * (x + 10)) % 1000) / 100) - 5;
            int val21 = ((((((((x + 1) + 10) * y)) + SERIAL) * ((x + 1) + 10)) % 1000) / 100) - 5;
            int val31 = ((((((((x + 2) + 10) * y)) + SERIAL) * ((x + 2) + 10)) % 1000) / 100) - 5;
            int val12 = (((((((x + 10) * (y + 1))) + SERIAL) * (x + 10)) % 1000) / 100) - 5;
            int val22 = ((((((((x + 1) + 10) * (y + 1))) + SERIAL) * ((x + 1) + 10)) % 1000) / 100) - 5;
            int val32 = ((((((((x + 2) + 10) * (y + 1))) + SERIAL) * ((x + 2) + 10)) % 1000) / 100) - 5;
            int val13 = (((((((x + 10) * (y + 2))) + SERIAL) * (x + 10)) % 1000) / 100) - 5;
            int val23 = ((((((((x + 1) + 10) * (y + 2))) + SERIAL) * ((x + 1) + 10)) % 1000) / 100) - 5;
            int val33 = ((((((((x + 2) + 10) * (y + 2))) + SERIAL) * ((x + 2) + 10)) % 1000) / 100) - 5;

            int sum = val11 + val21 + val31 + val12 + val22 + val32 + val13 + val23 + val33;

            if (sum > currentMax.value)
            {
                currentMax.value = sum;
                currentMax.key.x = x;
                currentMax.key.y = y;
            }
        }
    }

    printf("Result part 1: (%d,%d) -> %d\n", currentMax.key.x, currentMax.key.y, currentMax.value);
    return result;
}

void *worker(void *arg)
{
    int maxidx = (int)(long)arg;
    int x = 0, y = 0;
    int i = 0, j = 0;
    int sum = 0;
    PointMap *result = (PointMap *)malloc(sizeof(PointMap));

    result->key.x = 0;
    result->key.y = 0;
    result->size = 0;
    result->value = INT_MIN;

    for (y = 1; y <= WIDTH - maxidx; y++)
    {
        for (x = 1; x <= HEIGHT - maxidx; x++)
        {
            sum = 0;
            for (i = 0; i < maxidx; i++)
            {
                for (j = 0; j < maxidx; j++)
                {
                    sum += ((((((((x + i) + 10) * (y + j))) + SERIAL) * ((x + i) + 10)) % 1000) / 100) - 5;
                }
            }

            if (sum > result->value)
            {
                result->value = sum;
                result->size = maxidx;
                result->key.x = x;
                result->key.y = y;
            }
        }
    }
    return (void *)result;
}

/* Part 2 implementation
    Brute forced, but this algorithm looks cool https://en.wikipedia.org/wiki/Summed-area_table
 */
int solve_part2(void)
{
    pthread_t threads[WIDTH];
    int result = 0;
    // PointMap *grid = NULL;

    int maxidx = 0;
    int i = 0;
    void *retval;
    PointMap *curr;

    PointMap currentMax = {0};

    currentMax.key.x = 0;
    currentMax.key.y = 0;
    currentMax.size = 0;
    currentMax.value = INT_MIN;

    for (maxidx = 0; maxidx < WIDTH; maxidx++)
    {
        if (pthread_create(&threads[maxidx], NULL, worker, (void *)(long)maxidx) != 0)
        {
            perror("Thread creation failed");
            return 1;
        }
    }

    for (i = WIDTH - 1; i >= 0; i--)
    {
        /* * pthread_join takes the thread ID and a pointer to a void* * where the return value will be stored.
         */
        if (pthread_join(threads[i], &retval) != 0)
        {
            perror("Thread join failed");
            return 1;
        }

        /* Convert the void* back to an int* */
        curr = (PointMap *)retval;

        if (curr != NULL)
        {
            /* Check for Max */
            if (curr->value > currentMax.value)
            {
                currentMax.value = curr->value;
                currentMax.size = curr->size;
                currentMax.key.x = curr->key.x;
                currentMax.key.y = curr->key.y;
            }

            /* CRITICAL: We must free the memory the thread allocated */
            free(curr);
        }
    }

    printf("Result part 2: (%d,%d,%d) -> %d\n", currentMax.key.x, currentMax.key.y, currentMax.size, currentMax.value);
    return result;
}

void *worker2(void *arg)
{

    pData *data = (pData *)arg;
    int x = 0, y = 0;
    int sum = 0;
    /* Point p = {0}; */
    PointMap *result = (PointMap *)malloc(sizeof(PointMap));

    result->key.x = 0;
    result->key.y = 0;
    result->size = 0;
    result->value = INT_MIN;

    for (y = 1; y <= WIDTH - data->maxidx; y++)
    {
        for (x = 1; x <= HEIGHT - data->maxidx; x++)
        {

            int ltc = 0;
            int rtc = 0;
            int lbc = 0;
            int rbc = 0;

            sum = 0;
            ltc = data->map[((y - 1) * WIDTH) + (x - 1)].value;
            rtc = data->map[((y - 1) * WIDTH) + ((x + data->maxidx) - 1)].value;
            rbc = data->map[(((y + data->maxidx) - 1) * WIDTH) + ((x + data->maxidx) - 1)].value;
            lbc = data->map[(((y + data->maxidx) - 1) * WIDTH) + (x - 1)].value;
            /* p.x = x; */
            /* p.y = y; */
            /* ltc = bhget(data->map, p); */

            /* p.x += data->maxidx; */
            /* rtc = bhget(data->map, p); */

            /* p.y += data->maxidx; */
            /* rbc = bhget(data->map, p); */

            /* p.x -= data->maxidx; */
            /* lbc = bhget(data->map, p); */

            sum = ltc + rbc - rtc - lbc;

            if (sum > result->value)
            {
                result->value = sum;
                result->size = data->maxidx;
                result->key.x = x;
                result->key.y = y;
            }
        }
    }
    free(data);
    return (void *)result;
}

int solve_part2_summed_area_table(void)
{
    Arena arena = arena_create(mega_byte * 8); /* 1MB arena */
    pthread_t threads[WIDTH];

    int x = 0, y = 0;
    int x1 = 0, y1 = 0;
    PointMap currentMax = {0};
    PM *grid = NULL;
    int maxidx = 0;
    int sum = 0;
    Point p = {0};
    void *retval;
    PointMap *curr;

    currentMax.key.x = 0;
    currentMax.key.y = 0;
    currentMax.value = INT_MIN;

    bhinit(grid, &arena);

    for (y = 1; y <= WIDTH; y++)
    {
        for (x = 1; x <= HEIGHT; x++)
        {
            sum = 0;
            p.x = x;
            p.y = y;

            for (x1 = x; x1 >= 0; x1--)
            {
                for (y1 = y; y1 >= 0; y1--)
                {
                    sum += ((((((((x - x1) + 10) * (y - y1))) + SERIAL) * ((x - x1) + 10)) % 1000) / 100) - 5;
                }
            }

            bhput(grid, p, sum);
        }
    }

    for (maxidx = 0; maxidx < WIDTH; maxidx++)
    {
        pData *data = malloc(sizeof(pData));
        data->maxidx = maxidx;
        data->map = grid;

        if (pthread_create(&threads[maxidx], NULL, worker2, (void *)(data)) != 0)
        {
            perror("Thread creation failed");
            return 1;
        }
    }

    for (x = WIDTH - 1; x >= 0; x--)
    {
        /* * pthread_join takes the thread ID and a pointer to a void* * where the return value will be stored.
         */
        if (pthread_join(threads[x], &retval) != 0)
        {
            perror("Thread join failed");
            return 1;
        }

        /* Convert the void* back to an int* */
        curr = (PointMap *)retval;

        if (curr != NULL)
        {
            /* Check for Max */
            if (curr->value > currentMax.value)
            {
                currentMax.value = curr->value;
                currentMax.size = curr->size;
                currentMax.key.x = curr->key.x;
                currentMax.key.y = curr->key.y;
            }

            /* CRITICAL: We must free the memory the thread allocated */
            free(curr);
        }
    }

    // Result part 2: (231,108,14) -> 171
    printf("Result part 2b: (%d,%d,%d) -> %d\n", currentMax.key.x + 1, currentMax.key.y + 1, currentMax.size,
           currentMax.value);
    arena_destroy(&arena);
    return currentMax.value;
}

/* Print formatted solution */
void print_solution(int part1_result, int part2_result, double time_ms)
{
    printf("=== day_11 Results ===\n");
    printf("Part 1: %d\n", part1_result);
    printf("Part 2: %d\n", part2_result);
    printf("Time: %.3f ms\n", time_ms);
    printf("===================\n");
}

/* Main function */
int main(void)
{
    struct timeval start, end;
    double time_spent;
    int part1_result, part2_result;

    /* Solve part 1 */
    gettimeofday(&start, NULL);
    part1_result = solve_part1();

    /* Reset file pointer for part 2 */

    /* Solve part 2 */
    /* part2_result = solve_part2(); */
    part2_result = solve_part2_summed_area_table();
    gettimeofday(&end, NULL);

    /* Calculate time */
    time_spent = (end.tv_sec - start.tv_sec) * 1000.0;
    time_spent += (end.tv_usec - start.tv_usec) / 1000.0;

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
