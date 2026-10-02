/* Advent of Code 2018 - Day 15: Beverage Bandits
 * A round takes a snapshot of the turn order. Each living unit then:
 *   1. Checks whether any enemies remain.
 *   2. Moves one square if no enemy is beside it.
 *   3. Attacks the adjacent enemy with the fewest hit points.
 * The outcome is completed rounds * remaining hit points.
 */

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>

#define PCH_DS_IMPLEMENTATION
#include "pch_ds.h"

#define STARTING_HIT_POINTS 200
#define NORMAL_ATTACK_POWER 3

typedef struct
{
    int x;
    int y;
} Position;

typedef struct
{
    Position position;
    char faction; /* 'E' for Elf, 'G' for Goblin. */
    int hit_points; /* A unit is dead when this is zero or less. */
    int attack_power;
} Unit;

typedef struct
{
    int width;
    int height;
    char *tiles; /* The cave itself: walls '#' and open squares '.'. */
    Unit *starting_units;
} Cave;

typedef struct
{
    const Cave *cave;
    Unit *units;
    int *unit_at_square; /* Unit index, or -1 for an unoccupied square. */
    int *turn_order;
    int living_elves;
    int living_goblins;
    int elf_died;
    /* Reused when finding paths; each square enters the queue at most once. */
    int *distances;
    Position *search_queue;
} Battle;

typedef struct
{
    int completed_rounds;
    int remaining_hit_points;
    int elf_died;
    int elves_won;
} CombatResult;

/* Adjacent squares in reading order: up, left, right, down. */
static const Position adjacent_directions[] = {{0, -1}, {-1, 0}, {1, 0}, {0, 1}};

static Position adjacent_square(Position position, int direction)
{
    position.x += adjacent_directions[direction].x;
    position.y += adjacent_directions[direction].y;
    return position;
}

static int square_index(const Cave *cave, Position position)
{
    return position.y * cave->width + position.x;
}

static int inside_cave(const Cave *cave, Position position)
{
    return position.x >= 0 && position.x < cave->width &&
           position.y >= 0 && position.y < cave->height;
}

static int earlier_in_reading_order(Position first, Position second)
{
    return first.y < second.y || (first.y == second.y && first.x < second.x);
}

static int is_open_square(const Battle *battle, Position position)
{
    int square;
    if (!inside_cave(battle->cave, position))
        return 0;
    square = square_index(battle->cave, position);
    return battle->cave->tiles[square] == '.' && battle->unit_at_square[square] == -1;
}

static void free_cave(Cave *cave)
{
    arrfree(cave->tiles);
    arrfree(cave->starting_units);
}

static int read_cave(FILE *file, Cave *cave)
{
    char *line = NULL;
    size_t line_capacity = 0;
    ssize_t line_length;
    memset(cave, 0, sizeof(*cave));

    while ((line_length = getline(&line, &line_capacity, file)) != -1)
    {
        size_t length = (size_t)line_length;
        size_t x;
        while (length > 0 && (line[length - 1] == '\n' || line[length - 1] == '\r'))
            length--;
        if (length == 0)
            continue;
        if (length > INT_MAX)
            goto invalid_cave;
        if (cave->width == 0)
            cave->width = (int)length;
        if ((int)length != cave->width || cave->height >= INT_MAX / cave->width)
            goto invalid_cave;

        for (x = 0; x < length; x++)
        {
            char tile = line[x];
            if (tile != '#' && tile != '.' && tile != 'E' && tile != 'G')
                goto invalid_cave;
            arrpush(cave->tiles, tile == '#' ? '#' : '.');
            if (tile == 'E' || tile == 'G')
            {
                Unit unit;
                unit.position.x = (int)x;
                unit.position.y = cave->height;
                unit.faction = tile;
                unit.hit_points = STARTING_HIT_POINTS;
                unit.attack_power = NORMAL_ATTACK_POWER;
                arrpush(cave->starting_units, unit);
            }
        }
        cave->height++;
    }
    if (cave->height == 0 || ferror(file))
        goto invalid_cave;
    free(line);
    return 1;

invalid_cave:
    fprintf(stderr, "Invalid cave: expected a rectangular map using #, ., E and G\n");
    free(line);
    free_cave(cave);
    return 0;
}

