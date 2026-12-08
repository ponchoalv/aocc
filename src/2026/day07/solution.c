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

typedef enum {
    S_COORDS = 0,
    S_REL,
    S_BETWEEN
} StepType;

typedef struct {
    int x;
    int y;
} Vec2;

/* Problem-specific data structures */
typedef struct
{
    char *name;
    union {
        struct
        {
            char *left;
            char *right;
        } between;
        struct
        {
            Vec2 by;
            char *to;
        } relative;
    } data;
    int calc;
    Vec2 pos;
    StepType type;
} Step;

typedef struct {
    char *key;
    Step *value;
} Steps;

typedef struct {
    char *key;
    Vec2 value;
} Cache;

typedef struct {
    Vec2 part1;
    Vec2 part2;
} Result;

const Vec2 NOTFOUND = {INT_MIN, INT_MIN};

static int not_found(Vec2 *pos)
{
    return (pos->x == NOTFOUND.x && pos->y == NOTFOUND.y);
}

static char* get_key(char *left, char*right, PchArena *arena)
{
    char *key = NULL;
    arrinit(key, arena);
    arrpushn(key, left, strlen(left));
    arrpush(key, ',');
    arrpushn(key, right, strlen(right));
    arrpush(key, '\0');
    // printf("keynotfound (%s,%s)==%s ?\n",s.value[0].data.between.right, s.value[0].data.between.left, key2);
    return key;
}

// static int are_equivalent(Step *left, Step *right)
// {
//     if (left->type == right->type)
//     {
//         int left_left_match = strcmp(left->data.between.left,    right->data.between.left) == 0;
//         int right_right_match = strcmp(left->data.between.right, right->data.between.right) == 0;
//         int left_right_match = strcmp(left->data.between.left,   right->data.between.right) == 0;
//         int right_left_match = strcmp(left->data.between.right,  right->data.between.left) == 0;
//         printf("checking %s,%s and %s,%s\n", left->data.between.left, left->data.between.right, right->data.between.right, right->data.between.left);
//         return (left_left_match && right_right_match) || (left_right_match && right_left_match);
//     } else {
//         // other type of equivalence
//     }

//     return 0;
// }

static Vec2 cached_coords(char *name, Cache *cache)
{
    int idx = shgeti(cache, name);
    return idx >= 0 ? cache[idx].value : NOTFOUND;
}

static void remember(Cache **cache, char *name, Vec2 pos)
{
    if (!not_found(&pos) && shgeti(*cache, name) < 0) {
        shput(*cache, name, pos);
    }
}

/* Same midpoint and shared endpoint => the other endpoints coincide.
 * test_part2_same_middle_and_end: X = (10,10)
 *   N is at 10,10
 *   S is between T and R
 *   S is between N and R
 *   B is +5,+0 from T
 *   B is +5,+0 from X
 */
static void reuse_shared_end(Step a, Step b, Cache **cache)
{
    char *ends_a[2], *ends_b[2];
    int i, j;
    ends_a[0] = a.data.between.left;
    ends_a[1] = a.data.between.right;
    ends_b[0] = b.data.between.left;
    ends_b[1] = b.data.between.right;

    for (i = 0; i < 2; ++i) {
        for (j = 0; j < 2; ++j) {
            if (strcmp(ends_a[i], ends_b[j]) == 0) {
                char *left = ends_a[1 - i];
                char *right = ends_b[1 - j];
                remember(cache, left, cached_coords(right, *cache));
                remember(cache, right, cached_coords(left, *cache));
            }
        }
    }
}

typedef struct {
    char *key;
    char *value;
} Alias;

/* Use the same cache key for endpoints connected by a zero offset.
 * test_part2_same_ends_other_name: X = (6,6)
 *   T is +0,+0 from N
 *   S is between T and R
 *   Q is between N and R
 *   S is at 7,7
 *   Q is +1,+1 from X
 */
static char *pair_name(char *name, Alias *aliases)
{
    int idx;
    while ((idx = shgeti(aliases, name)) >= 0) name = aliases[idx].value;
    return name;
}

/* Look for an explicit A = B + offset rule in either direction. */
static Vec2 direct_offset(Steps *steps, char *a, char *b, Alias *aliases)
{
    int direction;
    if (strcmp(pair_name(a, aliases), pair_name(b, aliases)) == 0) {
        Vec2 zero = {0};
        return zero;
    }
    for (direction = 1; direction >= -1; direction -= 2) {
        char *from = direction == 1 ? b : a;
        int idx = shgeti(steps, direction == 1 ? a : b);
        size_t i;
        Step s = {0};
        if (idx < 0) continue;
        arrforeach(i, s, steps[idx].value) {
            if (s.type == S_REL && strcmp(s.data.relative.to, from) == 0) {
                Vec2 delta = s.data.relative.by;
                delta.x *= direction;
                delta.y *= direction;
                return delta;
            }
        }
    }
    return NOTFOUND;
}

