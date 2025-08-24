#ifndef AOC_H_
#define AOC_H_
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/errno.h>
#include <assert.h>
#include <stddef.h>
#define ARENA_IMPLEMENTATION
#include "arena.h"
#define MAX_INPUT_FAILED 50
#define all_directions ((AOC_Vec2[]){{-1, 0}, {1, 0}, {0, -1}, {0, 1}})

typedef struct
{
  size_t c;
  size_t r;
  size_t count;
  size_t capacity;
  char *items;
} AOC_Grid;

typedef struct
{
  size_t r;
  size_t c;
} AOC_Vec2;

typedef struct
{
  int dr;
  int dc;
} AOC_Direction;


typedef struct
{
  size_t count;
  size_t capacity;
  size_t *items;
} AOC_Path_leghts;

/* Function pointer type for custom neighbor finding */
typedef size_t (*aoc_get_neighbours_fn)(const AOC_Grid *grid, AOC_Vec2 pos, const char *wall, const AOC_Vec2 *directions, const size_t dir_count, AOC_Vec2 *neighbours, void *user_data);

/* Context structure for pathfinding configuration */
typedef struct
{
  aoc_get_neighbours_fn get_neighbours; /* Custom neighbor function */
  const char *wall_chars;               /* Characters considered as walls */
  const AOC_Vec2 *directions;           /* Available movement directions */
  size_t direction_count;               /* Number of directions */
  void *user_data;                      /* User-defined data for neighbor function */
} AOC_PathfindConfig;

typedef struct AOC_QueueNode AOC_QueueNode;
typedef struct AOC_Queue AOC_Queue;

struct AOC_QueueNode
{
  char tile;
  AOC_Vec2 pos;
  AOC_QueueNode *next;
};

struct AOC_Queue
{
  AOC_QueueNode *head;
  AOC_QueueNode *tail;
  size_t size;
};

/* AOC GRID FUNCTIONS */
AOC_Grid aoc_grid_create(size_t r, size_t c, char elem);
int aoc_parse_grid_from_input(AOC_Grid *grid, const char *input, Arena *arena);
bool aoc_grid_append(AOC_Grid *grid, const char elem, Arena *arena);
char aoc_grid_set(AOC_Grid *grid, size_t r, size_t c, char chr);
void aoc_grid_destroy(AOC_Grid *grid);
bool aoc_grid_get_at(const AOC_Grid *grid, const size_t r, const size_t c, char *out);
void aoc_grid_print(const AOC_Grid *grid);
bool aoc_grid_find(const AOC_Grid *grid, char chr, AOC_Vec2 *out);
bool aoc_grid_find_at_row(const AOC_Grid *grid, size_t r, const char chr, AOC_Vec2 *out);

/* Generic pathfinding function */
size_t aoc_grid_paths_find(AOC_Grid *grid, AOC_Vec2 start, AOC_Vec2 end, const AOC_PathfindConfig *config, AOC_Path_leghts *out, Arena *arena);

/* Built-in neighbor functions */
size_t aoc_get_neighbours_basic(const AOC_Grid *grid, AOC_Vec2 pos, const char *wall, const AOC_Vec2 *directions, const size_t dir_count, AOC_Vec2 *neighbours, void *user_data);

/* AOC QUEUE FUNCTIONS */
void aoc_queue_init(AOC_Queue *queue);
AOC_QueueNode *aoc_queue_pop(AOC_Queue *queue);
AOC_QueueNode *aoc_queue_peek(const AOC_Queue *queue);
size_t aoc_queue_size(const AOC_Queue *queue);
bool aoc_queue_is_empty(const AOC_Queue *queue);
void aoc_queue_push(AOC_Queue *queue, AOC_QueueNode *node);

