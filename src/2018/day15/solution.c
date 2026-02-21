/* Advent of Code 2018 - Day 15: Beverage Bandits
 * Keep this file C89 compatible (GNU89 allows // comments).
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

#define ATTACK_POWER 3
#define HIT_POINTS 200

typedef struct Vec2
{
    int x;
    int y;
} Vec2;

typedef struct UnitTemplate
{
    Vec2 pos;
    char kind;
} UnitTemplate;

typedef struct ParsedInput
{
    int width;
    int height;
    char *base_tiles; /* '.' or '#' */
    UnitTemplate *templates;
} ParsedInput;

typedef struct Unit
{
    Vec2 pos;
    int hp;
    int attack;
    char kind;
    int alive;
    int id;
} Unit;

typedef struct SimulationResult
{
    int completed_rounds;
    int total_hp;
    int elves_alive;
    int goblins_alive;
    int elf_died;
} SimulationResult;

typedef struct BFSNode
{
    Vec2 pos;
    int dist;
} BFSNode;

static const Vec2 reading_dirs[4] = {{0, -1}, {-1, 0}, {1, 0}, {0, 1}}; /* up, left, right, down */

static int solve_part1(FILE *file);
static int solve_part2(FILE *file);
static void print_solution(int part1_result, int part2_result, double time_ms);

static int parse_input(FILE *file, ParsedInput *out, Arena *arena);
static SimulationResult run_simulation(const ParsedInput *input, int elf_attack, int stop_on_elf_death,
                                       FILE *trace_file, Arena *arena);
static int bfs_next_step(const char *tiles, int width, int height, const int *occupancy, const Unit *units, Vec2 start,
                         char enemy_kind, Vec2 *dest, Arena *arena);
static int select_attack_target(const int *occupancy, const Unit *units, int width, int height, Vec2 pos,
                                char enemy_kind);
static int in_bounds(int x, int y, int width, int height);
static int xy_to_index(int x, int y, int width);
static void dump_trace(FILE *trace, const char *label, int round, const char *tiles, const int *occupancy,
                       const Unit *units, int width, int height);
static int tracing_enabled(void);
static int debug_moves_enabled(void);
static int trace_round_limit(void);

static Unit *g_sort_units = NULL;

static int order_compar(const void *a, const void *b)
{
    const int ia = *(const int *)a;
    const int ib = *(const int *)b;
    const Unit *ua = g_sort_units + ia;
    const Unit *ub = g_sort_units + ib;
    if (ua->pos.y != ub->pos.y)
    {
        return ua->pos.y - ub->pos.y;
    }
    return ua->pos.x - ub->pos.x;
}

static int xy_to_index(int x, int y, int width)
{
    return y * width + x;
}

static int in_bounds(int x, int y, int width, int height)
{
    return x >= 0 && x < width && y >= 0 && y < height;
}

static int parse_input(FILE *file, ParsedInput *out, Arena *arena)
{
    char *line = NULL;
    size_t linecap = 0;
    ssize_t linelen;
    int width = -1;
    int height = 0;
    char *base_tiles = NULL;
    UnitTemplate *templates = NULL;

    arrinit(base_tiles, arena);
    arrinit(templates, arena);

    while ((linelen = getline(&line, &linecap, file)) != -1)
    {
        size_t len = (size_t)linelen;
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r'))
        {
            len--;
        }
        if (len == 0)
        {
            continue;
        }
        if (width == -1)
        {
            width = (int)len;
        }
        if ((int)len != width)
        {
            fprintf(stderr, "Invalid line width at y=%d\n", height);
            free(line);
            return 0;
        }
        {
            size_t x;
            for (x = 0; x < len; x++)
            {
                char c = line[x];
                char base = (c == '#') ? '#' : '.';
                Vec2 pos;
                pos.x = (int)x;
                pos.y = height;
                arrpush(base_tiles, base);
                if (c == 'E' || c == 'G')
                {
                    UnitTemplate temp;
                    temp.pos = pos;
                    temp.kind = c;
                    arrpush(templates, temp);
                }
            }
        }
        height++;
    }

    free(line);

    if (width <= 0 || height <= 0)
    {
        fprintf(stderr, "Empty or invalid grid\n");
        return 0;
    }

    out->width = width;
    out->height = height;
    out->base_tiles = base_tiles;
    out->templates = templates;
    return 1;
}

