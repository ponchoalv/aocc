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

typedef enum
{
    DIR_UP = 0,
    DIR_DOWN,
    DIR_LEFT,
    DIR_RIGHT,
    DIR_COUNT
} Direction;

typedef struct
{
    int x;
    int y;
} Vec2;

typedef struct
{
    Vec2 pos;
    char type;
    uint8_t connections[DIR_COUNT];
} Component;

typedef struct
{
    Vec2 key;
    Component value;
} ComponentMap;

typedef struct
{
    char *data;
    Vec2 size;
} Grid;

typedef struct
{
    size_t part1;
    size_t part2;
} Result;

const Vec2 DIRS[DIR_COUNT] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}}; // UP/DOWN/LEFT/RIGHT

static char get_component_from_connections(uint8_t *connections)
{
    if (connections[DIR_UP] && connections[DIR_DOWN] && connections[DIR_RIGHT] != 1 && connections[DIR_LEFT] != 1)
    {
        return '|';
    }
    else if (connections[DIR_RIGHT] && connections[DIR_DOWN] && connections[DIR_UP] != 1 && connections[DIR_LEFT] != 1)
    {
        return 'F';
    }
    else if (connections[DIR_UP] && connections[DIR_LEFT] && connections[DIR_RIGHT] != 1 && connections[DIR_DOWN] != 1)
    {
        return 'J';
    }
    else if (connections[DIR_RIGHT] && connections[DIR_LEFT] && connections[DIR_UP] != 1 && connections[DIR_DOWN] != 1)
    {
        return '-';
    }
    else if (connections[DIR_UP] && connections[DIR_RIGHT] && connections[DIR_DOWN] != 1 && connections[DIR_LEFT] != 1)
    {
        return 'L';
    } else if (connections[DIR_DOWN] && connections[DIR_LEFT] && connections[DIR_UP] != 1 && connections[DIR_RIGHT] != 1)
    {
        return '7';
    }
    return '.';
}

static char get_new_type(Grid *grid, Component *comp, uint8_t connect_empty)
{
    int i = 0;
    for (i = 0; i < DIR_COUNT; ++i)
    {
        Vec2 adj = {0};
        // int connection_count = 0;
        adj.x = comp->pos.x + DIRS[i].x;
        adj.y = comp->pos.y + DIRS[i].y;
        if (adj.x >= grid->size.x || adj.x < 0 || adj.y >= grid->size.y || adj.y < 0)
            continue;
        switch (i)
        {
        case DIR_UP: {
            char upwards = grid->data[adj.y * grid->size.x + adj.x];
            if (upwards == '|' || upwards == 'F' ||  upwards == '7' || (upwards == '.' && connect_empty))
            {
                comp->connections[i] = 1;
                // connection_count++;
            }
            break;
        }
        case DIR_DOWN: {
            char down = grid->data[adj.y * grid->size.x + adj.x];
            if (down == '|' || down == 'J' || down == 'L' || (down == '.' && connect_empty))
            {
                comp->connections[i] = 1;
                // connection_count++;
            }
            break;
        }
        case DIR_LEFT: {
            char left = grid->data[adj.y * grid->size.x + adj.x];
            if (left == 'L' || left == '-' || left == 'F' || (left == '.' && connect_empty))
            {
                comp->connections[i] = 1;
                // connection_count++;
            }
            break;
        }
        case DIR_RIGHT: {
            char right = grid->data[adj.y * grid->size.x + adj.x];
            if (right == 'J' || right == '-' || right == '7' || (right == '.' && connect_empty))
            {
                comp->connections[i] = 1;
                // connection_count++;
            }
            break;
        }
        }
    }
    return get_component_from_connections(comp->connections);
}

