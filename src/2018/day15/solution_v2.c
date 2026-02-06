/* Minimal AoC 2018 Day 15 Solution */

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

typedef struct {
    int x, y;
} Vec2;

typedef struct {
    char v;
    int hp;
} Tile;

typedef struct {
    Vec2 key;
    Tile value;
} Map;

typedef struct {
    Vec2 pos;
    int distance;
    int dir;
} Step;

typedef struct {
    Vec2 key;
} Visited;

/* Directions: right, down, left, up */
static const Vec2 dirs[4] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};

#define ATTACK_POWER 3
#define HIT_POINTS 200

static int less_step(const Step a, const Step b)
{
    if (a.distance != b.distance)
        return a.distance < b.distance;
    if (a.dir != b.dir)
        return a.dir < b.dir;
    return 0;
}

static int compar_vec2(const void *a, const void *b)
{
    Vec2 *ak = (Vec2 *)a;
    Vec2 *bk = (Vec2 *)b;
    if (ak->y != bk->y)
        return ak->y - bk->y;
    return ak->x - bk->x;
}

static void print_grid(Map *grid, int width)
{
    size_t i = 0;
    for (i = 0; i < arrlen(grid); i++) {
        printf("%c", grid[i].value.v);
        if (grid[i].value.v == 'E' || grid[i].value.v == 'G')
            printf("(%d)", grid[i].value.hp);
        if (grid[i].key.x == (width - 1))
            printf("\n");
    }
}

static Step find_move(Map *grid, Vec2 pos, char self_type, char enemy_type, Arena *arena)
{
    Step *queue = NULL;
    Arena scratch = arena_scratch_create(arena, mega_byte);
    Visited *visited = NULL;
    size_t i;
    Step cur = {0};
    Step result = {-1, -1, -1};

    cur.pos = pos;
    cur.distance = 0;
    cur.dir = -1;

    arrinit(queue, &scratch);
    bhinit(visited, &scratch);
    bhputs(visited, pos);
    arrheappush(queue, cur, Step, less_step);

    while (arrlen(queue) > 0) {
        Vec2 npos;
        Step step;
        int found;

        arrheappop(queue, &step, Step, less_step);

        /* Found an enemy - return */
        if (bhget(grid, step.pos).v == enemy_type && mfok(grid)) {
            arena_scratch_destroy(arena, scratch);
            return step;
        }

        /* Expand to neighbors */
        for (i = 0; i < 4; i++) {
            npos.x = step.pos.x + dirs[i].x;
            npos.y = step.pos.y + dirs[i].y;

            found = bhgeti(grid, npos);
            if (found > -1 && grid[found].value.v != '#' && grid[found].value.v != self_type &&
                bhgeti(visited, npos) == -1) {
                Step next = {0};
                next.pos = npos;
                next.distance = step.distance + 1;
                next.dir = (step.distance == 0) ? i : step.dir;
                bhputs(visited, npos);
                arrheappush(queue, next, Step, less_step);
            }
        }
    }

    arena_scratch_destroy(arena, scratch);
    result.distance = -1;
    result.dir = -1;
    return result;
}

static int solve_part1(FILE *file)
{
    Arena arena = arena_create(mega_byte * 512);
    Map *grid = NULL;
    Vec2 *entities = NULL;
    char line[256];
    int width = 0, height = 0;
    int elf_count = 0, goblin_count = 0;
    size_t round = 0;
    int remaining_hp = 0;

    bhinit(grid, &arena);
    arrinit(entities, &arena);

    /* Parse input */
    while (fgets(line, sizeof(line), file)) {
        size_t len = strlen(line);
        if (line[0] == '\n' && len == 1) break;
        if (line[len-1] == '\n') line[--len] = '\0';

        for (size_t i = 0; i < len; i++) {
            Vec2 pos = {(int)i, height};
            Tile t = {line[i], line[i] == 'G' || line[i] == 'E' ? HIT_POINTS : 0};

            if (line[i] == 'G') goblin_count++;
            if (line[i] == 'E') elf_count++;

            bhput(grid, pos, t);
            if (t.hp > 0) arrpush(entities, pos);
        }
        height++;
        width = (int)len;
    }

    /* Combat */
    while (elf_count > 0 && goblin_count > 0) {
        qsort(entities, arrlen(entities), sizeof(Vec2), compar_vec2);

        for (size_t i = 0; i < arrlen(entities); i++) {
            Tile val = bhget(grid, entities[i]);
            if (val.v == '.') continue; /* Already dead */

            char enemy = (val.v == 'G') ? 'E' : 'G';
            Step move = find_move(grid, entities[i], val.v, enemy, &arena);

            if (move.dir == -1) continue;

            /* Move */
            if (move.distance > 1) {
                Vec2 newpos = {entities[i].x + dirs[move.dir].x, entities[i].y + dirs[move.dir].y};
                bhput(grid, newpos, val);
                Map *old = bhgetp(grid, entities[i]);
                old->value.v = '.';
                entities[i] = newpos;
            }

            /* Attack adjacent */
            for (size_t d = 0; d < 4; d++) {
                Vec2 apos = {entities[i].x + dirs[d].x, entities[i].y + dirs[d].y};
                int aidx = bhgeti(grid, apos);
                if (aidx >= 0 && grid[aidx].value.v == enemy) {
                    grid[aidx].value.hp -= ATTACK_POWER;
                    if (grid[aidx].value.hp <= 0) {
                        if (grid[aidx].value.v == 'G') goblin_count--;
                        else elf_count--;
                        grid[aidx].value.v = '.';

                        for (size_t j = 0; j < arrlen(entities); j++) {
                            if (entities[j].x == apos.x && entities[j].y == apos.y) {
                                arrdeli(entities, j);
                                if (j < i) i--;
                                break;
                            }
                        }
                    }
                    break;
                }
            }
        }
        round++;
    }

    print_grid(grid, width);
    for (size_t i = 0; i < arrlen(entities); i++) {
        remaining_hp += bhget(grid, entities[i]).hp;
    }

    int result = (int)round * remaining_hp;
    printf("Rounds: %zu, HP: %d, Result: %d\n", round, remaining_hp, result);
    arena_destroy(&arena);
    return result;
}

int main(int argc, char **argv)
{
    FILE *file;
    const char *filename = (argc > 1) ? argv[1] : "example.txt";

    file = fopen(filename, "r");
    if (!file) {
        printf("Error: Could not open '%s'\n", filename);
        return 1;
    }

    int result = solve_part1(file);
    fclose(file);

    printf("Part 1: %d\n", result);
    return 0;
}