static int tracing_enabled(void)
{
    const char *env = getenv("DAY15_TRACE");
    if (!env)
    {
        return 0;
    }
    return env[0] != '\0';
}

static int debug_moves_enabled(void)
{
    const char *env = getenv("DAY15_DEBUG_MOVES");
    if (!env)
    {
        return 0;
    }
    return env[0] != '\0';
}

static int trace_round_limit(void)
{
    const char *env = getenv("DAY15_TRACE_LIMIT");
    if (!env || env[0] == '\0')
    {
        return -1;
    }
    return atoi(env);
}

static void dump_trace(FILE *trace, const char *label, int round, const char *tiles, const int *occupancy,
                       const Unit *units, int width, int height)
{
    int y;
    if (!trace)
    {
        return;
    }
    if (label)
    {
        fprintf(trace, "%s\n", label);
    }
    else if (round == 0)
    {
        fprintf(trace, "Initially:\n");
    }
    else
    {
        fprintf(trace, "After %d rounds:\n", round);
    }
    for (y = 0; y < height; y++)
    {
        int x;
        int first = 1;
        for (x = 0; x < width; x++)
        {
            int idx = xy_to_index(x, y, width);
            int occ = occupancy[idx];
            char ch = tiles[idx];
            if (occ >= 0 && units[occ].alive)
            {
                ch = units[occ].kind;
            }
            fputc(ch, trace);
        }
        fputs("   ", trace);
        for (x = 0; x < width; x++)
        {
            int idx = xy_to_index(x, y, width);
            int occ = occupancy[idx];
            if (occ >= 0 && units[occ].alive)
            {
                if (!first)
                {
                    fputs(", ", trace);
                }
                fprintf(trace, "%c(%d)", units[occ].kind, units[occ].hp);
                first = 0;
            }
        }
        fputc('\n', trace);
    }
    fputc('\n', trace);
    fflush(trace);
}

static int select_attack_target(const int *occupancy, const Unit *units, int width, int height, Vec2 pos,
                                char enemy_kind)
{
    int d;
    int best = -1;
    for (d = 0; d < 4; d++)
    {
        int nx = pos.x + reading_dirs[d].x;
        int ny = pos.y + reading_dirs[d].y;
        if (!in_bounds(nx, ny, width, height))
        {
            continue;
        }
        {
            int idx = xy_to_index(nx, ny, width);
            int occ = occupancy[idx];
            if (occ >= 0 && units[occ].alive && units[occ].kind == enemy_kind)
            {
                if (best == -1)
                {
                    best = occ;
                }
                else if (units[occ].hp < units[best].hp)
                {
                    best = occ;
                }
                else if (units[occ].hp == units[best].hp)
                {
                    if (units[occ].pos.y < units[best].pos.y)
                    {
                        best = occ;
                    }
                    else if (units[occ].pos.y == units[best].pos.y && units[occ].pos.x < units[best].pos.x)
                    {
                        best = occ;
                    }
                }
            }
        }
    }
    return best;
}

