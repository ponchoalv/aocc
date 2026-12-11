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


// typedef enum
// {
//     T_ROBOT,
//     T_SHELTER,
//     T_PATH,
//     T_CRYSTAL
// } Type;

typedef struct Vec2 {
    int x;
    int y;
} Vec2;

// typedef struct Edge {
//     Type type;
//     Vec2 pos;
// } Vec2;

// typedef struct EdgeSet {
//     Edge key;
// } EdgeSet;

// /* Problem-specific data structures */
// typedef struct Tile
// {
//     size_t id;
//     Vec2 pos;
//     Type type;
//     EdgeSet *edges;
// } Tile;

typedef struct Node {
    Vec2 pos;
    int cost;
} Node;

typedef struct NodeSet {
     Node key;
} NodeSet;

typedef struct Grid {
    char *data;
    int width;
    int height;
    Vec2 *robots;
    Vec2 *shelters;
} Grid;

typedef struct {
    size_t part1;
    size_t part2;
} Result;

static void set_robots_and_shelters(Grid *grid)
{
    int x = 0;
    int y = 0;
    Vec2 pos = {0};

    for(y=0; y<grid->height; ++y) {
        for(x=0; x < grid->width; ++x) {
            pos.x = x;
            pos.y = y;
            if(grid->data[y * grid->width + x] == '@') arrpush(grid->robots, pos);
            if(grid->data[y * grid->width + x] == 'S') arrpush(grid->shelters, pos);
        }
    }
}


// static void get_neighbours(const Node from, const Tile *map, const int width, const int height, const Vec2 target,
//                            Node **neigbours)
// {
//     static const Vec2 dirs[4] = {{0, -1}, {1, 0}, {0, 1}, {-1, 0}};
//     Tile tile = {0};
//     size_t idx = 0;
//     uint8_t intersection_tool = 0;
//     uint8_t intersection_tiles = 0;
//     Tile from_tile = map[from.pos.y * width + from.pos.x];
//     arrclear(*neigbours);
//     for (idx = 0; idx < 4; ++idx)
//     {
//         Vec2 new_pos = from.pos;
//         Node neig = from;
//         new_pos.x += dirs[idx].x;
//         new_pos.y += dirs[idx].y;

//         if (new_pos.x < 0 || new_pos.y < 0 || new_pos.x > width || new_pos.y > height)
//             continue;

//         tile = map[new_pos.y * width + new_pos.x];
//         intersection_tool = tile.tools & from.tool;
//         intersection_tiles = tile.tools & from_tile.tools;

//         if (intersection_tool != OPT_INVALID)
//         { // same tool, just new pos and +1 in minutes for the move.
//             neig.pos = new_pos;
//             neig.minutes += new_pos.x == target.x && new_pos.y == target.y && intersection_tool != OPT_TORCH ? 8 : 1;
//             neig.tool = intersection_tool;
//             arrpush(*neigbours, neig);
//         }
//         else if (intersection_tiles != OPT_INVALID)
//         { // the tools available in that tile are compatible with the tools in the next one.
//             neig.pos = new_pos;
//             neig.minutes += new_pos.x == target.x && new_pos.y == target.y && intersection_tiles != OPT_TORCH ? 15 : 8;
//             // neig.minutes += 8; // 7 for changeing and 1 for moving
//             neig.tool = intersection_tiles;
//             arrpush(*neigbours, neig);
//         }
//     }
// }

static int cmp_distance(const void *left, const void *right)
{
    const Node *a = left, *b = right;
    return (a->cost > b->cost) - (a->cost < b->cost);
}

static int count_steps(const Grid *grid, const Vec2 from, const Vec2 to, PchArena *arena)
{
    Node *queue = NULL;
    Node node = {0};
    size_t idx = 0;
    static const Vec2 dirs[4] = {{0, -1}, {1, 0}, {0, 1}, {-1, 0}};
    NodeSet *seen = NULL;

    bhinit(seen, arena);
    pqinit(queue, arena, cmp_distance);
    node.pos.x = from.x;
    node.pos.y = from.y;
    node.cost = 0;

    pqpush(queue, node);

    while (pqlen(queue) > 0)
    {   
        int saw = 0;
        pqpop(queue, &node);
        saw = bhgeti(seen, node);
        if(saw >= 0) continue;
        bhputs(seen, node);

        if (node.pos.x == to.x && node.pos.y == to.y)
        {
            return node.cost;
        }

        for(idx = 0; idx < 4; ++idx)
        {
            int nx = node.pos.x + dirs[idx].x;
            int ny = node.pos.y + dirs[idx].y;
            if (nx >= 0 &&  nx < grid->width && ny >= 0 && ny < grid->height) {
                char c = grid->data[ny * grid->width + nx];
                Node n = {0};
                int saw = 0;
                if(c == '#') continue;
                n.pos.x = nx;
                n.pos.y = ny;
                n.cost = node.cost + 1;

                saw = bhgeti(seen, n);
                if (saw < 0) {
                    pqpush(queue, n);
                }
            }
        }
        
    }
    return 0;
}

/* Function prototypes */
static Result solve(FILE *file);

/* Part 1 implementation */
static Result solve(FILE *file)
{
    PchArena arena = {0};
    Result result = {0};
    Grid *grids = NULL;
    char line[256];
    int height = 0;
    int width = 0;
    char *data = NULL;

    arrinit(data, &arena);
    arrinit(grids, &arena);

    while (fgets(line, sizeof(line), file))
    {
        int len = strlen(line) - 1;
        arrpushn(data, line, len);

        if(width == 0) width = len;

        if (*line == '\n') {
            Grid grid = {0};
            arrinit(grid.data, &arena);
            arrclone(data, grid.data, &arena);
            arrinit(grid.robots, &arena);
            arrinit(grid.shelters, &arena);
            grid.width = width;
            grid.height = height;
            arrpush(grids, grid);

            height = 0;
            width  = 0;
            arrclear(data);
            puts("newline");
        } else {
            height++;
        }
    }

    printf("grids %lu \n", arrlen(grids));
    {
        size_t idx = 0;
        Grid grid;
        result.part1 = 1;
        arrforeach(idx, grid, grids) {
            size_t i = 0;
            Vec2 p = {0};
            size_t grid_total = 0;
            set_robots_and_shelters(&grid);
            printf("grid width %d, height %d \n", grid.width, grid.height);
            printf("%s\n", grid.data);
            printf("robots");
            arrforeach(i, p, grid.robots) {
                printf(" (%d, %d)", p.x, p.y);
            }
            puts("");
            printf("shelters");
            arrforeach(i, p, grid.shelters) {
                printf(" (%d, %d)", p.x, p.y);
            }
            puts("");

            arrforeach(i, p, grid.robots) {
                Vec2 sp = grid.shelters[i];
                int distance = count_steps(&grid, p, sp, &arena);
                printf("distance from (%d,%d) to (%d,%d) -> %d\n", p.x,p.y, sp.x, sp.y, distance);
                grid_total += (size_t)distance;
            }
            result.part1 *= grid_total;
        }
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

    printf("part1: %lu\npart2: %lu\ntime spent: %.3fms\n", result.part1, result.part2, time_spent);
    return 0;
}