/* memory management */
static const long mega_byte = 1 << 20;
#define alignof(type) __alignof__(type)
#define malloc(A, P, N) arena_malloc(A, N, sizeof(*(P)), alignof(typeof(*(P))))
/* #define calloc(A, P, N) arena_calloc(A, N, sizeof(*(P)), alignof(typeof(*(P)))) */
#define realloc(A, P, N) arena_realloc(A, P, N, sizeof(*(P)), alignof(typeof(*(P))))
#define memdup(A, P, N) arena_memdup(A, P, N, sizeof(*(P)), alignof(typeof(*(P))))
#define strdup(A, S) memdup(A, S, strlen(S) + 1)
#define strapp(A, S1, S2) strcat(realloc(A, S1, strlen(S1) + strlen(S2) + 1), S2)

/* Dynamic Array Implementation took it from https://github.com/tsoding/nob.h */
#ifndef AOC_DA_INIT_CAP
#define AOC_DA_INIT_CAP 256
#endif

#define aoc_da_reserve(da, expected_capacity, arena)                          \
  do {                                                                        \
    if ((expected_capacity) > (da)->capacity) {                               \
      if ((da)->capacity == 0) {                                              \
        (da)->capacity = AOC_DA_INIT_CAP;                                     \
      }                                                                       \
      while ((expected_capacity) > (da)->capacity) {                          \
        (da)->capacity *= 2;                                                  \
      }                                                                       \
      (da)->items =                                                           \
          realloc(arena, (da)->items, (da)->capacity * sizeof(*(da)->items)); \
      assert((da)->items != NULL && "No more ram for you");                   \
    }                                                                         \
  } while (0)


/* Append an item to a dynamic array */
#define aoc_da_append(da, item, arena)                                        \
  do {                                                                        \
    aoc_da_reserve((da), (da)->count + 1, arena);                             \
    (da)->items[(da)->count++] = (item);                                      \
  } while (0)

#define aoc_da_free(da) free((da).items)

/* Append several items to a dynamic array */
#define aoc_da_append_many(da, new_items, new_items_count, arena)             \
  do {                                                                        \
    aoc_da_reserve((da), (da)->count + (new_items_count), arena);             \
    memcpy((da)->items + (da)->count, (new_items),                            \
           (new_items_count) * sizeof(*(da)->items));                         \
    (da)->count += (new_items_count);                                         \
  } while (0)

#define aoc_da_resize(da, new_size, arena)                                    \
  do {                                                                        \
    aoc_da_reserve((da), new_size, arena);                                    \
    (da)->count = (new_size);                                                 \
  } while (0)

#define aoc_da_last(da)                                                       \
  (da)->items[(assert((da)->count > 0), (da)->count - 1)]

#define aoc_da_remove_unordered(da, i)                                        \
  do {                                                                        \
    size_t j = (i);                                                           \
    assert(j < (da)->count);                                                  \
    (da)->items[j] = (da)->items[--(da)->count];                              \
  } while (0)

/* Foreach over Dynamic Arrays. Example: */
/* ```c */
/* typedef struct { */
/*     int *items; */
/*     size_t count; */
/*     size_t capacity; */
/* } Numbers; */

/* Numbers xs = {0}; */

/* aoc_da_append(&xs, 69); */
/* aoc_da_append(&xs, 420); */
/* aoc_da_append(&xs, 1337); */

/* aoc_da_foreach(int, x, &xs) { */
/*     // `x` here is a pointer to the current element. You can get its index by */
/*     taking a difference */
/*     // between `x` and the start of the array which is `x.items`. */
/*     size_t index = x - xs.items; */
/*     printf("%zu: %d", index, *x); */
/* } */
/* ``` */
#define aoc_da_foreach(Type, it, da)                                   \
  for (Type *it = (da)->items; it < (da)->items + (da)->count; ++it)

#endif /* AOC_H_ */

#ifdef AOC_IMPLEMENTATION
AOC_Grid aoc_grid_create(size_t r, size_t c, char elem) 
{
  AOC_Grid grid;
  grid.r = r;
  grid.c = c;
  grid.count = 0;
  grid.items = calloc(r * c, sizeof(elem));
  memset(grid.items, elem, r * c);
  return grid;
}