static int bfs_next_step(const char *tiles, int width, int height, const int *occupancy, const Unit *units, Vec2 start,
                         char enemy_kind, Vec2 *dest, Arena *arena)
{
    Arena scratch = arena_scratch_create(arena, mega_byte * 4);
    BFSNode *queue = NULL;
    int *dist = NULL;
    int *first_dir = NULL;
    int total = width * height;
    int best_dist = -1;
    int best_dir = -1;
    Vec2 best_pos;
    int dir_idx;

    arrinit(queue, &scratch);
    dist = (int *)arena_malloc(&scratch, (long)total * (long)sizeof(int), (long)sizeof(int));
    first_dir = (int *)arena_malloc(&scratch, (long)total * (long)sizeof(int), (long)sizeof(int));
    if (!dist || !first_dir)
    {
        arena_scratch_destroy(arena, scratch);
        return -1;
    }
    {
        int i;
        for (i = 0; i < total; i++)
        {
            dist[i] = -1;
            first_dir[i] = -1;
        }
    }

    {
        BFSNode start_node;
        int start_index = xy_to_index(start.x, start.y, width);
        start_node.pos = start;
        start_node.dist = 0;
        renq(queue, start_node);
        dist[start_index] = 0;
        first_dir[start_index] = -1;
    }

    rinit(queue, &scratch);
    if (!queue)
    {
        arena_scratch_destroy(arena, scratch);
        return -1;
    }
    rsetcap(queue, total);

    while (!rempty(queue))
    {
        BFSNode node = rdeq(queue);
        int parent_index = xy_to_index(node.pos.x, node.pos.y, width);
        for (dir_idx = 0; dir_idx < 4; dir_idx++)
        {
            int nx = node.pos.x + reading_dirs[dir_idx].x;
            int ny = node.pos.y + reading_dirs[dir_idx].y;
            int nindex;
            BFSNode next;
            int step_dir;
            if (!in_bounds(nx, ny, width, height))
            {
                continue;
            }
            nindex = xy_to_index(nx, ny, width);
            if (tiles[nindex] != '.')
            {
                continue;
            }
            if (occupancy[nindex] != -1)
            {
                continue;
            }
            if (dist[nindex] != -1)
            {
                continue;
            }
            next.pos.x = nx;
            next.pos.y = ny;
            next.dist = node.dist + 1;
            dist[nindex] = next.dist;
            step_dir = (node.dist == 0) ? dir_idx : first_dir[parent_index];
            first_dir[nindex] = step_dir;
            renq(queue, next);
        }
    }

    {
        size_t u;
        for (u = 0; u < arrlen(units); u++)
        {
            if (!units[u].alive || units[u].kind != enemy_kind)
            {
                continue;
            }
            for (dir_idx = 0; dir_idx < 4; dir_idx++)
            {
                int nx = units[u].pos.x + reading_dirs[dir_idx].x;
                int ny = units[u].pos.y + reading_dirs[dir_idx].y;
                int nindex;
                Vec2 candidate;
                if (!in_bounds(nx, ny, width, height))
                {
                    continue;
                }
                nindex = xy_to_index(nx, ny, width);
                if (tiles[nindex] != '.')
                {
                    continue;
                }
                if (occupancy[nindex] != -1)
                {
                    continue;
                }
                if (dist[nindex] == -1)
                {
                    continue;
                }
                candidate.x = nx;
                candidate.y = ny;
                if (best_dist == -1 || dist[nindex] < best_dist ||
                    (dist[nindex] == best_dist &&
                     (candidate.y < best_pos.y || (candidate.y == best_pos.y && candidate.x < best_pos.x))) ||
                    (dist[nindex] == best_dist && candidate.y == best_pos.y && candidate.x == best_pos.x &&
                     first_dir[nindex] < best_dir))
                {
                    best_dist = dist[nindex];
                    best_pos = candidate;
                    best_dir = first_dir[nindex];
                }
            }
        }
    }

    if (best_dist == -1 || best_dir == -1)
    {
        if (debug_moves_enabled())
        {
            int start_index = xy_to_index(start.x, start.y, width);
            int unit_idx = occupancy[start_index];
            char kind = '?';
            if (unit_idx >= 0)
            {
                kind = units[unit_idx].kind;
            }
            fprintf(stderr, "No reachable targets for %c at (%d,%d)\n", kind, start.x, start.y);
        }
        arena_scratch_destroy(arena, scratch);
        return -1;
    }

    if (dest)
    {
        *dest = best_pos;
    }

    arena_scratch_destroy(arena, scratch);
    return best_dir;
}

