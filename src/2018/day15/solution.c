/* Advent of Code Template for day_15
 * Generated template for solving AoC problems
 * Keep this file C89 compatible!
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <sys/time.h>

#define ARENA_IMPLEMENTATION
#include "../../../libs/arena.h"

#define PCH_REALLOC(A, P, N) (arena_realloc(A, P, N, sizeof(void *)))
#define PCH_FREE(A, P) ((void)0)

#define PCH_DS_IMPLEMENTATION
#include "../../../libs/pch_ds.h"

typedef struct Vec2
{
    int x;
    int y;
} Vec2;

// typedef struct Entity
// {
//     Vec2 pos;
//     int hp;
//     int af;
//     char bicho;
// } Entity;

typedef struct Tile
{
    char v;
    int hp;
} Tile;

typedef struct Map
{
    Vec2 key;
    Tile value;
} Map;

typedef struct Step
{
    Vec2 pos;
    int distance;
    int dir;
    int hp;
} Step;

typedef struct Visited
{
    Vec2 key;
} Visited;

static const Vec2 dirs[4] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}}; // right down left up

#define ATTACK_POWER 3
#define HIT_POINTS 200

// w would be what else apart to # is consider wall (for count our own as walls)
// -1 no move available
// 0 -> right, 1-> down, 2 -> left 3 -> up
static int less(const Step a, const Step b)
{
    if (a.distance != b.distance)
    {
        return a.distance < b.distance;
    }
    else if (a.dir != b.dir)
    {
        return a.dir < b.dir;
    }
    else if (a.pos.y != b.pos.y)
    {
        return a.pos.y < b.pos.y;
    }
    else
    {
        return a.pos.x < b.pos.x;
    }
}

static void print_grid(Map *grid, int width)
{
    size_t i = 0;
    /* Find the height by checking the grid */
    int height = 1;
    for (i = 0; i < arrlen(grid); i++)
    {
        if (grid[i].key.y >= height)
            height = grid[i].key.y + 1;
    }
    
    /* Print grid in proper row-column order */
    int y = 0;
    int x = 0;
    for (y = 0; y < height; y++)
    {
        for (x = 0; x < width; x++)
        {
            Vec2 pos = {x, y};
            int idx = bhgeti(grid, pos);
            
            if (idx >= 0)
            {
                Tile t = grid[idx].value;
                if (t.v == 'E' || t.v == 'G')
                    printf("%c(%d)", t.v, t.hp);
                else
                    printf("%c", t.v);
            }
            else
            {
                printf("?");  /* Should not happen if grid is complete */
            }
        }
        printf("\n");
    }
}

static int compar(const void *a, const void *b)
{
    Vec2 *ak = (Vec2 *)a;
    Vec2 *bk = (Vec2 *)b;

    // printf("k1 pos %d,%d | k2 pos %d,%d\n", ak->x, ak->y, bk->x, bk->y);
    if (bk->y != ak->y)
    {
        return ak->y - bk->y;
    }
    else
    {
        return ak->x - bk->x;
    }
}