static void free_battle(Battle *battle)
{
    arrfree(battle->units);
    free(battle->unit_at_square);
    free(battle->turn_order);
    free(battle->distances);
    free(battle->search_queue);
}

static int start_battle(const Cave *cave, int elf_attack_power, Battle *battle)
{
    int square_count = cave->width * cave->height;
    size_t unit_index;
    int square;
    memset(battle, 0, sizeof(*battle));
    battle->cave = cave;
    battle->unit_at_square = malloc((size_t)square_count * sizeof(int));
    battle->turn_order = malloc((arrlen(cave->starting_units) + 1) * sizeof(int));
    battle->distances = malloc((size_t)square_count * sizeof(int));
    battle->search_queue = malloc((size_t)square_count * sizeof(Position));
    if (!battle->unit_at_square || !battle->turn_order || !battle->distances || !battle->search_queue)
    {
        fprintf(stderr, "Could not allocate battle state\n");
        free_battle(battle);
        return 0;
    }
    for (square = 0; square < square_count; square++)
        battle->unit_at_square[square] = -1;
    for (unit_index = 0; unit_index < arrlen(cave->starting_units); unit_index++)
    {
        Unit unit = cave->starting_units[unit_index];
        if (unit.faction == 'E')
        {
            unit.attack_power = elf_attack_power;
            battle->living_elves++;
        }
        else
            battle->living_goblins++;
        arrpush(battle->units, unit);
        battle->unit_at_square[square_index(cave, unit.position)] = (int)unit_index;
    }
    return 1;
}

/* Breadth-first search: visit squares in layers of distance from the origin. */
static void find_distances(Battle *battle, Position origin, int maximum_distance)
{
    int square;
    int queue_front = 0, queue_end = 0;
    for (square = 0; square < battle->cave->width * battle->cave->height; square++)
        battle->distances[square] = -1;
    battle->distances[square_index(battle->cave, origin)] = 0;
    battle->search_queue[queue_end++] = origin;

    while (queue_front < queue_end)
    {
        Position current = battle->search_queue[queue_front++];
        int distance = battle->distances[square_index(battle->cave, current)];
        int direction;
        if (distance >= maximum_distance)
            continue;
        for (direction = 0; direction < 4; direction++)
        {
            Position next = adjacent_square(current, direction);
            if (!is_open_square(battle, next))
                continue;
            square = square_index(battle->cave, next);
            if (battle->distances[square] != -1)
                continue;
            battle->distances[square] = distance + 1;
            battle->search_queue[queue_end++] = next;
        }
    }
}

static int choose_attack_target(const Battle *battle, const Unit *attacker)
{
    int target = -1;
    int direction;
    for (direction = 0; direction < 4; direction++)
    {
        Position position = adjacent_square(attacker->position, direction);
        int enemy;
        if (!inside_cave(battle->cave, position))
            continue;
        enemy = battle->unit_at_square[square_index(battle->cave, position)];
        if (enemy == -1 || battle->units[enemy].faction == attacker->faction)
            continue;
        /* Equal hit points keep the first enemy found in reading order. */
        if (target == -1 || battle->units[enemy].hit_points < battle->units[target].hit_points)
            target = enemy;
    }
    return target;
}

