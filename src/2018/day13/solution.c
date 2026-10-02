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
typedef struct
{
    Vec2 key;
    char value;
} Map;

typedef struct Kart
{
    Vec2 pos;
    int dir; // 0 1 2 3 -> up right down left
    int t;   // (turn) 0 -> counter-clockwise, 1-> continue, 2->clockwise
} Kart;

/* typedef struct Kq */
/* { */
/*     Kart k1; */
/*     Kart k2; */
/*     int distance; */
/*     int lt1; // 0 -> counter-clockwise, 1-> continue, 2->clockwise */
/*     int lt2; // 0 -> counter-clockwise, 1-> continue, 2->clockwise */
/* } Kq; */

typedef struct Visited
{
    Vec2 key;
} Visited;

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

static Vec2 find_cross(Map *grid, Kart *karts, Arena *arena)
{
    Visited *coords = NULL;
    size_t i = 0;
    size_t k = 0;

    bhinit(coords, arena);
    for (i = 0; i < arrlen(karts); i++)
    {
        /* printf("(%d,%d) -> d: %d, t:%d\n", karts[i].pos.x, karts[i].pos.y, karts[i].dir, karts[i].t); */
        bhputs(coords, karts[i].pos);
    }
    printf("starting proccesing carts movements:\n");
    while (1)
    {
        // sort them from top -> bottom, left -> right
        qsort((void *)karts, arrlen(karts), sizeof(Kart), &compar);

        for (i = 0; i < arrlen(karts); i++)
        {
            Vec2 dir = dirs[karts[i].dir];
            char tile = '\0';
            Vec2 oldpos = {0};
            oldpos = karts[i].pos;

            // move
            karts[i].pos.x += dir.x;
            karts[i].pos.y += dir.y;

            // get new tile
            tile = bhget(grid, karts[i].pos);

            /* change direction if / or \ */
            karts[i].dir = new_direction(karts[i].dir, tile);

            /* check if it is an intersection and change direction */
            if (tile == '+')
            {
                karts[i].dir = turn(karts[i].dir, &karts[i].t);
            }

            if (bhgeti(coords, karts[i].pos) == -1)
            {
                bhdel(coords, oldpos);
                bhputs(coords, karts[i].pos);
            }
            else
            {
                /* printf("tick number is %zu and pos (%d,%d)\n", k, karts[i].pos.x, karts[i].pos.y); */
                return karts[i].pos;
            }
        }
        k++;
    }
}

static Vec2 find_last_standing(Map *grid, Kart *karts, Arena *arena)
{
    Visited *coords = NULL;
    size_t i = 0;
    size_t k = 0;
    size_t j = 0;
    Visited *removepos = NULL;
    bhinit(removepos, arena);

    bhinit(coords, arena);
    for (i = 0; i < arrlen(karts); i++)
    {
        bhputs(coords, karts[i].pos);
    }
    printf("starting proccesing carts movements:\n");
    while (1)
    {
        mclear(removepos);
        qsort((void *)karts, arrlen(karts), sizeof(Kart), &compar);

        for (i = 0; i < arrlen(karts); i++)
        {
            Vec2 dir = dirs[karts[i].dir];
            char tile = '\0';

            bhdel(coords, karts[i].pos);

            // move
            karts[i].pos.x += dir.x;
            karts[i].pos.y += dir.y;

            // get new tile
            tile = bhget(grid, karts[i].pos);

            /* change direction if / or \ */
            karts[i].dir = new_direction(karts[i].dir, tile);

            /* check if it is an intersection and change direction */
            if (tile == '+')
            {
                karts[i].dir = turn(karts[i].dir, &karts[i].t);
            }

            if (bhgeti(coords, karts[i].pos) == -1)
            {
                bhputs(coords, karts[i].pos);
            }
            else
            {
                /* printf("(%d,%d) collide at tick %zu\n", karts[i].pos.x, karts[i].pos.y, k); */
                /* bhdel(coords, karts[i].pos); */
                Vec2 trp = karts[i].pos;
                size_t next = i + 1;
                /* printf("%zu: removing (%d,%d) len %zu\n", k, trp.x, trp.y, arrlen(karts)); */

                /* for (j = 0; j < arrlen(karts); j++) */
                /* { */
                /*     printf("(%d,%d)\n", karts[j].pos.x, karts[j].pos.y); */
                /* } */
                /* bhputs(removepos, karts[i].pos); */
                bhdel(coords, trp);
                for (j = 0; j < arrlen(karts); j++)
                {
                    if (karts[j].pos.x == trp.x && karts[j].pos.y == trp.y)
                    {
                        // we know is sorted, so we can delete twice in place
                        /* arrdeli(karts, j); */
                        /* Keep the next unprocessed cart as deletions shift the array. */
                        if (j < next)
                            next--;
                        arrdeli(karts, j);
                        // go one back (we might have the )
                        j--;
                    }
                }
                // go one back (in this index now we have something new)
                i = next - 1;
                /* printf("%zu: finished len %zu\n", k, arrlen(karts)); */
                /* for (j = 0; j < arrlen(karts); j++) */
                /* { */
                /*     printf("(%d,%d)\n", karts[j].pos.x, karts[j].pos.y); */
                /* } */
            }
        }

        /* for (j = 0; j < arrlen(removepos); j++) */
        /* { */
        /*     printf("removing (%d,%d) len %zu, to remove len %zu at tick %zu\n", removepos[j].key.x,
         * removepos[j].key.y, */
        /*            arrlen(karts), arrlen(removepos), k); */
        /*     bhdel(coords, removepos[j]); */
        /*     /\* printf("bhdel finished\n"); *\/ */

        /*     for (i = 0; i < arrlen(karts); i++) */
        /*     { */
        /*         if (karts[i].pos.x == removepos[j].key.x && karts[i].pos.y == removepos[j].key.y) */
        /*         { */
        /*             arrdelui(karts, i); */
        /*             if (i > 0) */
        /*                 i--; */
        /*         } */
        /*     } */
        /*     printf("removed (%d,%d) len %zu at tick %zu\n", removepos[j].key.x, removepos[j].key.y, arrlen(karts),
         * k); */
        /* } */

        if (arrlen(karts) <= 1)
        {
            Vec2 last = {-1, -1};
            printf("cycle is %zu\n", k);
            if (arrlen(karts) == 1)
                last = karts[0].pos;
            return last;
        }
        k++;
    }
}