/* Shift a known midpoint by the average of its two endpoint shifts.
 * test_part2_one_end_shifted: X = (4,5)
 *   T is +4,+2 from N
 *   S is between T and R
 *   Q is between N and R
 *   S is at 7,7
 *   Q is +1,+1 from X
 *
 * test_part2_both_ends_shifted: X = (89,175)
 *   M is at 100,100
 *   M is between K and F
 *   N is between J and H
 *   J is -10,+76 from K
 *   F is +10,-76 from H
 *   N is +1,+1 from X
 */
static Vec2 midpoint_from_shifts(Step target, Steps *steps, Cache *cache,
                                 Alias *aliases)
{
    char *ends[2];
    size_t idx, k;
    Steps entry = {0};
    Step other = {0};
    ends[0] = target.data.between.left;
    ends[1] = target.data.between.right;

    arrforeach(idx, entry, steps) {
        Vec2 pos = cached_coords(entry.key, cache);
        if (not_found(&pos)) continue;
        arrforeach(k, other, entry.value) {
            char *other_ends[2];
            int j;
            if (other.type != S_BETWEEN) continue;
            other_ends[0] = other.data.between.left;
            other_ends[1] = other.data.between.right;
            for (j = 0; j < 2; ++j) {
                Vec2 left = direct_offset(steps, ends[0], other_ends[j], aliases);
                Vec2 right;
                int dx, dy;
                if (not_found(&left)) continue;
                right = direct_offset(steps, ends[1], other_ends[1 - j], aliases);
                if (not_found(&right)) continue;
                dx = left.x + right.x;
                dy = left.y + right.y;
                if (dx % 2 == 0 && dy % 2 == 0) {
                    pos.x += dx / 2;
                    pos.y += dy / 2;
                    return pos;
                }
            }
        }
    }
    return NOTFOUND;
}

/* Propagate known coordinates until a pass adds nothing.
 * The examples above and below are Albert's test cases.
 *
 * test_part2_location_needed_twice: reuse A and read the last rule backward.
 *   A is at 0,0
 *   B is +2,+2 from A
 *   M is between A and B
 *   M is +1,+1 from X
 *   => X = (0,0)
 *
 * test_part2_same_ends_other_order: cache both orders of each pair.
 *   P is at 10,10
 *   P is between A and B
 *   Q is between B and A
 *   Q is +1,+1 from X
 *   => X = (9,9)
 *
 * test_part2_dead_end_first: keep checking rules when the first can't help.
 *   P is between A and B
 *   Q is between A and B
 *   X is +1,+1 from P
 *   X is +0,+0 from Z
 *   Z is at 5,5
 *   => X = (5,5)
 */