static int move_toward_enemy(Battle *battle, int unit_index)
{
    Unit *unit = &battle->units[unit_index];
    Position destination = {-1, -1};
    int shortest_distance = -1;
    size_t enemy_index;
    int direction;

    /* First choose the nearest reachable square beside any enemy.
     * Equal distances are resolved by the destination's reading order. */
    find_distances(battle, unit->position, INT_MAX);
    for (enemy_index = 0; enemy_index < arrlen(battle->units); enemy_index++)
    {
        Unit *enemy = &battle->units[enemy_index];
        if (enemy->hit_points <= 0 || enemy->faction == unit->faction)
            continue;
        for (direction = 0; direction < 4; direction++)
        {
            Position candidate = adjacent_square(enemy->position, direction);
            int distance;
            if (!is_open_square(battle, candidate))
                continue;
            distance = battle->distances[square_index(battle->cave, candidate)];
            if (distance == -1)
                continue;
            if (shortest_distance == -1 || distance < shortest_distance ||
                (distance == shortest_distance && earlier_in_reading_order(candidate, destination)))
            {
                destination = candidate;
                shortest_distance = distance;
            }
        }
    }
    if (shortest_distance == -1)
    {
        const char *debug = getenv("DAY15_DEBUG_MOVES");
        if (debug && debug[0])
            fprintf(stderr, "No reachable targets for %c at (%d,%d)\n",
                    unit->faction, unit->position.x, unit->position.y);
        return 0;
    }

    /* Then measure from that destination and take the first adjacent square
     * in reading order that is one step closer. */
    find_distances(battle, destination, shortest_distance - 1);
    for (direction = 0; direction < 4; direction++)
    {
        Position step = adjacent_square(unit->position, direction);
        if (is_open_square(battle, step) &&
            battle->distances[square_index(battle->cave, step)] == shortest_distance - 1)
        {
            battle->unit_at_square[square_index(battle->cave, unit->position)] = -1;
            unit->position = step;
            battle->unit_at_square[square_index(battle->cave, step)] = unit_index;
            return 1;
        }
    }
    return 0;
}

/* Return whether this turn moved or attacked. */
static int take_turn(Battle *battle, int unit_index)
{
    Unit *attacker = &battle->units[unit_index];
    int target_index = choose_attack_target(battle, attacker);
    int moved = 0;
    Unit *target;
    if (target_index == -1)
    {
        moved = move_toward_enemy(battle, unit_index);
        target_index = choose_attack_target(battle, attacker);
    }
    if (target_index == -1)
        return moved;

    target = &battle->units[target_index];
    target->hit_points -= attacker->attack_power;
    if (target->hit_points <= 0)
    {
        battle->unit_at_square[square_index(battle->cave, target->position)] = -1;
        if (target->faction == 'E')
        {
            battle->living_elves--;
            battle->elf_died = 1;
        }
        else
            battle->living_goblins--;
    }
    return 1;
}

static void print_battle(FILE *trace, const Battle *battle, int completed_rounds)
{
    int x, y;
    if (!trace)
        return;
    if (completed_rounds == 0)
        fprintf(trace, "Initially:\n");
    else
        fprintf(trace, "After %d rounds:\n", completed_rounds);
    for (y = 0; y < battle->cave->height; y++)
    {
        int first_unit = 1;
        for (x = 0; x < battle->cave->width; x++)
        {
            int square = y * battle->cave->width + x;
            int unit = battle->unit_at_square[square];
            fputc(unit == -1 ? battle->cave->tiles[square] : battle->units[unit].faction, trace);
        }
        fputs("   ", trace);
        for (x = 0; x < battle->cave->width; x++)
        {
            int unit = battle->unit_at_square[y * battle->cave->width + x];
            if (unit == -1)
                continue;
            if (!first_unit)
                fputs(", ", trace);
            fprintf(trace, "%c(%d)", battle->units[unit].faction, battle->units[unit].hit_points);
            first_unit = 0;
        }
        fputc('\n', trace);
    }
    fputc('\n', trace);
}

