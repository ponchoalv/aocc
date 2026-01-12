#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <time.h>

#define AOC_IMPLEMENTATION
#include "../../libs/aoc.h"
#define SET_IMPLEMENTATION
#include "../../libs/set.h"

typedef struct
{
    AOC_Vec2 *items;
    size_t count;
    size_t capacity;
} Points;

char get_closest_point(const Points *points, AOC_Vec2 pos)
{
    size_t i;
    int min_dist = INT_MAX;
    char closest_point = '.';
    int tie = 0;

    for (i = 0; i < points->count; i++)
    {
        int dist = abs(pos.r - points->items[i].r) + abs(pos.c - points->items[i].c);
        if (dist < min_dist)
        {
            min_dist = dist;
            closest_point = 'a' + i;
            tie = 0;
        }
        else if (dist == min_dist)
        {
            tie = 1;
        }
    }

    return tie ? '.' : closest_point;
}

char get_point_within_distance(const Points *points, AOC_Vec2 pos, int max_distance)
{
    size_t i;
    int total_dist = 0;

    for (i = 0; i < points->count; i++)
    {
        total_dist += abs(pos.r - points->items[i].r) + abs(pos.c - points->items[i].c);
        if (total_dist >= max_distance)
        {
            return '.';
        }
    }

    return total_dist < max_distance ? '#' : '.';
}

int main()
{
    clock_t start = clock();
    FILE *fd = fopen("2018_day_6.txt", "r");
    if (fd == NULL)
    {
        return 1;
    }

    Points points = {0};
    Arena arena = arena_create(10 * mega_byte);
    AOC_Vec2 point = {0};
    while (fscanf(fd, "%d, %d\n", &point.c, &point.r) != EOF)
    {
        aoc_da_append(&points, point, &arena);
    }

    size_t i;
    int max_r = INT_MIN, max_c = INT_MIN;
    aoc_da_foreach(i, point, &points)
    {
        max_r = point.r > max_r ? point.r : max_r;
        max_c = point.c > max_c ? point.c : max_c;
    }

    printf("max_r=%d and max_c=%d \n", max_c, max_r);
    int max_grid_r_c = (max_r > max_c) ? max_r + 1 : max_c + 1;
    printf("allocationg area with max_grid_r_c = %d\n", max_grid_r_c);
    long *area = arena_calloc(&arena, max_grid_r_c, sizeof(long), sizeof(long));
    printf("allocationg do_not_count with max_grid_r_c = %d\n", max_grid_r_c);
    long *do_not_count = arena_calloc(&arena, max_grid_r_c, sizeof(long), sizeof(long));

    printf("creating grid with max_grid_r_c = %d\n", max_grid_r_c);
    int r, c;
    AOC_Grid grid = aoc_grid_create(max_grid_r_c, max_grid_r_c, '.');
    long max_area_within_distance = 0;

    for (r = 0; r < max_grid_r_c; r++)
    {
        for (c = 0; c < max_grid_r_c; c++)
        {
            AOC_Vec2 pos = {c, r};
            char closest = get_closest_point(&points, pos);
            char within_distance = get_point_within_distance(&points, pos, 10000);
            if (closest != '.')
            {
                if (r == 0 || r == max_grid_r_c - 1 || c == 0 || c == max_grid_r_c - 1)
                {
                    area[(int)closest - 'a'] = 0;
                    do_not_count[(int)closest - 'a'] = 1;
                }
                else if (!do_not_count[(int)closest - 'a'])
                {
                    area[(int)closest - 'a']++;
                }
            }

            if (within_distance == '#')
            {
                max_area_within_distance++;
            }
            aoc_grid_set(&grid, c, r, within_distance);
        }
    }

    /* aoc_grid_print(&grid); */
    printf("Max c=%d r=%d\n", max_c, max_r);

    long max_area = 0;
    for (i = 0; i < (size_t)max_grid_r_c; i++)
    {
        if (area[i] > 0)
        {
            if (area[i] > max_area)
            {
                max_area = area[i];
            }
        }
    }
    clock_t end = clock();
    double time_spent = (double)(end - start) * 1000 / CLOCKS_PER_SEC;
    printf("Time spent: %.3f milliseconds\n", time_spent);
    printf("Max area part_1: %ld\n", max_area);
    printf("Max area part_2: %ld\n", max_area_within_distance);
    arena_destroy(&arena);
    fclose(fd);
    return 0;
}
