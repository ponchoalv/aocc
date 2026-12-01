/* Advent of Code Template for day_22
 * Generated template for solving AoC problems
 * Keep this file C89 compatible!
 */

#include <stddef.h>
#include <stdint.h>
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

// #define ARENA_IMPLEMENTATION
// #include "arena.h"

// #define PCH_REALLOC(A, P, N) (arena_realloc(A, P, N, sizeof(void *)))
// #define PCH_FREE(A, P) ((void)0)

#define PCH_ARENA_IMPLEMENTATION
#define PCH_DS_IMPLEMENTATION
#define PCH_DS_USE_ARENA
#include "pch_ds.h"

/* Problem-specific data structures */
typedef enum
{
    ROKY = 0,
    WET,
    NARROW
} RegionType;

typedef struct
{
    int x;
    int y;
} Vec2;

enum Tools
{
    OPT_INVALID = 0,
    OPT_NEITHER = 1u << 0, // 0b001 1
    OPT_TORCH = 1u << 1,   // 0b010 2
    OPT_CLIMBING = 1u << 2 // 0b100 4
};

// intersections
// uint8_t intersection = node1.tool & node2.tool
// if (intersection != OPT_INVALID)  -> we have an intersection and we can move to that block.

typedef struct
{
    Vec2 coord;
    long erosion_level;
    RegionType type;
    uint8_t tools;
} Tile;

typedef struct
{
    Vec2 pos;
    uint8_t tool;
    int minutes;
} Node;

typedef struct
{
    Vec2 pos;
    uint8_t tool;
} SetKey;

typedef struct
{
    SetKey key;
    int value;
} SeenSet;

static void get_neighbours(const Node from, const Tile *map, const int width, const int height, const Vec2 target,
                           Node **neigbours)
{
    static const Vec2 dirs[4] = {{0, -1}, {1, 0}, {0, 1}, {-1, 0}};
    Tile tile = {0};
    size_t idx = 0;
    uint8_t intersection_tool = 0;
    uint8_t intersection_tiles = 0;
    Tile from_tile = map[from.pos.y * width + from.pos.x];
    arrclear(*neigbours);
    for (idx = 0; idx < 4; ++idx)
    {
        Vec2 new_pos = from.pos;
        Node neig = from;
        new_pos.x += dirs[idx].x;
        new_pos.y += dirs[idx].y;

        if (new_pos.x < 0 || new_pos.y < 0 || new_pos.x > width || new_pos.y > height)
            continue;

        tile = map[new_pos.y * width + new_pos.x];
        intersection_tool = tile.tools & from.tool;
        intersection_tiles = tile.tools & from_tile.tools;

        if (intersection_tool != OPT_INVALID)
        { // same tool, just new pos and +1 in minutes for the move.
            neig.pos = new_pos;
            neig.minutes += new_pos.x == target.x && new_pos.y == target.y && intersection_tool != OPT_TORCH ? 8 : 1;
            neig.tool = intersection_tool;
            arrpush(*neigbours, neig);
        }
        else if (intersection_tiles != OPT_INVALID)
        { // the tools available in that tile are compatible with the tools in the next one.
            neig.pos = new_pos;
            neig.minutes += new_pos.x == target.x && new_pos.y == target.y && intersection_tiles != OPT_TORCH ? 15 : 8;
            // neig.minutes += 8; // 7 for changeing and 1 for moving
            neig.tool = intersection_tiles;
            arrpush(*neigbours, neig);
        }
    }
}

static int cmp_minutes(const void *left, const void *right)
{
    const Node *a = left, *b = right;
    return (a->minutes > b->minutes) - (a->minutes < b->minutes);
}

static long minutes_to_target(const Tile *map, const int width, const int height, const Vec2 target, PchArena *arena)
{
    Node *queue = NULL;
    Node node = {0};
    Node *neigbours = NULL;
    size_t idx = 0;
    int (*best)[3];

    best = calloc((size_t)width * height, sizeof(*best));

    arrinit(neigbours, arena);
    arrclear(neigbours);
    pqinit(queue, arena, cmp_minutes);
    node.pos.x = 0;
    node.pos.y = 0;
    node.tool = OPT_TORCH;

    pqpush(queue, node);

    while (pqlen(queue) > 0)
    {
        pqpop(queue, &node);

        if (node.pos.x == target.x && node.pos.y == target.y)
        {
            return node.minutes;
        }

        get_neighbours(node, map, width, height, target, &neigbours);
        arrforeach(idx, node, neigbours)
        {
            int i = 0;
            // node.tool >> 1 will chang the values from 1 2 4 to 0 1 2. 
            i = best[node.pos.y * width + node.pos.x][node.tool >> 1];
            if (i > 0)
            {
                if (i > node.minutes)
                {
                    best[node.pos.y * width + node.pos.x][node.tool >> 1] = node.minutes;
                    pqpush(queue, node);
                }
            }
            else
            {
                best[node.pos.y * width + node.pos.x][node.tool >> 1] = node.minutes;
                pqpush(queue, node);
            }
        }
    }
    free(best);
    return 0L;
}