static CombatResult run_combat(const Cave *cave, int elf_attack_power, int stop_on_elf_death, FILE *trace)
{
    Battle battle;
    CombatResult result = {0, 0, 0, 0};
    const char *limit = getenv("DAY15_TRACE_LIMIT");
    int trace_limit = limit && limit[0] ? atoi(limit) : -1;
    size_t unit_index;
    if (!start_battle(cave, elf_attack_power, &battle))
    {
        result.completed_rounds = -1;
        return result;
    }
    print_battle(trace, &battle, 0);

    while (battle.living_elves > 0 && battle.living_goblins > 0)
    {
        int square, turn;
        int turn_count = 0;
        int round_completed = 1;
        int any_action = 0;
        /* Snapshot living units by scanning the cave in reading order.
         * Moving during the round must not change whose turn comes next. */
        for (square = 0; square < cave->width * cave->height; square++)
            if (battle.unit_at_square[square] != -1)
                battle.turn_order[turn_count++] = battle.unit_at_square[square];

        for (turn = 0; turn < turn_count; turn++)
        {
            int current_unit = battle.turn_order[turn];
            if (battle.units[current_unit].hit_points <= 0)
                continue; /* It died before its turn. */
            if (battle.living_elves == 0 || battle.living_goblins == 0)
            {
                round_completed = 0;
                break;
            }
            if (take_turn(&battle, current_unit))
                any_action = 1;
            if (stop_on_elf_death && battle.elf_died)
            {
                round_completed = 0;
                break;
            }
        }
        if (!round_completed)
            break;
        result.completed_rounds++;
        if (trace_limit < 0 || result.completed_rounds <= trace_limit)
            print_battle(trace, &battle, result.completed_rounds);
        if (!any_action)
        {
            result.completed_rounds = -1; /* Disconnected factions cannot finish combat. */
            break;
        }
    }
    for (unit_index = 0; unit_index < arrlen(battle.units); unit_index++)
        if (battle.units[unit_index].hit_points > 0)
            result.remaining_hit_points += battle.units[unit_index].hit_points;
    result.elf_died = battle.elf_died;
    result.elves_won = battle.living_elves > 0 && battle.living_goblins == 0;
    if (trace)
        fprintf(trace, "Outcome: %d rounds * %d hp = %d\n\n", result.completed_rounds,
                result.remaining_hit_points, result.completed_rounds * result.remaining_hit_points);
    free_battle(&battle);
    return result;
}

static int solve_part1(const Cave *cave, FILE *trace)
{
    CombatResult combat = run_combat(cave, NORMAL_ATTACK_POWER, 0, trace);
    if (combat.completed_rounds < 0)
        return -1;
    return combat.completed_rounds * combat.remaining_hit_points;
}

static int solve_part2(const Cave *cave)
{
    int elf_attack_power;
    /* Try each power in order. An Elf death lets us abandon that attempt.
     * At 200, every Goblin dies in one hit; higher powers behave the same. */
    for (elf_attack_power = NORMAL_ATTACK_POWER + 1; elf_attack_power <= STARTING_HIT_POINTS; elf_attack_power++)
    {
        CombatResult combat = run_combat(cave, elf_attack_power, 1, NULL);
        if (combat.completed_rounds < 0)
            return -1;
        if (combat.elves_won && !combat.elf_died)
            return combat.completed_rounds * combat.remaining_hit_points;
    }
    return -1;
}

int main(int argc, char **argv)
{
    const char *filename = argc > 1 ? argv[1] : "input.txt";
    const char *trace_enabled = getenv("DAY15_TRACE");
    FILE *file = fopen(filename, "r");
    FILE *trace = NULL;
    Cave cave;
    struct timeval start, end;
    double time_spent;
    int part1_result, part2_result;
    if (!file)
    {
        fprintf(stderr, "Error: Could not open file '%s'\n", filename);
        return 1;
    }
    gettimeofday(&start, NULL);
    if (!read_cave(file, &cave))
    {
        fclose(file);
        return 1;
    }
    fclose(file);
    if (trace_enabled && trace_enabled[0])
    {
        trace = fopen("day15_trace.txt", "w");
        if (!trace)
            fprintf(stderr, "Warning: could not open trace file\n");
    }
    part1_result = solve_part1(&cave, trace);
    if (trace)
        fclose(trace);
    part2_result = solve_part2(&cave);
    free_cave(&cave);
    gettimeofday(&end, NULL);
    if (part1_result < 0 || part2_result < 0)
    {
        fprintf(stderr, "Error: Combat could not finish\n");
        return 1;
    }
    time_spent = (end.tv_sec - start.tv_sec) * 1000.0 + (end.tv_usec - start.tv_usec) / 1000.0;
    printf("=== day_15 Results ===\n");
    printf("Part 1: %d\nPart 2: %d\nTime: %.3f ms\n", part1_result, part2_result, time_spent);
    printf("===================\n");
    return 0;
}
