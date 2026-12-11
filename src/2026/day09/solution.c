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

typedef enum
{
    PUEDE_VERTICAL = 1 << 0,   /* | */
    PUEDE_HORIZONTAL = 1 << 1, /* - */
    PUEDE_F = 1 << 2,
    PUEDE_7 = 1 << 3,
    PUEDE_L = 1 << 4,
    PUEDE_J = 1 << 5,
    PUEDE_TODAS = (1 << 6) - 1
} Posibilidades;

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
    uint8_t *posibilidades;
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
    }
    else if (connections[DIR_DOWN] && connections[DIR_LEFT] && connections[DIR_UP] != 1 && connections[DIR_RIGHT] != 1)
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
        adj.x = comp->pos.x + DIRS[i].x;
        adj.y = comp->pos.y + DIRS[i].y;
        if (adj.x >= grid->size.x || adj.x < 0 || adj.y >= grid->size.y || adj.y < 0)
            continue;
        switch (i)
        {
        case DIR_UP: {
            char upwards = grid->data[adj.y * grid->size.x + adj.x];
            if (upwards == '|' || upwards == 'F' || upwards == '7' || (upwards == '.' && connect_empty))
            {
                comp->connections[i] = 1;
            }
            break;
        }
        case DIR_DOWN: {
            char down = grid->data[adj.y * grid->size.x + adj.x];
            if (down == '|' || down == 'J' || down == 'L' || (down == '.' && connect_empty))
            {
                comp->connections[i] = 1;
            }
            break;
        }
        case DIR_LEFT: {
            char left = grid->data[adj.y * grid->size.x + adj.x];
            if (left == 'L' || left == '-' || left == 'F' || (left == '.' && connect_empty))
            {
                comp->connections[i] = 1;
            }
            break;
        }
        case DIR_RIGHT: {
            char right = grid->data[adj.y * grid->size.x + adj.x];
            if (right == 'J' || right == '-' || right == '7' || (right == '.' && connect_empty))
            {
                comp->connections[i] = 1;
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

static size_t get_base_ms(char c)
{
    switch (c)
    {
    case '|':
        return 2LU;
    case '-':
        return 3LU;
    case 'F':
        return 5LU;
    case '7':
        return 7LU;
    case 'L':
        return 11LU;
    case 'J':
        return 13LU;
    }
    return 0;
}

static size_t sum_pcb_microseconds(ComponentMap *components)
{
    size_t result = 0;
    size_t idx;
    ComponentMap comp = {0};

    arrforeach(idx, comp, components)
    {
        size_t position_factor = 1 + comp.value.pos.y + comp.value.pos.x * 1000;
        size_t base = get_base_ms(comp.value.type);
        result += base * position_factor;
    }
    return result;
}

static void set_posibilidades(Grid *grid)
{
    size_t idx;
    char c;

    arrclear(grid->posibilidades);
    arrforeach(idx, c, grid->data)
    {
        uint8_t posibles;
        switch (c)
        {
        case '|':
            posibles = PUEDE_VERTICAL;
            break;
        case '-':
            posibles = PUEDE_HORIZONTAL;
            break;
        case 'F':
            posibles = PUEDE_F;
            break;
        case '7':
            posibles = PUEDE_7;
            break;
        case 'L':
            posibles = PUEDE_L;
            break;
        case 'J':
            posibles = PUEDE_J;
            break;
        case '.':
            posibles = PUEDE_TODAS;
            break;
        default:
            posibles = 0;
            break; /* # */
        }
        arrpush(grid->posibilidades, posibles);
    }
}

static char posibilidad_to_char(uint8_t posibles) {
    switch(posibles) {
    case 0:
        return '#';;
    case PUEDE_VERTICAL:
        return '|';
    case PUEDE_HORIZONTAL:
        return '-';
    case PUEDE_F:
        return 'F';
    case PUEDE_7:
        return '7';
    case PUEDE_L:
        return 'L';
    case PUEDE_J:
        return 'J';
    default:
        return '.';
    }
    return '.';
}


static void imprimir_posibilidades(const Grid *grid)
{
    int x, y;
    for (y = 0; y < grid->size.y; ++y)
    {
        for (x = 0; x < grid->size.x; ++x)
        {
            size_t idx = (size_t)y * grid->size.x + x;
            uint8_t opciones = grid->posibilidades[idx];
            uint8_t bits;
            int cantidad = 0;

            for (bits = opciones; bits != 0; bits >>= 1)
                cantidad += bits & 1;

            if (grid->data[idx] == '#')
                putchar('#');
            else if (cantidad == 1)
                putchar(posibilidad_to_char(opciones));
            else if (cantidad == 2 || cantidad == 3)
                putchar('0' + cantidad);
            else
                putchar('.');
        }
        putchar('\n');
    }
}

static const uint8_t conectan[DIR_COUNT] = {
    PUEDE_VERTICAL | PUEDE_L | PUEDE_J,    // up
    PUEDE_VERTICAL | PUEDE_F | PUEDE_7,    // down
    PUEDE_HORIZONTAL | PUEDE_J | PUEDE_7, // left
    PUEDE_HORIZONTAL | PUEDE_F | PUEDE_L  // right
};
static const Direction opuesta[DIR_COUNT] = {DIR_DOWN, DIR_UP, DIR_RIGHT, DIR_LEFT};

static uint8_t filtrar_casilla(const Grid *grid, int x, int y, uint8_t posibles)
{
    int dir;

    for (dir = 0; dir < DIR_COUNT; ++dir)
    {
        int nx = x + DIRS[dir].x;
        int ny = y + DIRS[dir].y;
        int vecino_conecta = 0;
        int vecino_no_conecta = 1; // A wall or the edge never connects.

        if (nx >= 0 && nx < grid->size.x && ny >= 0 && ny < grid->size.y)
        {
            size_t vecino = (size_t)ny * grid->size.x + nx;
            if (grid->data[vecino] != '#')
            {
                uint8_t opciones = grid->posibilidades[vecino];
                vecino_conecta = (opciones & conectan[opuesta[dir]]) != 0;
                vecino_no_conecta = (opciones & ~conectan[opuesta[dir]]) != 0;
            }
        }

        if (!vecino_conecta)
            posibles &= ~conectan[dir];
        if (!vecino_no_conecta)
            posibles &= conectan[dir];
    }
    return posibles;
}

static int filtrar_posibilidades(Grid *grid)
{
    int cambio;
    do
    {
        size_t idx;
        char c;
        cambio = 0;
        arrforeach(idx, c, grid->data)
        {
            uint8_t antes, despues;
            if (c == '#')
                continue;
            antes = grid->posibilidades[idx];
            despues = filtrar_casilla(grid, idx % grid->size.x, idx / grid->size.x, antes);
            if (!despues)
                return 0; /* Contradiction. */
            if (despues != antes)
            {
                grid->posibilidades[idx] = despues;
                // grid->data[idx] = posibilidad_to_char(despues);
                cambio = 1;
            }
        }
    } while (cambio);
    return 1;
}

static int es_un_solo_bucle(const Grid *grid)
{
    size_t idx, inicio = 0, total = 0;
    size_t actual, visitadas;
    Direction entrada = DIR_COUNT; /* No incoming edge on the first step. */

    for (idx = 0; idx < arrlen(grid->data); ++idx)
    {
        uint8_t forma;
        if (grid->data[idx] == '#')
            continue;
        forma = grid->posibilidades[idx];
        if (!forma || (forma & ~PUEDE_TODAS) || (forma & (forma - 1)))
            return 0;
        if (total == 0)
            inicio = idx;
        ++total;
    }

    actual = inicio;
    for (visitadas = 1; visitadas <= total; ++visitadas)
    {
        uint8_t forma = grid->posibilidades[actual];
        int x = (int)(actual % grid->size.x);
        int y = (int)(actual / grid->size.x);
        size_t siguiente;
        Direction salida;

        for (salida = DIR_UP; salida < DIR_COUNT; ++salida)
            if (salida != entrada && (forma & conectan[salida]))
                break;
        if (salida == DIR_COUNT)
            return 0;

        x += DIRS[salida].x;
        y += DIRS[salida].y;
        if (x < 0 || x >= grid->size.x || y < 0 || y >= grid->size.y)
            return 0;

        siguiente = (size_t)y * grid->size.x + x;
        entrada = opuesta[salida];
        if (grid->data[siguiente] == '#' ||
            !(grid->posibilidades[siguiente] & conectan[entrada]))
            return 0;
        if (siguiente == inicio)
            return visitadas == total;
        actual = siguiente;
    }
    return 0;
}

static int elegir_casilla_con_mas_de_una_opcion(const Grid *grid)
{
    size_t idx = 0;
    uint8_t p = 0;
    arrforeach(idx, p, grid->posibilidades)
    {
        uint8_t bits;
        int cantidad = 0;
        for(bits = p; bits != 0; bits >>= 1)
            cantidad += bits & 1;

        if(cantidad > 1) return (int)idx;
    }

    return -1;
}

typedef struct
{
    size_t *cola;
    uint8_t *visitadas;
    uint8_t **guardados;
    size_t inicio, total;
} Recorrido;

static int pistas_aun_conectables(const Grid *grid, Recorrido *recorrido)
{
    size_t alcanzadas = 0;
    size_t ancho = (size_t)grid->size.x;

    memset(recorrido->visitadas, 0, arrlen(grid->posibilidades));
    rclear(recorrido->cola);
    renq(recorrido->cola, recorrido->inicio);
    recorrido->visitadas[recorrido->inicio] = 1;
    while (!rempty(recorrido->cola))
    {
        size_t actual = rdeq(recorrido->cola);
        int x = (int)(actual % ancho);
        int y = (int)(actual / ancho);
        uint8_t opciones = grid->posibilidades[actual];
        Direction dir;

        ++alcanzadas;
        for (dir = DIR_UP; dir < DIR_COUNT; ++dir)
        {
            int nx = x + DIRS[dir].x, ny = y + DIRS[dir].y;
            size_t vecino;
            if (!(opciones & conectan[dir]) ||
                nx < 0 || nx >= grid->size.x || ny < 0 || ny >= grid->size.y)
                continue;
            vecino = (size_t)ny * ancho + nx;
            if (recorrido->visitadas[vecino] ||
                !(grid->posibilidades[vecino] & conectan[opuesta[dir]]))
                continue;
            recorrido->visitadas[vecino] = 1;
            renq(recorrido->cola, vecino);
        }
    }
    return alcanzadas == recorrido->total;
}

static int buscar_circuito_recursivo(Grid *grid, Recorrido *recorrido,
                                    PchArena *arena, size_t nivel)
{
    int idx = elegir_casilla_con_mas_de_una_opcion(grid);
    uint8_t opciones, bit;
    uint8_t *guardado;
    size_t bytes;

    if (idx == -1)
        return es_un_solo_bucle(grid);
    /* Even the graph of all possible edges must stay connected. */
    if (!pistas_aun_conectables(grid, recorrido))
        return 0;

    opciones = grid->posibilidades[idx];
    bytes = arrlen(grid->posibilidades) * sizeof(*guardado);
    /* Reuse one snapshot per depth across sibling branches. */
    if (nivel == arrlen(recorrido->guardados))
    {
        guardado = pch_arena_alloc(arena, bytes);
        arrpush(recorrido->guardados, guardado);
    }
    guardado = recorrido->guardados[nivel];
    memcpy(guardado, grid->posibilidades, bytes);

    for (bit = 1; bit <= PUEDE_J; bit <<= 1)
    {
        if (!(opciones & bit))
            continue;

        grid->posibilidades[idx] = bit;
        if (filtrar_posibilidades(grid) &&
            buscar_circuito_recursivo(grid, recorrido, arena, nivel + 1))
            return 1;
        /* Restore every cell the filter may have changed. */
        memcpy(grid->posibilidades, guardado, bytes);
    }

    return 0;
}

static int buscar_circuito_cerrado(Grid *grid, PchArena *arena)
{
    Recorrido recorrido = {0};
    size_t idx, cantidad = arrlen(grid->data);
    int encontrado;

    for (idx = 0; idx < cantidad; ++idx)
    {
        if (grid->data[idx] == '#')
            continue;
        if (recorrido.total == 0)
            recorrido.inicio = idx;
        ++recorrido.total;
    }
    if (recorrido.total == 0)
        return 0;

    recorrido.visitadas = pch_arena_alloc(arena, cantidad * sizeof(*recorrido.visitadas));
    rinit(recorrido.cola, arena);
    arrinit(recorrido.guardados, arena);
    encontrado = buscar_circuito_recursivo(grid, &recorrido, arena, 0);
    return encontrado;
}

static size_t sum_circuito_microseconds(const Grid *grid)
{
    size_t idx, total = 0;
    size_t ancho = (size_t)grid->size.x;
    uint8_t forma;

    arrforeach(idx, forma, grid->posibilidades)
    {
        size_t x = idx % ancho, y = idx / ancho;
        total += get_base_ms(posibilidad_to_char(forma)) * (1 + y + x * 1000);
    }
    return total;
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
    arrinit(grid.posibilidades, &arena);
    bhinit(components, &arena);

    /* Remove this placeholder code and implement your solution */
    while (fgets(line, sizeof(line), file))
    {
        int len = strlen(line) - 1;
        // printf("%s", line);
        if (grid.size.x == 0)
            grid.size.x = len;
        grid.size.y++;
        arrpushn(grid.data, line, len);
    }

    printf("grid width %d, and height %d\n", grid.size.x, grid.size.y);

    recover_damaged_components(&grid, &components);
    result.part1 = sum_pcb_microseconds(components);

    set_posibilidades(&grid);
    filtrar_posibilidades(&grid);
    buscar_circuito_cerrado(&grid, &arena);
    result.part2 = sum_circuito_microseconds(&grid);

    // imprimir_posibilidades(&grid);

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
