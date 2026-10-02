/* Advent of Code Template for day_13
 * Generated template for solving AoC problems
 * Keep this file C89 compatible!
 */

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

typedef struct Vec2
{
    int x;
    int y;
} Vec2;

/* Problem-specific data structures */
typedef struct Grid
{
    char *tiles;
    size_t width;
    size_t height;
} Grid;

typedef struct Kart
{
    Vec2 pos;
    int dir; // 0 1 2 3 -> up right down left
    int t;   // (turn) 0 -> counter-clockwise, 1-> continue, 2->clockwise
} Kart;

static const Vec2 dirs[4] = {{0, -1}, {1, 0}, {0, 1}, {-1, 0}};

static int rot_clockwise(int dir)
{
    return (dir + 1) & 3;
}

static int rot_counterclockwise(int dir)
{
    return (dir - 1) & 3;
}

static int turn(int dir, int *t)
{
    int result = 0;
    if (*t == 0)
    {

        result = rot_counterclockwise(dir);
    }
    else if (*t == 1)
    {
        result = dir;
    }
    else if (*t == 2)
    {
        result = rot_clockwise(dir);
    }
    *t = (*t + 1) % 3;
    return result;
}

/* void */
/*        qsort(void *base,               size_t nel,                size_t width, */
/*            int (*compar)(const void *, const void *)); */

static int compar(const void *a, const void *b)
{
    Kart *ak = (Kart *)a;
    Kart *bk = (Kart *)b;

    /* printf("k1 pos %d,%d | k2 pos %d,%d\n", ak->pos.x, ak->pos.y, bk->pos.x, bk->pos.y); */
    if (bk->pos.y != ak->pos.y)
    {
        return ak->pos.y - bk->pos.y;
    }
    else
    {
        return ak->pos.x - bk->pos.x;
    }
}

static int new_direction(int current_dir, char tile)
{
    if (tile == '\\')
    {
        if ((current_dir & 1) == 0)
            return rot_counterclockwise(current_dir);
        else
            return rot_clockwise(current_dir);
    }
    else if (tile == '/')
    {
        if ((current_dir & 1) == 0)
            return rot_clockwise(current_dir);
        else
            return rot_counterclockwise(current_dir);
    }

    return current_dir;
}

/* Measure the rectangle, then fill it without trimming meaningful spaces. */
static Grid read_grid(FILE *file, Kart **karts, Arena *arena)
{
    Grid grid = {0};
    char *line = NULL;
    size_t linecap = 0;
    size_t length, x, y = 0;
    static const char cart_dirs[] = "^>v<";

    while (getline(&line, &linecap, file) > 0)
    {
        length = strcspn(line, "\r\n");
        if (length > grid.width)
            grid.width = length;
        grid.height++;
    }
    rewind(file);
    if (grid.width == 0 || grid.height == 0)
    {
        free(line);
        return grid;
    }

    grid.tiles = arena_calloc(arena, grid.height, grid.width, 1);
    arrinit(*karts, arena);
    while (getline(&line, &linecap, file) > 0)
    {
        length = strcspn(line, "\r\n");
        for (x = 0; x < length; x++)
        {
            const char *direction = strchr(cart_dirs, line[x]);
            grid.tiles[y * grid.width + x] = line[x];
            if (direction != NULL)
            {
                Kart kart = {0};
                kart.pos.x = (int)x;
                kart.pos.y = (int)y;
                kart.dir = (int)(direction - cart_dirs);
                arrpush(*karts, kart);
                grid.tiles[y * grid.width + x] = (kart.dir & 1) ? '-' : '|';
            }
        }
        y++;
    }
    free(line);
    return grid;
}