static void propagate(Steps *steps, Cache **cache, PchArena *arena)
{
    Alias *aliases = NULL;
    size_t previous, idx, i;
    Steps entry = {0};
    Step s = {0};
    shinit(aliases, arena);

    /* A zero offset gives two names for the same endpoint. */
    arrforeach(idx, entry, steps) {
        arrforeach(i, s, entry.value) {
            if (s.type == S_REL && s.data.relative.by.x == 0 && s.data.relative.by.y == 0) {
                char *name = pair_name(entry.key, aliases);
                char *base = pair_name(s.data.relative.to, aliases);
                if (strcmp(name, base) != 0) shput(aliases, name, base);
            }
        }
    }

    do {
        previous = mlen(*cache);

        arrforeach(idx, entry, steps) {
            /* Visit every rule, even if this point is already known:
             * its other rules may publish useful endpoint pairs. */
            arrforeach(i, s, entry.value) {
                switch (s.type) {
                case S_COORDS:
                    remember(cache, entry.key, s.pos);
                    break;
                case S_REL: {
                    Vec2 base = cached_coords(s.data.relative.to, *cache);
                    Vec2 known = cached_coords(entry.key, *cache);
                    if (!not_found(&base)) {
                        Vec2 pos = {0};
                        pos.x = base.x + s.data.relative.by.x;
                        pos.y = base.y + s.data.relative.by.y;
                        remember(cache, entry.key, pos);
                    } else if (!not_found(&known)) {
                        /* A = B + offset; if A is known, recover B. */
                        base.x = known.x - s.data.relative.by.x;
                        base.y = known.y - s.data.relative.by.y;
                        remember(cache, s.data.relative.to, base);
                    }
                    break;
                }
                case S_BETWEEN: {
                    char *left_name = pair_name(s.data.between.left, aliases);
                    char *right_name = pair_name(s.data.between.right, aliases);
                    char *key = get_key(left_name, right_name, arena);
                    char *reverse = get_key(right_name, left_name, arena);
                    Vec2 pos = cached_coords(entry.key, *cache);
                    Vec2 left, right;
                    size_t j;
                    for (j = i + 1; j < arrlen(entry.value); ++j) {
                        if (entry.value[j].type == S_BETWEEN)
                            reuse_shared_end(s, entry.value[j], cache);
                    }
                    left = cached_coords(s.data.between.left, *cache);
                    right = cached_coords(s.data.between.right, *cache);
                    if (not_found(&pos)) pos = cached_coords(key, *cache);
                    if (not_found(&pos) && !not_found(&left) && !not_found(&right)) {
                        int x = left.x + right.x;
                        int y = left.y + right.y;
                        if (x % 2 == 0 && y % 2 == 0) {
                            pos.x = x / 2;
                            pos.y = y / 2;
                        }
                    }
                    if (not_found(&pos))
                        pos = midpoint_from_shifts(s, steps, *cache, aliases);
                    if (!not_found(&pos)) {
                        /* M is the midpoint: missing end = 2*M - known end. */
                        if (not_found(&left) && !not_found(&right)) {
                            left.x = 2 * pos.x - right.x;
                            left.y = 2 * pos.y - right.y;
                            remember(cache, s.data.between.left, left);
                        } else if (not_found(&right) && !not_found(&left)) {
                            right.x = 2 * pos.x - left.x;
                            right.y = 2 * pos.y - left.y;
                            remember(cache, s.data.between.right, right);
                        }
                    }
                    remember(cache, entry.key, pos);
                    remember(cache, key, pos);
                    remember(cache, reverse, pos);
                    break;
                }
                }
            }
        }
    } while (mlen(*cache) > previous);
}

/* Function prototypes */
static Result solve(FILE *file);

