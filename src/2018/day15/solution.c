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
} Step;

typedef struct Visited
{
    Vec2 key;
} Visited;

static const Vec2 dirs[4] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}}; // right down left up

// w would be what else apart to # is consider wall (for count our own as walls)
// -1 no move available
// 0 -> right, 1-> down, 2 -> left 3 -> up
static int less(const Step a, const Step b)
{

    if (a.distance == b.distance)
    {
        return a.dir < b.dir;
    }
    else
    {
        return a.distance < b.distance;
    }
}

static Step make_move(Map *grid, Vec2 pos, char w, char e, Arena *arena)
{
    Step *queue = NULL;
    Arena scratch = arena_scratch_create(arena, mega_byte * 2);
    Step cur = {0};
    Visited *visited = NULL;

    size_t i = 0;
    arrinit(queue, &scratch);
    bhinit(visited, &scratch);
    cur.pos = pos;
    cur.distance = 0;
    bhputs(visited, cur.pos);
    // printf("before push\n");
    arrheappush(queue, cur, Step, less);
    // printf("after push\n");

    while (arrlen(queue) > 0)
    {
        Vec2 cur_pos = {0};
        Step step = {0};
        int found = 0;
        // printf("before pop\n");
        arrheappop(queue, &step, Step, less);
        // printf("after pop\n");
        // if (1)
        // {
        //     printf("for position (%d,%d) the spot found is (%d,%d), distance: %d", pos.x, pos.y, cur.pos.x,
        //     cur.pos.y,
        //     cur.distance);
        // }
        if (bhget(grid, step.pos).v == e && mfok(grid))
        {
            // printf("for position (%d,%d) the spot found is (%d,%d), distance: %d", pos.x, pos.y, step.pos.x,
            // step.pos.y,
            //        step.distance);
            return step;
        }
        for (i = 0; i < 4; i++)
        {
            cur_pos.x = step.pos.x + dirs[i].x;
            cur_pos.y = step.pos.y + dirs[i].y;
            if ((found = bhgeti(grid, cur_pos)) > -1 && grid[found].value.v != w && grid[found].value.v != '#' &&
                bhgeti(visited, cur_pos) == -1)
            {
                cur.dir = step.distance == 0 ? i : step.distance;
                cur.distance = step.distance + 1;
                cur.pos = cur_pos;
                bhputs(visited, cur_pos);
                // printf("before\n");
                arrheappush(queue, cur, Step, less);
                // printf("after\n");
            }
        }
    }

    arena_scratch_destroy(arena, scratch);
    cur.dir = -1;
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
    size_t i = 0;
    int width = 0;
    int height = 0;

    Map *grid = NULL;
    /* Entity *entities = NULL; */

    bhinit(grid, &arena);
    /* arrinit(entities, &arena); */

    while ((linelen = getline(&line, &linecap, file)) > 0)
    {
        size_t len = strlen(line) - 1;
        if (line[0] == '\n')
            break;

        buff = line;
        line[len] = '\0';
        /* printf("%s\n", line); */
        width = 0;
        for (i = 0; i < len; i++)
        {
            Vec2 pos = {0};
            Tile t = {0};
            t.hp = *buff == 'G' || *buff == 'E' ? 200 : 0;

            pos.x = width;
            pos.y = height;
            t.v = *buff;

            bhput(grid, pos, t);

            buff++;
            width++;
        }
        height++;
    }

    printf("width: %d, height: %d\n", width, height);
    for (i = 0; i < arrlen(grid); i++)
    {
        printf("%c", grid[i].value.v);
        // if (grid[i].value.v == 'E' || grid[i].value.v == 'G')
        //     printf("(%d)", grid[i].value.hp);
        if (grid[i].key.x == (width - 1))
            printf("\n");
        if (grid[i].value.v == 'G' || grid[i].value.v == 'E')
        {
            Step move = make_move(grid, grid[i].key, grid[i].value.v, grid[i].value.v == 'G' ? 'E' : 'G', &arena);

            if (move.dir == -1)
                continue;

            if (move.distance > 1)
            {
                Vec2 k = {0};
                k.x = grid[i].key.x + dirs[move.dir].x;
                k.y = grid[i].key.y + dirs[move.dir].y;

                bhput(grid, k, grid[i].value);
                grid[i].value.v = '.';
            }
            else
            {
                Map *e = bhgetp(grid, move.pos);
                e->value.hp -= 3;
            }
            printf("(%d)", move.dir);
        }
    }

    printf("\n");

    for (i = 0; i < arrlen(grid); i++)
    {
        printf("%c", grid[i].value.v);
        if (grid[i].value.v == 'E' || grid[i].value.v == 'G')
            printf("(%d)", grid[i].value.hp);
        if (grid[i].key.x == (width - 1))
            printf("\n");
    }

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