int aoc_parse_grid_from_input(AOC_Grid *grid, const char *input, Arena *arena)
{
  int result = 0;

  FILE *fd = fopen(input, "r");
  if (!fd)
  {
    char msg[MAX_INPUT_FAILED] = "failed to open input file ";
    strncat(msg, input, MAX_INPUT_FAILED - strlen(msg) - 1);
    perror(msg);
    result = errno;
    goto clean;
  }

  char current;
  size_t char_count = 0;
  while ((current = fgetc(fd)) != EOF)
  {
    if (current != '\n')
    {
      aoc_grid_append(grid, current, arena);
      char_count++;
    }
    else
    {
      grid->r++;
      grid->c = char_count;
      char_count = 0;
    }
  }

clean:
  if (fd)
  {
    fclose(fd);
  }
  return result;
}

bool aoc_grid_append(AOC_Grid *grid, const char elem, Arena *arena)
{
  if (grid->count >= grid->capacity)
  {
    size_t new_capacity = grid->capacity ? grid->capacity * 2 : AOC_DA_INIT_CAP;
    
    char *tmp = realloc(arena, grid->items, new_capacity);
    if (!tmp)
    {
      printf("ERROR: Grid allocation failed! arena=%p, items=%p, new_capacity=%zu\n",
             (void*)arena, (void*)grid->items, new_capacity);
      return false;
    }
    grid->items = tmp;
    grid->capacity = new_capacity;
  }
  
  grid->items[grid->count] = elem;
  grid->count++;
  return true;
}

char aoc_grid_set(AOC_Grid *grid, size_t r, size_t c, char chr) {
  if (grid->r <= r || grid->c <= c)
  {
    return 0;
  }
  char old = grid->items[(r * grid->c) + c];
  grid->items[(r * grid->c) + c] = chr;
  return old;
}

void aoc_grid_destroy(AOC_Grid *grid) { 
  /* Arena memory is freed when arena is destroyed, no individual free needed */
  (void)grid;
}

bool aoc_grid_get_at(const AOC_Grid *grid, const size_t r, const size_t c, char *out)
{
  if (grid->r <= r || grid->c <= c)
  {
#ifndef NDEBUG
    printf("[DEBUG] r:%zu c:%zu one of both of them is/are invalid.\n", r, c);
#endif
    return false;
  }

  *out = grid->items[(r * grid->c) + c];
  return true;
}

void aoc_grid_print(const AOC_Grid *grid)
{
  size_t r = 0;
  size_t c = 0;
  char found;
  for (r = 0; r < grid->r; r++)
  {
    for (c = 0; c < grid->c; c++)
    {
      if (aoc_grid_get_at(grid, r, c, &found))
      {
        putchar(found);
      }
    }
    putchar('\n');
  }
}

bool aoc_grid_find(const AOC_Grid *grid, const char chr, AOC_Vec2 *out)
{
  size_t r = 0;
  for (r = 0; r < grid->r; r++)
  {
    if (aoc_grid_find_at_row(grid, r, chr, out))
    {
      return true;
    }
  }
  return false;
}

bool aoc_grid_find_at_row(const AOC_Grid *grid, size_t r, const char chr, AOC_Vec2 *out)
{
  size_t c = 0;
  for (c = 0; c < grid->c; c++)
  {
    if (grid->items[(r * grid->c) + c] == chr)
    {
      *out = (AOC_Vec2){r, c};
      return true;
    }
  }
  return false;
}

/* Basic neighbor function - no special logic, just checks walls */
size_t aoc_get_neighbours_basic(const AOC_Grid *grid, AOC_Vec2 pos, const char *wall, const AOC_Vec2 *directions, const size_t dir_count, AOC_Vec2 *neighbours, void *user_data)
{
  (void)user_data; /* Unused parameter */
  if (!grid || !neighbours)
    return 0;
  size_t n = 0;
  char cell;

  for (size_t i = 0; i < dir_count; i++)
  {
    int new_r = (int)pos.r + (int)directions[i].r;
    int new_c = (int)pos.c + (int)directions[i].c;
    
    if (new_r < 0 || new_r >= (int)grid->r || new_c < 0 || new_c >= (int)grid->c)
      continue;
      
    AOC_Vec2 new_pos = {(size_t)new_r, (size_t)new_c};
    
    if (aoc_grid_get_at(grid, new_pos.r, new_pos.c, &cell) && (strchr(wall, cell) == NULL))
    {
      if (n >= dir_count)
      {
        fprintf(stderr, "Error: Too many neighbours found.\n");
        return 0;
      }
      neighbours[n++] = new_pos;
    }
  }

  return n;
}