/* Function prototypes */
static Vec2 solve_part1(FILE *file);
static Vec2 solve_part2(FILE *file);
static void print_solution(Vec2 part1_result, Vec2 part2_result, double time_ms);

/* Part 1 implementation */
static Vec2 solve_part1(FILE *file)
{
    Arena arena = arena_create(mega_byte * 2); /* 1MB arena */
    char *line = NULL;
    char *buff = NULL;
    size_t linecap = 0;
    ssize_t linelen;
    Map *grid = NULL;
    Kart *karts = NULL;
    int x = 0, y = 0;
    Vec2 p = {0};
    static int kart_to_dir[255] = {0};
    /* size_t i = 0; */

    kart_to_dir['^'] = 0;
    kart_to_dir['>'] = 1;
    kart_to_dir['v'] = 2;
    kart_to_dir['<'] = 3;

    bhinit(grid, &arena);
    arrinit(karts, &arena);

    while ((linelen = getline(&line, &linecap, file)) > 0)
    {
        buff = line;
        while (*buff != '\n')
        {
            p.x = x++;
            p.y = y;
            if (!isspace(*buff))
            {
                bhput(grid, p, *buff);
            }

            if (*buff == 'v' || *buff == '^' || *buff == '>' || *buff == '<')
            {
                Kart kart = {0};
                kart.pos = p;
                kart.dir = kart_to_dir[(int)*buff];
                kart.t = 0;
                arrpush(karts, kart);
            }
            buff++;
        }
        x = 0;
        y++;
    }

    printf("carts found: %zu\n", arrlen(karts));

    p = find_cross(grid, karts, &arena);
    printf("solution part 1: %d,%d\n", p.x, p.y);
    arena_destroy(&arena);
    return p;
}

/* Part 2 implementation */
static Vec2 solve_part2(FILE *file)
{
    Arena arena = arena_create(mega_byte * 8); /* 1MB arena */
    char *line = NULL;
    char *buff = NULL;
    size_t linecap = 0;
    ssize_t linelen;
    Map *grid = NULL;
    Kart *karts = NULL;
    int x = 0, y = 0;
    Vec2 p = {0};
    static int kart_to_dir[255] = {0};
    /* size_t i = 0; */

    kart_to_dir['^'] = 0;
    kart_to_dir['>'] = 1;
    kart_to_dir['v'] = 2;
    kart_to_dir['<'] = 3;

    bhinit(grid, &arena);
    arrinit(karts, &arena);

    while ((linelen = getline(&line, &linecap, file)) > 0)
    {
        buff = line;
        while (*buff != '\n')
        {
            p.x = x++;
            p.y = y;
            if (!isspace(*buff))
            {
                bhput(grid, p, *buff);
            }

            if (*buff == 'v' || *buff == '^' || *buff == '>' || *buff == '<')
            {
                Kart kart = {0};
                kart.pos = p;
                kart.dir = kart_to_dir[(int)*buff];
                kart.t = 0;
                arrpush(karts, kart);
            }
            buff++;
        }
        x = 0;
        y++;
    }

    printf("carts found: %zu\n", arrlen(karts));

    p = find_last_standing(grid, karts, &arena);
    printf("solution part 2: %d,%d\n", p.x, p.y);
    arena_destroy(&arena);
    return p;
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
