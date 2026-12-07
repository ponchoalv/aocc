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

typedef enum {
    S_COORDS = 0,
    S_REL,
    S_BETWEEN
} StepType;

typedef struct {
    int x;
    int y;
} Vec2;

/* Problem-specific data structures */
typedef struct
{
    char *name;
    union {
        struct
        {
            char *left;
            char *right;
        } between;
        struct
        {
            Vec2 by;
            char *to;
        } relative;
    } data;
    int calc;
    Vec2 pos;
    StepType type;
} Step;

typedef struct {
    char *key;
    Step value;
} Steps;

typedef struct {
    char *key;
    Vec2 value;
} Cache;

typedef struct {
    Vec2 part1;
    Vec2 part2;
} Result;

static Vec2 get_coords_for(char *from, Steps *steps, Cache **cache)
{
    int saw = shgeti(*cache, from);
    if (saw >=0) {
        return (*cache)[saw].value;
    } else {
        Step s = shget(steps, from);
        switch(s.type) {
        case S_BETWEEN:{
                    Vec2 left = get_coords_for(s.data.between.left, steps, cache);
                    Vec2 right = get_coords_for(s.data.between.right, steps, cache);
                    Vec2 val = {0};
                    val.x = (left.x + right.x) / 2;
                    val.y = (left.y + right.y) / 2;
        
                    shput(*cache, strdup(from), val);
                    return val;
                    // printf("%s -> type: %d, between %s and %s \n", s.key, s.value.type, s.value.data.between.left, s.value.data.between.right);
                }
            break;
        case S_COORDS:
            shput(*cache, strdup(from), s.pos);
            return s.pos;
            // printf("%s -> type: %d,  at (%d,%d) \n", s.key, s.value.type, s.value.pos.x, s.value.pos.y);
            break;
        case S_REL:{
                    Vec2 to = get_coords_for(s.data.relative.to, steps, cache);
                    Vec2 val = {0};
                    val.x = s.data.relative.by.x + to.x;
                    val.y = s.data.relative.by.y + to.y;
                    shput(*cache, strdup(from), val);
                    return val;
                    // printf("%s -> type: %d, is (%d,%d) from %s \n", s.key, s.value.type, s.value.data.relative.by.x, s.value.data.relative.by.y, s.value.data.relative.to);
                }
            break;
        }
    }
}

/* Function prototypes */
static Result solve(FILE *file);

/* Part 1 implementation */
static Result solve(FILE *file)
{
    PchArena arena = {0};
    Result result  = {0};
    char line[256] = {0};
    char left[10]  = {0};
    char right[10] = {0};
    char name[10]  = {0};
    Vec2 *grid = NULL;

    int x = 0;
    int y = 0;

    Steps *steps = NULL;
    Cache *cache = NULL;

    shinit(steps, &arena);
    shinit(cache, &arena);
    arrinit(grid, &arena);
    // TODO: Implement part 1 solution here
    // * Example: reading line by line
    // * while (fgets(line, sizeof(line), file)) {
    // *     // Process each line
    // *     // Use sscanf to parse structured data: sscanf(line, "%d %d", &a, &b);
    // * }
    // *
    // * Example: reading integers directly

    // PFFT is between KT and GFMVCN
    // TVDJQ is at 19166,11740
    // CKJBFT is +218,+24 from VQTSV
    // SHOVEL is between RWN and WBQH

    while (fgets(line, sizeof(line), file)) {
    // Use sscanf to parse structured data: sscanf(line, "%d %d", &a, &b);
        Step step = {0};
        if(sscanf(line, "%9s is between %9s and %9s", name, left, right) == 3) {
            step.type               = S_BETWEEN;
            step.data.between.left  = strdup(left);
            step.data.between.right = strdup(right);
            shput(steps, strdup(name), step);
        } else if (sscanf(line, "%9s is at %d,%d", name, &x, &y) == 3) {
            step.type  = S_COORDS;
            step.pos.x = x;
            step.pos.y = y;
            shput(steps, strdup(name), step);
        } else if (sscanf(line, "%9s is %d,%d from %9s", name, &x, &y, left) == 4) {
            step.type               = S_REL;
            step.data.relative.by.x = x;
            step.data.relative.by.y = y;
            step.data.relative.to   = strdup(left);

            shput(steps, strdup(name), step);
        }
    }
     
    // parse

    // {
    //     size_t idx;
    //     Steps s = {0};
    //     arrforeach(idx, s, steps) {
    //         switch (s.value.type) {
    //         case S_BETWEEN:
    //             printf("%s -> type: %d, between %s and %s \n", s.key, s.value.type, s.value.data.between.left, s.value.data.between.right);
    //             break;
    //         case S_COORDS:
    //             printf("%s -> type: %d,  at (%d,%d) \n", s.key, s.value.type, s.value.pos.x, s.value.pos.y);
    //             break;
    //         case S_REL:
    //             printf("%s -> type: %d, is (%d,%d) from %s \n", s.key, s.value.type, s.value.data.relative.by.x, s.value.data.relative.by.y, s.value.data.relative.to);
    //             break;
    //         }
    //     }
    // }
    result.part1 = get_coords_for("SHOVEL", steps, &cache);
    // result.part2 = get_coords_for("X", steps, &cache);
    {
        size_t idx;
        Steps s = {0};
        Vec2 p = {0};
        arrforeach(idx, s, steps) {
            s.value.pos = get_coords_for(s.key, steps, &cache);
            // arrpush(grid, pos);
            printf("%s -> (%d,%d)\n", s.key, s.value.pos.x, s.value.pos.y);
        }

        // arrforeach(idx, p, grid) {
        //     printf("(%d,%d)\n",p.x, p.y);
        // }
    }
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

    printf("part1: (%d,%d)\npart2: (%d,%d)\ntime spent: %.3fms\n", result.part1.x, result.part1.y, result.part2.x, result.part2.y, time_spent);
    return 0;
}