/* BFS-based pathfinding to find path towards enemies */
static Step make_move(Map *grid, Vec2 pos, char w, char e, Arena *arena)
{
    Step result = {pos, -1, -1, 0};
    
    /* Check if any adjacent enemy exists for direct attack */
    for (int i = 0; i < 4; i++)
    {
        Vec2 adj = {pos.x + dirs[i].x, pos.y + dirs[i].y};
        int idx = bhgeti(grid, adj);
        if (idx >= 0 && grid[idx].value.v == e)
        {
            /* Adjacent enemy found - no move needed, just mark for attack */
            result.dir = i;
            result.distance = 0;
            return result;
        }
    }
    
    /* BFS to find nearest enemy and shortest path */
    Vec2 *queue = NULL;
    int *parent_dir = NULL;
    int *dist_array = NULL;
    arrinit(queue, arena);
    arrinit(parent_dir, arena);
    arrinit(dist_array, arena);
    
    /* Visited map */
    int visited[32][32];
    memset(visited, -1, sizeof(visited));
    
    visited[pos.y][pos.x] = 0;
    arrpush(queue, pos);
    arrpush(parent_dir, -1);
    arrpush(dist_array, 0);
    
    int best_dist = INT_MAX;
    Vec2 first_step = {-1, -1};
    int first_step_dir = -1;
    
    int head = 0;
    while (head < arrlen(queue) && visited[queue[head].y][queue[head].x] < best_dist)
    {
        Vec2 curr = queue[head];
        int curr_dist = visited[curr.y][curr.x];
        head++;
        
        /* Try all 4 directions */
        for (int d = 0; d < 4; d++)
        {
            Vec2 next = {curr.x + dirs[d].x, curr.y + dirs[d].y};
            
            /* Bounds check */
            if (next.x < 0 || next.x >= 32 || next.y < 0 || next.y >= 32)
                continue;
            
            /* Already visited */
            if (visited[next.y][next.x] >= 0)
                continue;
            
            int idx = bhgeti(grid, next);
            char cell = '.';
            if (idx >= 0)
                cell = grid[idx].value.v;
            
            /* Cannot walk through walls */
            if (cell == '#')
                continue;
            
            int next_dist = curr_dist + 1;
            visited[next.y][next.x] = next_dist;
            
            /* Found enemy? */
            if (cell == e)
            {
                if (next_dist < best_dist)
                {
                    best_dist = next_dist;
                    
                    /* Find first move to reach this enemy */
                    if (curr_dist == 1)
                    {
                        /* This is adjacent to start, so curr is first move */
                        first_step = curr;
                        first_step_dir = d;
                    }
                    else
                    {
                        /* Backtrack from curr */
                        Vec2 trace = curr;
                        while (visited[trace.y][trace.x] > 1)
                        {
                            /* Find predecessor */
                            int found = 0;
                            for (int dd = 0; dd < 4; dd++)
                            {
                                Vec2 pred = {trace.x + dirs[dd].x, trace.y + dirs[dd].y};
                                if (pred.x >= 0 && pred.x < 32 && pred.y >= 0 && pred.y < 32 
                                    && visited[pred.y][pred.x] == visited[trace.y][trace.x] - 1)
                                {
                                    trace = pred;
                                    found = 1;
                                    break;
                                }
                            }
                            if (!found) break;
                        }
                        first_step = trace;
                        for (int dd = 0; dd < 4; dd++)
                        {
                            if (pos.x + dirs[dd].x == trace.x && pos.y + dirs[dd].y == trace.y)
                            {
                                first_step_dir = dd;
                                break;
                            }
                        }
                    }
                }
                continue;  /* Don't add enemy to queue */
            }
            
            /* Can walk on empty cells */
            if (cell == '.')
            {
                arrpush(queue, next);
            }
        }
    }
    
    if (first_step_dir >= 0)
    {
        result.dir = first_step_dir;
        result.distance = 1;
        result.pos.x = pos.x + dirs[first_step_dir].x;
        result.pos.y = pos.y + dirs[first_step_dir].y;
    }
    
    return result;
}

/* Function prototypes */
static int solve_part1(FILE *file);
static int solve_part2(FILE *file);
static void print_solution(int part1_result, int part2_result, double time_ms);