static int is_component(Grid *grid, Component *comp)
{
    // char c = grid.data[comp->pos.y * grid->size.x + comp->pos.x];
    switch (comp->type)
    {
    case '#':
        return 1;
        break;
    case 'F':
        comp->connections[DIR_RIGHT] = 1;
        comp->connections[DIR_DOWN] = 1;
        return 1;
        break;
    case 'J':
        comp->connections[DIR_UP] = 1;
        comp->connections[DIR_LEFT] = 1;
        return 1;
        break;
    case '|':
        comp->connections[DIR_UP] = 1;
        comp->connections[DIR_DOWN] = 1;
        return 1;
        break;
    case '-':
        comp->connections[DIR_LEFT] = 1;
        comp->connections[DIR_RIGHT] = 1;
        return 1;
        break;
    case 'L':
        comp->connections[DIR_UP] = 1;
        comp->connections[DIR_RIGHT] = 1;
        return 1;
        break;
    case '7':
        comp->connections[DIR_DOWN] = 1;
        comp->connections[DIR_LEFT] = 1;
        return 1;
        break;
    case '.': {
        char type = get_new_type(grid, comp, 0);
        type = type == '.' ? get_new_type(grid, comp, 1) : type;
        if (type != '.')
        {
            comp->type = type;
            grid->data[comp->pos.y * grid->size.x + comp->pos.x] = type;
            return 1;
        }
        return 0;
    }
    default:
        return 0;
    }
}

static void recover_damaged_components(Grid *grid, ComponentMap **components)
{
    size_t prev = 0;
    do
    {
        int x = 0;
        int y = 0;
        prev = mlen(*components);
        for (y = 0; y < grid->size.y; ++y)
        {
            for (x = 0; x < grid->size.x; ++x)
            {
                Component comp = {0};
                comp.type = grid->data[y * grid->size.x + x];
                comp.pos.x = x;
                comp.pos.y = y;
                if (is_component(grid, &comp))
                {
                    bhput(*components, comp.pos, comp);
                }
            }
        }
    } while (prev < mlen(*components));
}

static size_t get_base_ms(char c) {
    switch(c) {
        case '|':  return 2LU;
        case '-':  return 3LU;
        case 'F':  return 5LU;
        case '7':  return 7LU;
        case 'L':  return 11LU;
        case 'J':  return 13LU;
    }
    return 0;
}

static size_t sum_pcb_microseconds(ComponentMap *components) {
    size_t result = 0;
    size_t idx;
    ComponentMap comp = {0};

    arrforeach(idx, comp, components) {
        size_t position_factor = 1 + comp.value.pos.y + comp.value.pos.x * 1000;
        size_t base = get_base_ms(comp.value.type);
        result += base * position_factor;
    }
    return result;
}

/* Function prototypes */
static Result solve(FILE *file);

/* Part 1 implementation */
static Result solve(FILE *file)
{
    PchArena arena = {0};
    Result result = {0};
    Grid grid = {0};
    char line[256];
    ComponentMap *components = NULL;

    arrinit(grid.data, &arena);
    bhinit(components, &arena);
    /* TODO: Implement part 1 solution here
     * Example: reading line by line
     * while (fgets(line, sizeof(line), file)) {
     *     // Process each line
     *     // Use sscanf to parse structured data: sscanf(line, "%d %d", &a, &b);
     * }
     *
     * Example: reading integers directly
     * int value;
     * while (fscanf(file, "%d", &value) == 1) {
     *     // Process each integer
     * }
     */

    /* Remove this placeholder code and implement your solution */
    while (fgets(line, sizeof(line), file))
    {
        int len = strlen(line) - 1;
        printf("%s", line);
        if (grid.size.x == 0)
            grid.size.x = len;
        grid.size.y++;
        arrpushn(grid.data, line, len);
    }

    {
        size_t idx;
        char c;
        printf("grid width %d, and height %d\n", grid.size.x, grid.size.y);
        
        recover_damaged_components(&grid, &components);
        result.part1 = sum_pcb_microseconds(components);

        arrforeach(idx, c, grid.data)
        {
            if (idx && (idx % grid.size.x == 0))
                puts("");
            printf("%c", c);
        }
        puts("");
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