static long parse_cave_and_risk(const Vec2 target, const long cave_depth, Tile **map, const int width, const int height)
{
    int x = 0;
    int y = 0;
    long geologic_index;
    long wet_count = 0;
    long narrow_count = 0;
    Tile current = {0};

    // The region at 0,0 (the mouth of the cave) has a geologic index of 0.
    // The region at the coordinates of the target has a geologic index of 0.
    // If the region's Y coordinate is 0, the geologic index is its X coordinate times 16807.
    // If the region's X coordinate is 0, the geologic index is its Y coordinate times 48271.
    // Otherwise, the region's geologic index is the result of multiplying the erosion levels of the regions at X-1,Y
    // and X,Y-1. A region's erosion level is its geologic index plus the cave system's depth, all modulo 20183. Then:

    for (y = 0; y < height; ++y)
    {
        for (x = 0; x < width; ++x)
        {
            if ((x == 0 && y == 0) || (x == target.x && y == target.y))
            {
                geologic_index = 0;
            }
            else if (y == 0)
            {
                geologic_index = (long)x * 16807L;
            }
            else if (x == 0)
            {
                geologic_index = (long)y * 48271L;
            }
            else
            {
                Tile minusx = (*map)[width * y + (x - 1)];
                Tile minusy = (*map)[width * (y - 1) + x];
                geologic_index = minusx.erosion_level * minusy.erosion_level;
            }

            current.coord.x = x;
            current.coord.y = y;
            current.erosion_level = (geologic_index + cave_depth) % 20183;
            current.type = current.erosion_level % 3;

            // If the erosion level modulo 3 is 0, the region's type is rocky.
            // If the erosion level modulo 3 is 1, the region's type is wet.
            // If the erosion level modulo 3 is 2, the region's type is narrow.

            switch (current.type)
            {
            case ROKY:
                current.tools = OPT_CLIMBING | OPT_TORCH;
                break;
            case WET:
                current.tools = OPT_CLIMBING | OPT_NEITHER;
                wet_count += 1;
                break;
            case NARROW:
                current.tools = OPT_TORCH | OPT_NEITHER;
                narrow_count += 2;
                break;
            }

            arrpush(*map, current);
        }
    }

    return (wet_count + narrow_count);
}

void print_map(const Vec2 target, const Tile *map)
{
    int width = target.x + 1;
    int x = 0;
    int y = 0;

    for (y = 0; y <= target.y; ++y)
    {
        for (x = 0; x <= target.x; ++x)
        {
            Tile cur = map[(width * y) + x];
            switch (cur.type)
            {
            case ROKY:
                putchar('.');
                break;
            case WET:
                putchar('=');
                break;
            case NARROW:
                putchar('|');
                break;
            }
        }
        putchar('\n');
    }
}

/* Function prototypes */
static long solve_part1(FILE *file);
static int solve_part2(FILE *file);
static void print_solution(int part1_result, int part2_result, double time_ms);

/* Part 1 implementation */
static long solve_part1(FILE *file)
{
    PchArena arena = {0};
    long result = 0;
    char line[50];
    long cave_depth = 0;
    Vec2 target = {0};
    Tile *map = NULL;

    arrinit(map, &arena);

    /* Remove this placeholder code and implement your solution */
    while (fgets(line, sizeof(line), file))
    {
        if (sscanf(line, "depth: %ld", &cave_depth) == 1)
        {
            printf("cave depth %ld\n", cave_depth);
        }
        else if (sscanf(line, "target: %d,%d", &target.x, &target.y) == 2)
        {
            printf("target at (%d, %d)\n", target.x, target.y);
        }
    }

    result = parse_cave_and_risk(target, cave_depth, &map, target.x + 1, target.y + 1);

    pch_arena_destroy(&arena);

    // 11843
    return result;
}

/* Part 2 implementation */
static int solve_part2(FILE *file)
{
    PchArena arena = {0};
    long result = 0;
    char line[50];
    long cave_depth = 0;
    Vec2 target = {0};
    Tile *map = NULL;
    int width = 0;
    int height = 0;
    arrinit(map, &arena);

    /* Remove this placeholder code and implement your solution */
    while (fgets(line, sizeof(line), file))
    {
        if (sscanf(line, "depth: %ld", &cave_depth) == 1)
        {
            printf("cave depth %ld\n", cave_depth);
        }
        else if (sscanf(line, "target: %d,%d", &target.x, &target.y) == 2)
        {
            printf("target at (%d, %d)\n", target.x, target.y);
        }
    }

    // give some margin arround the the target
    // 4 times the current is not safe, but enough based on my input
    width = target.x * 4;
    height = target.y * 2;

    parse_cave_and_risk(target, cave_depth, &map, width, height);

    result = minutes_to_target(map, width, height, target, &arena);

    pch_arena_destroy(&arena);
    // 1078
    return result;
}

/* Print formatted solution */
static void print_solution(int part1_result, int part2_result, double time_ms)
{
    printf("=== day_22 Results ===\n");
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
