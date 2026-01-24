/* Advent of Code Template for day_15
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

/* typedef struct Entity */
/* { */
/*     Vec2 pos; */
/*     int hp; */
/*     int af; */
/*     char bicho; */
/* } Entity; */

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

static const Vec2 dirs[4] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}}; // right down left up

/* static int compar(const void *a, const void *b) */
/* { */
/*     Entity *ak = (Entity *)a; */
/*     Entity *bk = (Entity *)b; */

/*     /\* printf("k1 pos %d,%d | k2 pos %d,%d\n", ak->pos.x, ak->pos.y, bk->pos.x, bk->pos.y); *\/ */
/*     if (bk->pos.y != ak->pos.y) */
/*     { */
/*         return ak->pos.y - bk->pos.y; */
/*     } */
/*     else */
/*     { */
/*         return ak->pos.x - bk->pos.x; */
/*     } */
/* } */

/* Function prototypes */
static int solve_part1(FILE *file);
static int solve_part2(FILE *file);
static void print_solution(int part1_result, int part2_result, double time_ms);

/* Part 1 implementation */
static int solve_part1(FILE *file)
{
    Arena arena = arena_create(mega_byte); /* 1MB arena */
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
            /* if (*buff == 'G' || *buff == 'E') */
            /* { */
            /* Entity en = {0}; */
            Vec2 pos = {0};
            Tile t = {0};
            t.hp = 200;
            /* t.af = 3; */
            pos.x = width;
            pos.y = height;
            /* en.pos = pos; */
            t.v = *buff;
            /* t.pos = pos; */
            /* t.v = '.'; */

            /* arrpush(entities, en); */
            bhput(grid, pos, t);
            /* } */
            /* else */
            /* { */
            /*     Vec2 pos = {0}; */
            /*     Tile t = {0}; */
            /*     pos.x = width; */
            /*     pos.y = height; */
            /*     t.pos = pos; */
            /*     t.v = *buff; */

            /*     arrpush(grid, t); */
            /* } */
            buff++;
            width++;
        }
        height++;
    }

    /* for (i = 0; i < arrlen(entities); i++) */
    /* { */
    /*     printf("bicho %c, pos: (%d,%d), hp: %d, af: %d\n", entities[i].bicho, entities[i].pos.x, entities[i].pos.y,
     */
    /*            entities[i].hp, entities[i].af); */
    /* } */

    printf("width: %d, height: %d\n", width, height);
    for (i = 0; i < arrlen(grid); i++)
    {
        printf("%c", grid[i].value.v);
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