static SimulationResult run_simulation(const ParsedInput *input, int elf_attack, int stop_on_elf_death,
                                       FILE *trace_file, Arena *arena)
{
    SimulationResult result;
    Arena scratch;
    char *tiles = NULL;
    int *occupancy = NULL;
    Unit *units = NULL;
    int *order = NULL;
    size_t i;
    int total_tiles = input->width * input->height;
    int rounds = 0;
    int combat_over = 0;
    int elves_alive = 0;
    int goblins_alive = 0;

    memset(&result, 0, sizeof(result));

    scratch = arena_scratch_create(arena, mega_byte * 16);

    tiles = (char *)arena_malloc(&scratch, (long)total_tiles, 1);
    occupancy = (int *)arena_malloc(&scratch, (long)total_tiles * (long)sizeof(int), (long)sizeof(int));
    if (!tiles || !occupancy)
    {
        fprintf(stderr, "Allocation failure\n");
        arena_scratch_destroy(arena, scratch);
        return result;
    }
    memcpy(tiles, input->base_tiles, (size_t)total_tiles);
    for (i = 0; i < (size_t)total_tiles; i++)
    {
        occupancy[i] = -1;
    }

    arrinit(units, &scratch);
    arrinit(order, &scratch);
    for (i = 0; i < arrlen(input->templates); i++)
    {
        UnitTemplate t = input->templates[i];
        Unit unit;
        unit.pos = t.pos;
        unit.hp = HIT_POINTS;
        unit.attack = (t.kind == 'E') ? elf_attack : ATTACK_POWER;
        unit.kind = t.kind;
        unit.alive = 1;
        unit.id = (int)i;
        arrpush(units, unit);
        occupancy[xy_to_index(t.pos.x, t.pos.y, input->width)] = (int)i;
        if (t.kind == 'E')
        {
            elves_alive++;
        }
        else
        {
            goblins_alive++;
        }
    }

    dump_trace(trace_file, "Initially:", 0, tiles, occupancy, units, input->width, input->height);

    while (!combat_over)
    {
        size_t turn;

        if (elves_alive == 0 || goblins_alive == 0)
        {
            combat_over = 1;
            break;
        }

        if (order)
        {
            arrclear(order);
        }
        for (i = 0; i < arrlen(units); i++)
        {
            if (units[i].alive)
            {
                arrpush(order, (int)i);
            }
        }

        g_sort_units = units;
        qsort(order, arrlen(order), sizeof(int), order_compar);

        for (turn = 0; turn < arrlen(order); turn++)
        {
            int idx_unit = order[turn];
            Unit *unit = units + idx_unit;
            char enemy_kind;
            int target_idx;

            if (!unit->alive)
            {
                continue;
            }

            enemy_kind = (unit->kind == 'E') ? 'G' : 'E';
            if ((enemy_kind == 'G' && goblins_alive == 0) || (enemy_kind == 'E' && elves_alive == 0))
            {
                combat_over = 1;
                break;
            }

            target_idx = select_attack_target(occupancy, units, input->width, input->height, unit->pos, enemy_kind);
            if (target_idx == -1)
            {
                int dir = bfs_next_step(tiles, input->width, input->height, occupancy, units, unit->pos, enemy_kind,
                                        NULL, arena);
                if (dir >= 0)
                {
                    int from_index = xy_to_index(unit->pos.x, unit->pos.y, input->width);
                    Vec2 step;
                    step.x = unit->pos.x + reading_dirs[dir].x;
                    step.y = unit->pos.y + reading_dirs[dir].y;
                    occupancy[from_index] = -1;
                    unit->pos = step;
                    occupancy[xy_to_index(step.x, step.y, input->width)] = idx_unit;
                    target_idx =
                        select_attack_target(occupancy, units, input->width, input->height, unit->pos, enemy_kind);
                }
            }

            if (target_idx >= 0)
            {
                Unit *target = units + target_idx;
                target->hp -= unit->attack;
                if (target->hp <= 0)
                {
                    int target_index = xy_to_index(target->pos.x, target->pos.y, input->width);
                    target->alive = 0;
                    occupancy[target_index] = -1;
                    if (target->kind == 'E')
                    {
                        elves_alive--;
                    }
                    else
                    {
                        goblins_alive--;
                    }
                    if (stop_on_elf_death && target->kind == 'E')
                    {
                        result.elf_died = 1;
                        arena_scratch_destroy(arena, scratch);
                        return result;
                    }
                }
            }
        }

        if (combat_over)
        {
            break;
        }

        rounds++;
        dump_trace(trace_file, NULL, rounds, tiles, occupancy, units, input->width, input->height);
        if (trace_file)
        {
            int limit = trace_round_limit();
            if (limit >= 0 && rounds >= limit)
            {
                break;
            }
        }
    }

    result.completed_rounds = rounds;
    result.elves_alive = elves_alive;
    result.goblins_alive = goblins_alive;

    {
        int sum = 0;
        for (i = 0; i < arrlen(units); i++)
        {
            if (units[i].alive)
            {
                sum += units[i].hp;
            }
        }
        result.total_hp = sum;
    }

    if (trace_file)
    {
        fprintf(trace_file, "Outcome: %d rounds * %d hp = %d\n\n", result.completed_rounds, result.total_hp,
                result.completed_rounds * result.total_hp);
        fflush(trace_file);
    }

    arena_scratch_destroy(arena, scratch);
    return result;
}

