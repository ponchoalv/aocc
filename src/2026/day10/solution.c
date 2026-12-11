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

typedef struct {
    uint8_t bytes[1 + 2 * 12];
} Puntos;

typedef struct {
    Puntos puntos;
    int cost;
} Nodes;

typedef struct {
    Puntos key;
} NodesSet;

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

static int puntos_iguales(const Puntos *a, const Puntos *b)
{
   return memcmp(a->bytes, b->bytes, sizeof a->bytes) == 0;
}

static Puntos hacer_key(const Vec2 *puntos)
{
   Puntos key = {{0}};
   size_t i;
   size_t n = arrlen(puntos);

   key.bytes[0] = (uint8_t)n;
   for (i = 0; i < n; ++i) {
       key.bytes[1 + 2*i] = (uint8_t)puntos[i].x;
       key.bytes[2 + 2*i] = (uint8_t)puntos[i].y;
   }
   return key;
}

static size_t leer_key(Puntos key, Vec2 puntos[12])
{
   size_t n = key.bytes[0];
   size_t i;

   for (i = 0; i < n; ++i) {
       puntos[i].x = key.bytes[1 + 2*i];
       puntos[i].y = key.bytes[2 + 2*i];
   }

   return n;
}


static int cmp_distance(const void *left, const void *right)
{
    const Node *a = left, *b = right;
    return (a->cost > b->cost) - (a->cost < b->cost);
}

static int cmp_distance_multi(const void *left, const void *right)
{
    const Nodes *a = left, *b = right;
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

static int count_steps_multi(const Grid *grid, PchArena *arena)
{
    Nodes *queue = NULL;
    Nodes node = {0};
    size_t idx = 0;
    static const Vec2 dirs[4] = {{0, -1}, {1, 0}, {0, 1}, {-1, 0}};
    NodesSet *seen = NULL;
    Puntos target = hacer_key(grid->shelters);
    Vec2 ps[12] = {0};

    bhinit(seen, arena);
    pqinit(queue, arena, cmp_distance_multi);

    node.puntos = hacer_key(grid->robots);
    node.cost = 0;

    pqpush(queue, node);

    while (pqlen(queue) > 0)
    {
        int saw = 0;
        size_t n;
        pqpop(queue, &node);
        saw = bhgeti(seen, node.puntos);
        if (saw >= 0) continue;
        bhputs(seen, node.puntos);

        if (puntos_iguales(&node.puntos, &target))
            return node.cost;

        n = leer_key(node.puntos, ps);
        for (idx = 0; idx < 4; ++idx)
        {
            size_t i;
            Nodes no = node;
            no.cost = node.cost + 1;

            for (i = 0; i < n; ++i)
            {
                Vec2 cpos = ps[i];
                int nx = cpos.x + dirs[idx].x;
                int ny = cpos.y + dirs[idx].y;
                size_t otro;

                if (nx >= 0 && nx < grid->width && ny >= 0 && ny < grid->height &&
                    grid->data[ny * grid->width + nx] != '#')
                {
                    no.puntos.bytes[1 + 2*i] = (uint8_t)nx;
                    no.puntos.bytes[2 + 2*i] = (uint8_t)ny;
                }

                for (otro = 0; otro < i; ++otro)
                    if (no.puntos.bytes[1 + 2*otro] == no.puntos.bytes[1 + 2*i] &&
                        no.puntos.bytes[2 + 2*otro] == no.puntos.bytes[2 + 2*i])
                        break;
                if (otro < i)
                    break;
            }

            if (i == n && bhgeti(seen, no.puntos) < 0)
                pqpush(queue, no);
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
        result.part2 = 1;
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

            {
                int steps = count_steps_multi(&grid, &arena);
                printf("distance %d\n", steps);
                result.part2 *= steps;
            }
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