/* Part 1 implementation */
static Result solve(FILE *file)
{
    PchArena arena = {0};
    Result result  = {0};
    char line[256] = {0};
    char left[10]  = {0};
    char right[10] = {0};
    char name[10]  = {0};
    Vec2 *grid = NULL;

    int x = 0;
    int y = 0;

    Steps *steps = NULL;
    Cache *cache = NULL;

    shinit(steps, &arena);
    shinit(cache, &arena);
    arrinit(grid, &arena);
    // TODO: Implement part 1 solution here
    // * Example: reading line by line
    // * while (fgets(line, sizeof(line), file)) {
    // *     // Process each line
    // *     // Use sscanf to parse structured data: sscanf(line, "%d %d", &a, &b);
    // * }
    // *
    // * Example: reading integers directly

    // PFFT is between KT and GFMVCN
    // TVDJQ is at 19166,11740
    // CKJBFT is +218,+24 from VQTSV
    // SHOVEL is between RWN and WBQH

    while (fgets(line, sizeof(line), file)) {
    // Use sscanf to parse structured data: sscanf(line, "%d %d", &a, &b);
        Step step = {0};
        // Step *ss = NULL;
        int saw = 0;
        if(sscanf(line, "%9s is between %9s and %9s", name, left, right) == 3) {
            step.type               = S_BETWEEN;
            step.data.between.left  = strdup(left);
            step.data.between.right = strdup(right);
            step.name = strdup(name);

            saw = shgeti(steps, name);
            if(saw >= 0) {
                arrpush(steps[saw].value, step);
            } else {
                Step *ss = NULL;
                arrinit(ss, &arena);
                arrpush(ss, step);
                shput(steps, strdup(name), ss);
            }
        } else if (sscanf(line, "%9s is at %d,%d", name, &x, &y) == 3) {
            step.type  = S_COORDS;
            step.pos.x = x;
            step.pos.y = y;
            step.name = strdup(name);

            saw = shgeti(steps, name);
            if(saw >= 0) {
                arrpush(steps[saw].value, step);
            } else {
                Step *ss = NULL;
                arrinit(ss, &arena);
                arrpush(ss, step);
                shput(steps, strdup(name), ss);
            }
        } else if (sscanf(line, "%9s is %d,%d from %9s", name, &x, &y, left) == 4) {
            step.type               = S_REL;
            step.data.relative.by.x = x;
            step.data.relative.by.y = y;
            step.name = strdup(name);
            step.data.relative.to   = strdup(left);

            saw = shgeti(steps, name);
            if(saw >= 0) {
                arrpush(steps[saw].value, step);
            } else {
                Step *ss = NULL;
                arrinit(ss, &arena);
                arrpush(ss, step);
                shput(steps, strdup(name), ss);
            }
        }
    }
     
    propagate(steps, &cache, &arena);

    // {
    //     size_t idx;
    //     Steps ms = {0};
    //     arrforeach(idx, ms, steps) {
    //         size_t i = 0;
    //         Step s = {0};
    //         printf("%s -> [\n",ms.key);
    //         arrforeach(i, s, ms.value) {
    //                     switch (s.type) {
    //                     case S_BETWEEN:
    //                         printf("type: %d, between %s and %s \n", s.type, s.data.between.left, s.data.between.right);
    //                         break;
    //                     case S_COORDS:
    //                         printf("type: %d,  at (%d,%d) \n", s.type, s.pos.x, s.pos.y);
    //                         break;
    //                     case S_REL:
    //                         printf("type: %d, is (%d,%d) from %s \n", s.type, s.data.relative.by.x, s.data.relative.by.y, s.data.relative.to);
    //                         break;
    //                     }
    //                 }
    //         puts("]");
    //     }
    // }

    // // {
        // size_t idx;
        // Steps s = {0};
        // Vec2  p = {0};
        // Cache c = {0};
        // size_t count_not_found = 0;
        // Steps *nts = NULL;
        // shinit(nts, &arena);

        // arrforeach(idx, s, steps) {
        //     p = cached_coords(s.key, cache);
        //     // arrpush(grid, pos);
        //     printf("%s -> (%d,%d)\n", s.key, p.x, p.y);
        //     if (not_found(&p)) {
        //         // if(s.value[0].type == S_BETWEEN) {
        //             // char *key2 = NULL;
        //             // arrinit(key2, &arena);
        //             // arrpushn(key2, s.value[0].data.between.right, strlen(s.value[0].data.between.right));
        //             // arrpush(key2, ',');
        //             // arrpushn(key2, s.value[0].data.between.left, strlen(s.value[0].data.between.left));
        //             // printf("keynotfound (%s,%s)==%s ?\n",s.value[0].data.between.right, s.value[0].data.between.left, get_key(s.value[0].data.between.right, s.value[0].data.between.left, &arena));
        //         // }
        //         shput(nts, s.key, s.value);
        //         count_not_found++;
        //     }
        // }

        // printf("we need to found (%lu) elements pos\n", count_not_found);
        // printf("cache length (%lu)\n", mlen(cache));

        // arrforeach(idx, c, cache) {
        //     printf("[cache] %s->(%d, %d)\n", c.key, c.value.x, c.value.y);
        // }

        // arrforeach(idx, s, nts) {
        //     size_t i = 0;
        //     Step s2 = {0};
        //     arrforeach(i, s2, s.value) {
        //         if (s2.type == S_BETWEEN) {
        //             char *key = get_key(s2.data.between.left, s2.data.between.right, &arena);
        //             int saw = shgeti(cache, key);
        //             printf("not found %s at key %s\n", key, s.key);
        //             if (saw >= 0) {
        //                 printf("found value for %s, (%d,%d)", s.key, cache[saw].value.x, cache[saw].value.y);
        //                 shput(cache, s.key, cache[saw].value);
        //             }
        //         }
        //         // arrforeach(k, s3, steps) {
        //         //     size_t z = 0;
        //         //     Step s4 = {0};
        //         //     arrforeach(z, s4, s3.value) {
        //         //         if(are_equivalent(&s2, &s4)) {
        //         //         //     int saw = shgeti(cache, s3.key);
        //         //         //     if (saw >= 0) {
        //         //         //         shput(cache, s.key, cache[saw].value);
        //         //         //     }
        //         //         }
        //         //     }
        //         // }
        //     }
        // }

        // printf("cache lengtt (%lu)\n", mlen(cache));
    // }

    result.part1 = cached_coords("SHOVEL", cache);
    result.part2 = cached_coords("X", cache);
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

    printf("part1: (%d,%d)\npart2: (%d,%d)\ntime spent: %.3fms\n", result.part1.x, result.part1.y, result.part2.x, result.part2.y, time_spent);
    return 0;
}
