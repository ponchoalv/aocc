/* From the repository root:
 * rtk proxy clang -std=gnu89 -O3 -Ilibs src/2018/day14/test.c -o /tmp/day14-test
 * rtk proxy /tmp/day14-test
 */
#define main day14_main
#include "solution.c"
#undef main

static FILE *input_file(const char *text)
{
    FILE *file = tmpfile();
    assert(file != NULL);
    fputs(text, file);
    rewind(file);
    return file;
}

int main(void)
{
    struct
    {
        size_t after;
        const char *score;
    } part1_cases[] = {
        {0, "3710101245"}, {5, "0124515891"}, {9, "5158916779"},
        {18, "9251071085"}, {2018, "5941429882"}, {306281, "3718110721"}
    };
    struct
    {
        const char *digits;
        size_t index;
    } part2_cases[] = {
        {"3", 0}, {"7", 1}, {"37", 0}, {"3710", 0}, {"10", 2},
        {"51589", 9}, {"01245", 5}, {"92510", 18}, {"59414", 2018},
        {"710101", 1}, {"158916", 10}, {"306281", 20298300}
    };
    const char *invalid[] = {"", "-1", "12x", "1 2", "999999999999999999999999999999999999"};
    uint8_t *target = NULL;
    uint8_t *recipes = NULL;
    char score[11];
    size_t i, j, after, first = 0, second = 1;
    FILE *file;

    /* The first round requires the second elf to wrap twice. */
    arrpush(recipes, 3);
    arrpush(recipes, 7);
    arrpush(recipes, 1);
    arrpush(recipes, 0);
    update_position(&first, &second, recipes);
    assert(first == 0 && second == 1);
    arrfree(recipes);

    for (i = 0; i < sizeof(part1_cases) / sizeof(part1_cases[0]); i++)
    {
        solve_part1(part1_cases[i].after, score);
        assert(strcmp(score, part1_cases[i].score) == 0);
    }
    for (i = 0; i < sizeof(part2_cases) / sizeof(part2_cases[0]); i++)
    {
        file = input_file(part2_cases[i].digits);
        assert(read_input(file, &after, &target));
        fclose(file);
        assert(solve_part2(target, arrlen(target)) == part2_cases[i].index);
        arrfree(target);
    }

    file = input_file(" \t01245\r\n");
    assert(read_input(file, &after, &target));
    fclose(file);
    assert(after == 1245 && arrlen(target) == 5);
    for (j = 0; j < arrlen(target); j++)
        assert(target[j] == (uint8_t)("01245"[j] - '0'));
    arrfree(target);

    for (i = 0; i < sizeof(invalid) / sizeof(invalid[0]); i++)
    {
        file = input_file(invalid[i]);
        assert(!read_input(file, &after, &target));
        fclose(file);
        arrfree(target);
    }
    puts("Day 14 regression checks passed.");
    return 0;
}
