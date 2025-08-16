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
int aoc_parse_grid_from_input(AOC_Grid *grid, const char *input);
int aoc_grid_append(AOC_Grid *grid, const char elem);
char aoc_grid_set(AOC_Grid *grid, size_t r, size_t c, char chr);
void aoc_grid_destroy(AOC_Grid *grid);
bool aoc_grid_get_at(const AOC_Grid *grid, const size_t r, const size_t c, char *out);
void aoc_grid_print(const AOC_Grid *grid);
bool aoc_grid_find(const AOC_Grid *grid, char chr, AOC_Vec2 *out);
bool aoc_grid_find_at_row(const AOC_Grid *grid, size_t r, const char chr, AOC_Vec2 *out);
size_t aoc_grid_path_find(AOC_Grid *grid, AOC_Vec2 start, AOC_Vec2 end, char *out);
size_t aoc_get_neighbours(const AOC_Grid *grid, AOC_Vec2 pos, const char *wall, const AOC_Vec2 *directions, const size_t dir_count, AOC_Vec2 *neighbours);

/* AOC QUEUE FUNCTIONS */
void aoc_queue_init(AOC_Queue *queue);
AOC_QueueNode *aoc_queue_pop(AOC_Queue *queue);
AOC_QueueNode *aoc_queue_peek(const AOC_Queue *queue);
size_t aoc_queue_size(const AOC_Queue *queue);
bool aoc_queue_is_empty(const AOC_Queue *queue);
void aoc_queue_push(AOC_Queue *queue, AOC_QueueNode *node);

#endif /* AOC_H_ */

#ifdef AOC_IMPLEMENTATION
int aoc_parse_grid_from_input(AOC_Grid *grid, const char *input)
{
  int result = 0;

  FILE *fd = fopen(input, "r");
  if (!fd)
  {
    char msg[MAX_INPUT_FAILED] = "failed to open input file ";
    strlcat(msg, input, MAX_INPUT_FAILED);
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

int aoc_grid_append(AOC_Grid *grid, const char elem)
{
  grid->data = realloc(grid->data, ++grid->size);
  grid->data[grid->size - 1] = elem;
  return 0;
}

char aoc_grid_set(AOC_Grid *grid, size_t r, size_t c, char chr)
{
  if (r < 0 || grid->r <= r || c < 0 || grid->c <= c)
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
  if (r < 0 || grid->r <= r || c < 0 || grid->c <= c)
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

size_t aoc_get_neighbours(const AOC_Grid *grid, AOC_Vec2 pos, const char *wall, const AOC_Vec2 *directions, const size_t dir_count, AOC_Vec2 *neighbours)
{
  if (!grid || !neighbours)
    return 0;
  size_t n = 0;
  size_t i = 0;
  char cell;

  for (i = 0; i < dir_count; i++)
  {
    AOC_Vec2 new_pos = {pos.r + directions[i].r, pos.c + directions[i].c};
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

size_t aoc_grid_path_find(AOC_Grid *grid, AOC_Vec2 start, AOC_Vec2 end, char *out)
{
  if (!grid || !out)
  {
    return 0;
  }
  AOC_Queue *queue = malloc(sizeof(AOC_Queue));
  aoc_queue_init(queue);
  size_t steps = 0;
  if (!queue)
  {
    return false;
  }
  AOC_QueueNode *start_node = malloc(sizeof(AOC_QueueNode));
  if (!start_node)
  {
    return 0;
  }
  start_node->pos = start;
  start_node->next = NULL;

  aoc_queue_push(queue, start_node);
  while (!aoc_queue_is_empty(queue))
  {
    AOC_QueueNode *current = aoc_queue_pop(queue);
    if (!current)
    {
      continue;
    }
    
    steps++;
    strcat(out, &current->tile);
    aoc_grid_set(grid, current->pos.r, current->pos.c, 'O');
    
    if (current->pos.r == end.r && current->pos.c == end.c)
    {
      free(current);
      return steps;
    }

    AOC_Vec2 neighbors[4];
    size_t neighbor_count = aoc_get_neighbours(grid, current->pos, "#O", all_directions, 4, neighbors);
    for (size_t i = 0; i < neighbor_count; i++)
    {
      AOC_QueueNode *next = malloc(sizeof(AOC_QueueNode));
      if (!next)
      {
        continue;
      }
      next->pos = neighbors[i];
      aoc_grid_get_at(grid, next->pos.r, next->pos.c, &next->tile);
      next->next = NULL;
      aoc_queue_push(queue, next);
    }

    free(current);
  }

  if (queue)
  {
    free(queue);
  }

  return 0;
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