/* Part 1 implementation */
static int solve_part1(FILE *file)
{
    Arena arena = arena_create(mega_byte * 512); /* 512MB arena */
    int result = 0;
    char *line = NULL;
    char *buff = NULL;
    size_t linecap = 0;
    ssize_t linelen;
    size_t i = 0, j = 0, k = 0;
    int width = 0;
    int height = 0;
    Vec2 *entities = NULL;
    int TG = 0;
    int TE = 0;
    int sum = 0;

    Map *grid = NULL;

    bhinit(grid, &arena);
    arrinit(entities, &arena);

    while ((linelen = getline(&line, &linecap, file)) > 0)
    {
        size_t len = strlen(line) - 1;
        if (line[0] == '\n')
            break;

        buff = line;
        line[len] = '\0';
        width = 0;
        for (i = 0; i < len; i++)
        {
            Vec2 pos = {0};
            Tile t = {0};
            t.hp = *buff == 'G' || *buff == 'E' ? HIT_POINTS : 0;

            TG += *buff == 'G' ? 1 : 0;
            TE += *buff == 'E' ? 1 : 0;

            pos.x = width;
            pos.y = height;
            t.v = *buff;

            bhput(grid, pos, t);

            if (t.hp == HIT_POINTS)
                arrpush(entities, pos);

            buff++;
            width++;
        }
        height++;
    }

    printf("width: %d, height: %d\n", width, height);
    printf("elf count: %d, gobblins count %d\n", TE, TG);

    int round = 0;
    while (TE > 0 && TG > 0)
    {
        if (round % 10 == 0)
            fprintf(stderr, "Round %d: TE=%d TG=%d\n", round, TE, TG);
        round++;
        qsort((void *)entities, arrlen(entities), sizeof(Vec2), &compar);
        for (i = 0; i < arrlen(entities); i++)
        {
            size_t eidx;
            Map *e = bhgetp(grid, entities[i]);
            Tile val = e->value;

            fprintf(stderr, "  Checking entity %zu at (%d,%d) type=%c\n", i, entities[i].x, entities[i].y, val.v);

            if (val.v == 'E' || val.v == 'G')
            {
                Step move = make_move(grid, entities[i], val.v, val.v == 'G' ? 'E' : 'G', &arena);

                fprintf(stderr, "    Move result: dir=%d dist=%d\n", move.dir, move.distance);

                if (move.dir == -1)
                {
                    continue;
                }

                if (move.distance > 0 && move.dir != -1)
                {
                    Vec2 new_pos = {0};
                    new_pos.x = entities[i].x + dirs[move.dir].x;
                    new_pos.y = entities[i].y + dirs[move.dir].y;

                    bhput(grid, new_pos, val);
                    e = bhgetp(grid, entities[i]);
                    e->value.v = '.';
                    entities[i] = new_pos;
                }

                /* Attack any adjacent enemy with lowest HP */
                {
                    Vec2 target_pos = {0};
                    int min_hp = INT_MAX;
                    int found_target = -1;
                    size_t d;
                    /* Reading order: up, down, left, right */
                    static const Vec2 attack_dirs[4] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};

                    for (d = 0; d < 4; d++)
                    {
                        Vec2 adj_pos = {0};
                        adj_pos.x = entities[i].x + attack_dirs[d].x;
                        adj_pos.y = entities[i].y + attack_dirs[d].y;
                        
                        int adj_idx = bhgeti(grid, adj_pos);
                        if (adj_idx > -1)
                        {
                            Tile adj_tile = grid[adj_idx].value;
                            char enemy_type = val.v == 'G' ? 'E' : 'G';
                            
                            if (adj_tile.v == enemy_type && adj_tile.hp > 0 && adj_tile.hp < min_hp)
                            {
                                min_hp = adj_tile.hp;
                                target_pos = adj_pos;
                                found_target = adj_idx;
                            }
                        }
                    }

                    if (found_target >= 0)
                    {
                        grid[found_target].value.hp -= ATTACK_POWER;
                        if (grid[found_target].value.hp <= 0)
                        {
                            TG -= grid[found_target].value.v == 'G' ? 1 : 0;
                            TE -= grid[found_target].value.v == 'E' ? 1 : 0;

                            grid[found_target].value.v = '.';
                            
                            for (eidx = 0; eidx < arrlen(entities); eidx++)
                            {
                                if (entities[eidx].x == target_pos.x && entities[eidx].y == target_pos.y)
                                {
                                    arrdeli(entities, eidx);
                                    if (eidx < i)
                                    {
                                        i--;
                                    }
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
        j++;
    }

    print_grid(grid, width);
    for (i = 0; i < arrlen(entities); i++)
    {
        sum += bhget(grid, entities[i]).hp;
    }

    printf("rounds: %zu, and sum %d, result %d\n", j, sum, (int)j * sum);
    arena_destroy(&arena);
    return (int)j * sum;
}

/* Part 2 implementation */
static int solve_part2(FILE *file)
{
    Arena arena = arena_create(mega_byte); /* 1MB arena */
    int result = 0;
    char line[256];

    /* TODO: Implement part 2 solution here */

    /* Remove this placeholder code and implement your solution */
    while (fgets(line, sizeof(line), file))
    {
        /* TODO: Process each line */
        result++;
    }

    arena_destroy(&arena);
    return result;
}

/* Print formatted solution */
static void print_solution(int part1_result, int part2_result, double time_ms)
{
    printf("=== day_15 Results ===\n");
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
    struct timeval start, end;
    double time_spent;
    int part1_result, part2_result;

    /* Determine input filename */
    if (argc > 1)
    {
        filename = argv[1];
    }
    else
    {
        /* Default to input.txt in the same directory as this solution */
        filename = "/Users/alfonso.alvarez/github/ponchoalv/aocc/src/2018/day15/example.txt";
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