static int move_cart(const Grid *grid, Kart *kart)
{
    Vec2 dir = dirs[kart->dir];
    char tile;

    kart->pos.x += dir.x;
    kart->pos.y += dir.y;
    if ((size_t)kart->pos.x >= grid->width || (size_t)kart->pos.y >= grid->height)
        return 0;

    tile = grid->tiles[(size_t)kart->pos.y * grid->width + (size_t)kart->pos.x];
    if (tile == '\0' || tile == ' ')
        return 0;
    kart->dir = new_direction(kart->dir, tile);
    if (tile == '+')
        kart->dir = turn(kart->dir, &kart->t);
    return 1;
}

/* ponytail: linear scan; an occupancy array if cart counts become large. */
static int colliding_cart(Kart *karts, size_t current)
{
    size_t j;
    for (j = 0; j < arrlen(karts); j++)
    {
        if (j != current && karts[j].pos.x == karts[current].pos.x &&
            karts[j].pos.y == karts[current].pos.y)
            return (int)j;
    }
    return -1;
}

static Vec2 find_cross(const Grid *grid, Kart *karts)
{
    Vec2 none = {-1, -1};
    size_t i;

    while (arrlen(karts) > 1)
    {
        qsort(karts, arrlen(karts), sizeof(Kart), compar);
        for (i = 0; i < arrlen(karts); i++)
        {
            if (!move_cart(grid, &karts[i]))
                return none;
            if (colliding_cart(karts, i) >= 0)
                return karts[i].pos;
        }
    }
    return none;
}

static Vec2 find_last_standing(const Grid *grid, Kart *karts)
{
    Vec2 none = {-1, -1};
    size_t i;

    while (arrlen(karts) > 1)
    {
        qsort(karts, arrlen(karts), sizeof(Kart), compar);
        for (i = 0; i < arrlen(karts); i++)
        {
            int other;
            if (!move_cart(grid, &karts[i]))
                return none;
            other = colliding_cart(karts, i);
            if (other >= 0)
            {
                /* Delete the higher index first to preserve this tick's order. */
                size_t low = i < (size_t)other ? i : (size_t)other;
                size_t high = i > (size_t)other ? i : (size_t)other;
                arrdeli(karts, high);
                arrdeli(karts, low);
                /* Resume at the next cart that has not moved this tick. */
                if ((size_t)other < i)
                    i--;
                i--;
            }
        }
    }
    return arrlen(karts) == 1 ? karts[0].pos : none;
}

/* Part 1 implementation */
static Vec2 solve_part1(FILE *file)
{
    Arena arena = arena_create(mega_byte * 2);
    Kart *karts = NULL;
    Grid grid = read_grid(file, &karts, &arena);
    Vec2 result = find_cross(&grid, karts);
    arena_destroy(&arena);
    return result;
}

/* Part 2 implementation */
static Vec2 solve_part2(FILE *file)
{
    Arena arena = arena_create(mega_byte * 8);
    Kart *karts = NULL;
    Grid grid = read_grid(file, &karts, &arena);
    Vec2 result = find_last_standing(&grid, karts);
    arena_destroy(&arena);
    return result;
}

/* Print formatted solution */
static void print_solution(Vec2 part1_result, Vec2 part2_result, double time_ms)
{
    printf("=== day_13 Results ===\n");
    printf("Part 1: %d,%d\n", part1_result.x, part1_result.y);
    printf("Part 2: %d,%d\n", part2_result.x, part2_result.y);
    printf("Time: %.3f ms\n", time_ms);
    printf("===================\n");
}

/* Main function */
int main(int argc, char **argv)
{
    const char *filename;
    FILE *file;
    struct timeval start, end;
    double time_spent;
    Vec2 part1_result, part2_result;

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
    gettimeofday(&start, NULL);
    part1_result = solve_part1(file);

    /* Reset file pointer for part 2 */
    rewind(file);

    /* Solve part 2 */
    part2_result = solve_part2(file);
    gettimeofday(&end, NULL);

    fclose(file);

    /* Calculate time */
    time_spent = (end.tv_sec - start.tv_sec) * 1000.0;
    time_spent += (end.tv_usec - start.tv_usec) / 1000.0;

    /* Print results */
    if (part1_result.x >= 0 && part2_result.x >= 0)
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
