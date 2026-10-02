/* From the repository root:
 * rtk proxy clang -std=gnu89 -Ilibs src/2018/day13/test.c -o /tmp/day13-test
 * rtk proxy /tmp/day13-test
 */
#define main day13_main
#include "solution.c"
#undef main

typedef struct
{
    Vec2 key;
} Visited;

static void check_answer(const char *filename, Vec2 (*solve)(FILE *), int x, int y)
{
    FILE *file = fopen(filename, "r");
    Vec2 result;
    assert(file != NULL);
    result = solve(file);
    fclose(file);
    assert(result.x == x && result.y == y);
}

static void check_input(const char *input, int crash_x, int crash_y, int last_x, int last_y)
{
    FILE *file = tmpfile();
    Vec2 result;
    assert(file != NULL);
    fputs(input, file);
    rewind(file);
    result = solve_part1(file);
    assert(result.x == crash_x && result.y == crash_y);
    rewind(file);
    result = solve_part2(file);
    assert(result.x == last_x && result.y == last_y);
    fclose(file);
}

int main(void)
{
    Arena arena = arena_create(mega_byte);
    Visited *coords = NULL;
    Vec2 fixed = {1000, 0}, moving = {0, 0}, next = {0, 0};
    Vec2 first = {0, 0}, second = {8, 0};
    int i;

    /* Fresh maps must work even when allocated memory is not zeroed. */
    memset(arena.data, 0xa5, mega_byte);
    bhinit(coords, &arena);
    bhputs(coords, fixed);
    bhputs(coords, moving);
    assert(bhgeti(coords, fixed) >= 0);

    /* Moving one key must never lose the stationary key. */
    for (i = 1; i <= 64; i++)
    {
        next.x = i;
        assert(bhdel(coords, moving));
        bhputs(coords, next);
        assert(mlen(coords) == 2);
        assert(bhgeti(coords, fixed) >= 0);
        assert(bhgeti(coords, next) >= 0);
        moving = next;
    }

    /* Search past a tombstone before deciding to insert a duplicate. */
    mclear(coords);
    bhputs(coords, first);
    bhputs(coords, second);
    assert(bhdel(coords, first));
    bhputs(coords, second);
    assert(mlen(coords) == 1);
    arena_destroy(&arena);

    check_answer("src/2018/day13/example.txt", solve_part1, 7, 3);
    check_answer("src/2018/day13/example.txt", solve_part2, -1, -1);
    check_answer("src/2018/day13/example2.txt", solve_part1, 2, 0);
    check_answer("src/2018/day13/example2.txt", solve_part2, 6, 4);
    check_answer("src/2018/day13/input.txt", solve_part1, 79, 128);
    check_answer("src/2018/day13/input.txt", solve_part2, 3, 42);
    /* Ragged rows, no final newline, and a collision before the partner moves. */
    check_input(" \n><>-", 1, 1, 3, 1);
    /* An earlier survivor must not move twice after a later collision. */
    check_input(">->-<\n", 3, 0, 1, 0);
    /* A third cart can enter a crash location after the pair is removed. */
    check_input(">><", 1, 0, 1, 0);
    puts("Day 13 regression checks passed.");
    return 0;
}