static int solve_part1(FILE *file)
{
    Arena arena = arena_create(mega_byte * 32);
    ParsedInput input;
    SimulationResult sim;
    FILE *trace_file = NULL;
    int result = -1;

    memset(&input, 0, sizeof(input));

    if (!parse_input(file, &input, &arena))
    {
        arena_destroy(&arena);
        return -1;
    }

    if (tracing_enabled())
    {
        trace_file = fopen("day15_trace.txt", "w");
        if (!trace_file)
        {
            fprintf(stderr, "Warning: could not open trace file\n");
        }
    }

    sim = run_simulation(&input, ATTACK_POWER, 0, trace_file, &arena);
    if (trace_file)
    {
        fclose(trace_file);
    }

    if (sim.total_hp >= 0)
    {
        result = sim.completed_rounds * sim.total_hp;
    }

    arena_destroy(&arena);
    return result;
}

static int solve_part2(FILE *file)
{
    Arena arena = arena_create(mega_byte * 64);
    ParsedInput input;
    int attack;
    int result = -1;

    memset(&input, 0, sizeof(input));

    if (!parse_input(file, &input, &arena))
    {
        arena_destroy(&arena);
        return -1;
    }

    for (attack = ATTACK_POWER + 1; attack < 200; attack++)
    {
        SimulationResult sim = run_simulation(&input, attack, 1, NULL, &arena);
        if (!sim.elf_died)
        {
            result = sim.completed_rounds * sim.total_hp;
            break;
        }
    }

    arena_destroy(&arena);
    return result;
}

static void print_solution(int part1_result, int part2_result, double time_ms)
{
    printf("=== day_15 Results ===\n");
    printf("Part 1: %d\n", part1_result);
    printf("Part 2: %d\n", part2_result);
    printf("Time: %.3f ms\n", time_ms);
    printf("===================\n");
}

int main(int argc, char **argv)
{
    const char *filename;
    FILE *file;
    struct timeval start, end;
    double time_spent;
    int part1_result, part2_result;

    if (argc > 1)
    {
        filename = argv[1];
    }
    else
    {
        filename = "/Users/alfonso.alvarez/github/ponchoalv/aocc/src/2018/day15/example.txt";
    }

    file = fopen(filename, "r");
    if (!file)
    {
        printf("Error: Could not open file '%s'\n", filename);
        return 1;
    }

    gettimeofday(&start, NULL);
    part1_result = solve_part1(file);
    rewind(file);
    part2_result = solve_part2(file);
    gettimeofday(&end, NULL);

    fclose(file);

    time_spent = (end.tv_sec - start.tv_sec) * 1000.0;
    time_spent += (end.tv_usec - start.tv_usec) / 1000.0;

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
