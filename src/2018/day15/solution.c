/* Advent of Code Template for day_15
 * Generated template for solving AoC problems
 * Keep this file C89 compatible!
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
/* static const Vec2 dirs[4] = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}}; // left down right up */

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
    else
    {
        return a.hp < b.hp;
    }
}

static void print_grid(Map *grid, int width)
{
    size_t i = 0;
    for (i = 0; i < arrlen(grid); i++)
    {
        printf("%c", grid[i].value.v);
        // if (grid[i].value.v == 'E' || grid[i].value.v == 'G')
        //     printf("(%d)", grid[i].value.hp);
        if (grid[i].key.x == (width - 1))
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

static Step make_move(Map *grid, Vec2 pos, char w, char e, Arena *arena)
{
    Step *queue = NULL;
    Arena scratch = arena_scratch_create(arena, mega_byte * 2);
    Visited *visited = NULL;
    size_t i = 0;
    Step cur = {0};

    cur.pos = pos;
    cur.distance = 0;

    arrinit(queue, &scratch);
    bhinit(visited, &scratch);
    bhputs(visited, cur.pos);

    // printf("before push\n");
    arrheappush(queue, cur, Step, less);
    // printf("after push\n");

    while (arrlen(queue) > 0)
    {
        Vec2 cur_pos = {0};
        Step step = {0};
        int found = 0;

        arrheappop(queue, &step, Step, less);

        if (bhget(grid, step.pos).v == e && mfok(grid))
        {
            // if (pos.x == 5 && pos.y == 2)
            // {
            //     printf("found this %c at (%d,%d) for (5,2)\n", bhget(grid, step.pos).v, step.pos.x, step.pos.y);
            // }
            return step;
        }

        for (i = 0; i < 4; i++)
        {
            cur_pos.x = step.pos.x + dirs[i].x;
            cur_pos.y = step.pos.y + dirs[i].y;
            found = bhgeti(grid, cur_pos);
            if (found > -1 && grid[found].value.v != w && grid[found].value.v != '#' && bhgeti(visited, cur_pos) == -1)
            {
                Step next = {0};
                next.dir = step.distance == 0 ? i : step.dir;
                next.distance = step.distance + 1;
                next.pos = cur_pos;
                next.hp = grid[found].value.hp;
                bhputs(visited, cur_pos);
                arrheappush(queue, next, Step, less);
            }
        }
    }

    arena_scratch_destroy(arena, scratch);
    cur.dir = -1;
    cur.distance = -1;
    return cur;
}

/* Function prototypes */
static int solve_part1(FILE *file);
static int solve_part2(FILE *file);
static void print_solution(int part1_result, int part2_result, double time_ms);

/* Part 1 implementation */
static int solve_part1(FILE *file)
{
    Arena arena = arena_create(mega_byte * 1024); /* 1MB arena */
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

    while (TE > 0 && TG > 0)
    {
        qsort((void *)entities, arrlen(entities), sizeof(Vec2), &compar);
        for (i = 0; i < arrlen(entities); i++)
        {
            Tile val = bhget(grid, entities[i]);
            Map *e = NULL;
            if (j == 23)
            {
                print_grid(grid, width);
            }

            if (val.v == 'E' || val.v == 'G')
            {
                Step move = make_move(grid, entities[i], val.v, val.v == 'G' ? 'E' : 'G', &arena);

                if (move.dir == -1)
                {
                    continue;
                }

                if (move.distance > 1)
                {
                    Vec2 k = {0};
                    k.x = entities[i].x + dirs[move.dir].x;
                    k.y = entities[i].y + dirs[move.dir].y;

                    bhput(grid, k, val);
                    e = bhgetp(grid, entities[i]);
                    e->value.v = '.';
                    entities[i] = k;
                }

                if (move.distance <= 2)
                {
                    e = bhgetp(grid, move.pos);
                    e->value.hp -= ATTACK_POWER;
                    for (k = 0; k < arrlen(entities); k++)
                    {
                        if (entities[k].x == move.pos.x && entities[k].y == move.pos.y)
                            break;
                    }
                    if (e->value.hp <= 0)
                    {
                        TG -= e->value.v == 'G' ? 1 : 0;
                        TE -= e->value.v == 'E' ? 1 : 0;

                        e->value.v = '.';
                        arrdeli(entities, k);
                        if (k < i)
                        {
                            i--;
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
    return result;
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