/* Helper function for DFS to find all paths with configurable neighbor logic */
static void aoc_dfs_all_paths(AOC_Grid *grid, AOC_Vec2 current, AOC_Vec2 end, size_t path_len, AOC_Path_leghts *all_paths, size_t *path_count, const AOC_PathfindConfig *config, Arena *arena)
{
  /* Check if we reached the destination */
  if (current.r == end.r && current.c == end.c)
  {

    #ifdef NDEBUG
    /* Convert path to simple string with length info */
    size_t str_len = 100; /* Simple format: "Length: X, Path: ..." */
    char *path_str = malloc(arena, path_str, 100);
    if (path_str)
    {
      snprintf(path_str, str_len, "Length: %zu steps", path_len);
      printf("Found path: %s\n", path_str);
      aoc_grid_print(grid);
    }
    #endif
    aoc_da_append(all_paths, path_len, arena);

    return;
  }
  
  /* Mark current position as visited in the grid to prevent cycles */
  char original = aoc_grid_set(grid, current.r, current.c, 'O');
  
  /* Get valid neighbors using the configured neighbor function */
  AOC_Vec2 neighbors[4];
  size_t neighbor_count = config->get_neighbours(grid, current, config->wall_chars, config->directions, config->direction_count, neighbors, config->user_data);
  
  /* Recursively explore each neighbor */
  for (size_t i = 0; i < neighbor_count; i++)
  {
    aoc_dfs_all_paths(grid, neighbors[i], end, path_len + 1, all_paths, path_count, config, arena);
  }
  
  /* Backtrack: restore original character (this allows other paths to use this cell) */
  aoc_grid_set(grid, current.r, current.c, original);
}

size_t aoc_grid_paths_find(AOC_Grid *grid, AOC_Vec2 start, AOC_Vec2 end, const AOC_PathfindConfig *config, AOC_Path_leghts *out, Arena *arena)
{
  if (!grid || !out || !config)
  {
    return 0;
  }
  
  /* Initialize output array */
  size_t path_count = 0;
  
  /* Find all paths using DFS */
  aoc_dfs_all_paths(grid, start, end, 0, out, &path_count, config, arena);
  
  return path_count;
}

// void aoc_queue_init(AOC_Queue *queue)
// {
//   queue->head = NULL;
//   queue->tail = NULL;
//   queue->size = 0;
// }

// AOC_QueueNode *aoc_queue_peek(const AOC_Queue *queue)
// {
//   if (queue->head == NULL)
//   {
//     return NULL;
//   }
//   return queue->head;
// }

// AOC_QueueNode *aoc_queue_pop(AOC_Queue *queue)
// {
//   if (queue->head == NULL)
//   {
//     return NULL;
//   }

//   AOC_QueueNode *node = queue->head;
//   queue->head = queue->head->next;
//   if (queue->head == NULL)
//   {
//     queue->tail = NULL;
//   }
//   queue->size--;
//   return node;
// }

// size_t aoc_queue_size(const AOC_Queue *queue)
// {
//   return queue->size;
// }

// bool aoc_queue_is_empty(const AOC_Queue *queue)
// {
//   return queue->size == 0;
// }

// void aoc_queue_push(AOC_Queue *queue, AOC_QueueNode *node)
// {
//   if (queue->tail)
//   {
//     queue->tail->next = node;
//   }
//   else
//   {
//     queue->head = node;
//   }
//   queue->tail = node;
//   queue->size++;
// }

#endif /* AOC_IMPLEMENTATION */
