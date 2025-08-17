#ifndef AOC_H_
#define AOC_H_
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/errno.h>
#define MAX_INPUT_FAILED 50
#define all_directions ((AOC_Vec2[]){{-1, 0}, {1, 0}, {0, -1}, {0, 1}})

typedef struct
{
  size_t c;
  size_t r;
  size_t size;
  char *data;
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
int aoc_parse_grid_from_input(AOC_Grid *grid, const char *input);
bool aoc_grid_append(AOC_Grid *grid, const char elem);
char aoc_grid_set(AOC_Grid *grid, size_t r, size_t c, char chr);
void aoc_grid_destroy(AOC_Grid *grid);
bool aoc_grid_get_at(const AOC_Grid *grid, const size_t r, const size_t c, char *out);
void aoc_grid_print(const AOC_Grid *grid);
bool aoc_grid_find(const AOC_Grid *grid, char chr, AOC_Vec2 *out);
bool aoc_grid_find_at_row(const AOC_Grid *grid, size_t r, const char chr, AOC_Vec2 *out);

/* Generic pathfinding function */
size_t aoc_grid_paths_find(AOC_Grid *grid, AOC_Vec2 start, AOC_Vec2 end, const AOC_PathfindConfig *config, char ***out);

/* Built-in neighbor functions */
size_t aoc_get_neighbours_basic(const AOC_Grid *grid, AOC_Vec2 pos, const char *wall, const AOC_Vec2 *directions, const size_t dir_count, AOC_Vec2 *neighbours, void *user_data);
size_t aoc_get_neighbours_with_slopes(const AOC_Grid *grid, AOC_Vec2 pos, const char *wall, const AOC_Vec2 *directions, const size_t dir_count, AOC_Vec2 *neighbours, void *user_data);

/* Helper functions for slope logic */
bool aoc_can_move_on_slope(char tile, AOC_Direction move_dir);

/* AOC QUEUE FUNCTIONS */
void aoc_queue_init(AOC_Queue *queue);
AOC_QueueNode *aoc_queue_pop(AOC_Queue *queue);
AOC_QueueNode *aoc_queue_peek(const AOC_Queue *queue);
size_t aoc_queue_size(const AOC_Queue *queue);
bool aoc_queue_is_empty(const AOC_Queue *queue);
void aoc_queue_push(AOC_Queue *queue, AOC_QueueNode *node);

#endif /* AOC_H_ */

#ifdef AOC_IMPLEMENTATION
AOC_Grid aoc_grid_create(size_t r, size_t c, char elem) 
{
  AOC_Grid grid;
  grid.r = r;
  grid.c = c;
  grid.size = 0;
  grid.data = calloc(r * c, sizeof(elem));
  memset(grid.data, elem, r * c);
  return grid;
}

int aoc_parse_grid_from_input(AOC_Grid *grid, const char *input)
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
      aoc_grid_append(grid, current);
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

bool aoc_grid_append(AOC_Grid *grid, const char elem)
{
  void *tmp = realloc(grid->data, (grid->size + 1) * sizeof(elem));
  if (!tmp)
    return false;
  grid->data = tmp;
  grid->data[grid->size] = elem;
  grid->size++;
  return true;
}

char aoc_grid_set(AOC_Grid *grid, size_t r, size_t c, char chr)
{
  if (grid->r <= r || grid->c <= c)
  {
    return 0;
  }
  char old = grid->data[(r * grid->c) + c];
  grid->data[(r * grid->c) + c] = chr;
  return old;
}

void aoc_grid_destroy(AOC_Grid *grid) { free(grid->data); }

bool aoc_grid_get_at(const AOC_Grid *grid, const size_t r, const size_t c, char *out)
{
  if (grid->r <= r || grid->c <= c)
  {
#ifdef DEBUG
    printf("[DEBUG] r:%zu c:%zu one of both of them is/are invalid.\n", r, c);
#endif
    return false;
  }

  *out = grid->data[(r * grid->c) + c];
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
    if (grid->data[(r * grid->c) + c] == chr)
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

/* Helper function to check if movement direction is allowed on a slope */
bool aoc_can_move_on_slope(char tile, AOC_Direction move_dir)
{
  switch (tile)
  {
    case '>': return move_dir.dr == 0 && move_dir.dc == 1;  /* Right only */
    case '<': return move_dir.dr == 0 && move_dir.dc == -1; /* Left only */
    case '^': return move_dir.dr == -1 && move_dir.dc == 0; /* Up only */
    case 'v': return move_dir.dr == 1 && move_dir.dc == 0;  /* Down only */
    case '.': return true; /* Free movement on open ground */
    case '#': return false; /* Walls block movement */
    default: return true; /* Allow movement on other tiles */
  }
}

/* Slope-aware neighbor function */
size_t aoc_get_neighbours_with_slopes(const AOC_Grid *grid, AOC_Vec2 pos, const char *wall, const AOC_Vec2 *directions, const size_t dir_count, AOC_Vec2 *neighbours, void *user_data)
{
  (void)user_data; /* Unused parameter */
  if (!grid || !neighbours)
    return 0;
  size_t n = 0;
  char cell;
  size_t i = 0;
  for (i = 0; i < dir_count; i++)
  {
    /* Calculate new position */
    int new_r = (int)pos.r + (int)directions[i].r;
    int new_c = (int)pos.c + (int)directions[i].c;
    
    /* Check bounds */
    if (new_r < 0 || new_r >= (int)grid->r || new_c < 0 || new_c >= (int)grid->c)
      continue;
      
    AOC_Vec2 new_pos = {(size_t)new_r, (size_t)new_c};
    
    if (aoc_grid_get_at(grid, new_pos.r, new_pos.c, &cell) && (strchr(wall, cell) == NULL))
    {
      /* Check if movement direction is allowed on the target tile */
      AOC_Direction move_dir = {(int)directions[i].r, (int)directions[i].c};
      if (aoc_can_move_on_slope(cell, move_dir))
      {
        if (n >= dir_count)
        {
          fprintf(stderr, "Error: Too many neighbours found.\n");
          return 0;
        }
        neighbours[n++] = new_pos;
      }
    }
  }

  return n;
}

/* Helper function for DFS to find all paths with configurable neighbor logic */
void aoc_dfs_all_paths(AOC_Grid *grid, AOC_Vec2 current, AOC_Vec2 end, AOC_Vec2 *current_path, size_t path_len, char ***all_paths, size_t *path_count, size_t *capacity, const AOC_PathfindConfig *config)
{
  /* Add current position to path */
  current_path[path_len] = current;
  
  /* Check if we reached the destination */
  if (current.r == end.r && current.c == end.c)
  {
    /* Found a complete path, store it */
    if (*path_count >= *capacity)
    {
      *capacity = (*capacity == 0) ? 10 : (*capacity * 2);
      *all_paths = realloc(*all_paths, *capacity * sizeof(char*));
    }
    
    /* Convert path to simple string with length info */
    size_t str_len = 100; /* Simple format: "Length: X, Path: ..." */
    char *path_str = malloc(str_len);
    if (path_str)
    {
      snprintf(path_str, str_len, "Length: %zu steps", path_len);
      (*all_paths)[(*path_count)++] = path_str;
    }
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
    aoc_dfs_all_paths(grid, neighbors[i], end, current_path, path_len + 1, all_paths, path_count, capacity, config);
  }
  
  /* Backtrack: restore original character (this allows other paths to use this cell) */
  aoc_grid_set(grid, current.r, current.c, original);
}

size_t aoc_grid_paths_find(AOC_Grid *grid, AOC_Vec2 start, AOC_Vec2 end, const AOC_PathfindConfig *config, char ***out)
{
  if (!grid || !out || !config)
  {
    return 0;
  }
  
  /* Initialize output array */
  *out = NULL;
  size_t path_count = 0;
  size_t capacity = 0;
  
  /* Create temporary path array */
  AOC_Vec2 *current_path = malloc(grid->size * sizeof(AOC_Vec2));
  if (!current_path)
    return 0;
  
  /* Find all paths using DFS */
  aoc_dfs_all_paths(grid, start, end, current_path, 0, out, &path_count, &capacity, config);
  
  free(current_path);
  return path_count;
}

void aoc_queue_init(AOC_Queue *queue)
{
  queue->head = NULL;
  queue->tail = NULL;
  queue->size = 0;
}

AOC_QueueNode *aoc_queue_peek(const AOC_Queue *queue)
{
  if (queue->head == NULL)
  {
    return NULL;
  }
  return queue->head;
}

AOC_QueueNode *aoc_queue_pop(AOC_Queue *queue)
{
  if (queue->head == NULL)
  {
    return NULL;
  }

  AOC_QueueNode *node = queue->head;
  queue->head = queue->head->next;
  if (queue->head == NULL)
  {
    queue->tail = NULL;
  }
  queue->size--;
  return node;
}

size_t aoc_queue_size(const AOC_Queue *queue)
{
  return queue->size;
}

bool aoc_queue_is_empty(const AOC_Queue *queue)
{
  return queue->size == 0;
}

void aoc_queue_push(AOC_Queue *queue, AOC_QueueNode *node)
{
  if (queue->tail)
  {
    queue->tail->next = node;
  }
  else
  {
    queue->head = node;
  }
  queue->tail = node;
  queue->size++;
}

#endif /* AOC_IMPLEMENTATION */
