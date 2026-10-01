/* Advent of Code Template for day_16
 * Generated template for solving AoC problems
 * Keep this file C89 compatible!
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>

#define ARENA_IMPLEMENTATION
#include "arena.h"

#define PCH_REALLOC(A, P, N) (arena_realloc(A, P, N, sizeof(void *)))
#define PCH_FREE(A, P) ((void)0)

#define PCH_DS_IMPLEMENTATION
#include "pch_ds.h"

#define TOTAL_REGISTERS 4
#define TOTAL_INSTRUCTIONS 16

/* Problem-specific data structures */
typedef int State[4];

typedef struct
{
    int opcode;
    int a;
    int b;
    int c;
} Instruction;

typedef struct
{
    State before;
    State after;
    Instruction instruction;
} Eval;

/* Addition: */
/* addr (add register) stores into register C the result of adding register A and register B. */

void addr(int *state, int a, int b, int c)
{
    state[c] = state[a] + state[b];
}

/* addi (add immediate) stores into register C the result of adding register A and value B. */
void addi(int *state, int a, int b, int c)
{
    state[c] = state[a] + b;
}

/* Multiplication: */

/* mulr (multiply register) stores into register C the result of multiplying register A and register B. */
void mulr(int *state, int a, int b, int c)
{
    state[c] = state[a] * state[b];
}

/* muli (multiply immediate) stores into register C the result of multiplying register A and value B. */
void muli(int *state, int a, int b, int c)
{
    state[c] = state[a] * b;
}

/* Bitwise AND: */

/* banr (bitwise AND register) stores into register C the result of the bitwise AND of register A and register B. */
void banr(int *state, int a, int b, int c)
{
    state[c] = state[a] & state[b];
}
/* bani (bitwise AND immediate) stores into register C the result of the bitwise AND of register A and value B. */
void bani(int *state, int a, int b, int c)
{
    state[c] = state[a] & b;
}

/* Bitwise OR: */

/* borr (bitwise OR register) stores into register C the result of the bitwise OR of register A and register B. */
void borr(int *state, int a, int b, int c)
{
    state[c] = state[a] | state[b];
}
/* bori (bitwise OR immediate) stores into register C the result of the bitwise OR of register A and value B. */
void bori(int *state, int a, int b, int c)
{
    state[c] = state[a] | b;
}

/* Assignment: */

/* setr (set register) copies the contents of register A into register C. (Input B is ignored.) */
void setr(int *state, int a, int b, int c)
{
    (void)b;
    state[c] = state[a];
}
/* seti (set immediate) stores value A into register C. (Input B is ignored.) */
void seti(int *state, int a, int b, int c)
{
    (void)b;
    state[c] = a;
}

/* Greater-than testing: */

/* gtir (greater-than immediate/register) sets register C to 1 if value A is greater than register B. Otherwise,
 * register C is set to 0. */
void gtir(int *state, int a, int b, int c)
{
    state[c] = a > state[b];
}

/* gtri (greater-than register/immediate) sets register C to 1 if register A is greater than value B. Otherwise,
 * register C is set to 0. */
void gtri(int *state, int a, int b, int c)
{
    state[c] = state[a] > b;
}

/* gtrr (greater-than register/register) sets register C to 1 if register A is greater than register B. Otherwise,
 * register C is set to 0. */
void gtrr(int *state, int a, int b, int c)
{
    state[c] = state[a] > state[b];
}

/* Equality testing: */

/* eqir (equal immediate/register) sets register C to 1 if value A is equal to register B. Otherwise, register C is set
 * to 0. */
void eqir(int *state, int a, int b, int c)
{
    state[c] = a == state[b];
}
/* eqri (equal register/immediate) sets register C to 1 if register A is equal to value B. Otherwise, register C is set
 * to 0. */
void eqri(int *state, int a, int b, int c)
{
    state[c] = state[a] == b;
}
/* eqrr (equal register/register) sets register C to 1 if register A is equal to register B. Otherwise, register C is
 * set to 0. */
void eqrr(int *state, int a, int b, int c)
{
    state[c] = state[a] == state[b];
}

int state_eq(State lhs, State rhs)
{
    return (lhs[0] == rhs[0] && lhs[1] == rhs[1] && lhs[2] == rhs[2] && lhs[3] == rhs[3]);
}

int count_instructions_part_2(void (*instructions[TOTAL_INSTRUCTIONS])(int *, int, int, int), Eval eval, int *matches, int *one_match)
{
    size_t i = 0;
    int total = 0;
    int matched = -1;
    for (i = 0, matched = -1; i < TOTAL_INSTRUCTIONS; i++)
    {
        int *state = malloc(sizeof(State));
        if (one_match[i] != -1) continue;
        memcpy(state, eval.before, sizeof(State));
        instructions[i](state, eval.instruction.a, eval.instruction.b, eval.instruction.c);
        matched = state_eq(state, eval.after);

        if (matched)
        {
            matches[i] = eval.instruction.opcode;
        }

        total += matched;

        if (total > 1)
        {
            return 2;
        }
    }

    return total;
}

int count_instructions(void (*instructions[TOTAL_INSTRUCTIONS])(int *, int, int, int), Eval eval)
{
    size_t i = 0;
    int total = 0;
    int matched = -1;
    for (i = 0, matched = -1; i < TOTAL_INSTRUCTIONS; i++)
    {
        int *state = malloc(sizeof(State));
        memcpy(state, eval.before, sizeof(State));
        instructions[i](state, eval.instruction.a, eval.instruction.b, eval.instruction.c);
        matched = state_eq(state, eval.after);
        total += matched;
        if (total >= 3 ) return total;
    }

    return total;
}


int find_matched_idx(int *matches, int total_instructions)
{
    int i = 0;
    for(i = 0; i<total_instructions; i++)
    {
        if (matches[i] != -1) {
            return i;
        }
    }
    return -1;
}

/* Function prototypes */
static int solve_part1(FILE *file);
static int solve_part2(FILE *file);
static void print_solution(int part1_result, int part2_result, double time_ms);

static void (*instructions[TOTAL_INSTRUCTIONS])(int *, int, int, int) = {
    &addr, &addi, &mulr, &muli, &banr, &bani, &borr, &bori, &setr, &seti, &gtir, &gtri, &gtrr, &eqir, &eqri, &eqrr};

/* Part 1 implementation */
static int solve_part1(FILE *file)
{
    Arena arena = arena_create(mega_byte); /* 1MB arena */
    int result = 0;
    int total = 0;
    char line[256];
    Eval *evals = NULL;
    Eval eval = {0};
    size_t idx = 0;

    arrinit(evals, &arena);

    /* TODO: Implement part 1 solution here
     * Example: reading line by line
     * Example: reading integers directly
     * int value;
     */

    while (fgets(line, sizeof(line), file))
    {
        // Process each line
        // Use sscanf to parse structured data: sscanf(line, "%d %d", &a, &b);
        State before_reg = {0};
        State after_reg = {0};
        Instruction instruction = {0};

        if (sscanf(line, "Before: [%d, %d, %d, %d]\n", &before_reg[0], &before_reg[1], &before_reg[2],
                   &before_reg[3]) == 4)
        {
            memcpy(eval.before, before_reg, sizeof(int[4]));
            /* printf("the values scanned are: %d, %d, %d, %d\n", before_reg[0], before_reg[1], before_reg[2], */
            /*        before_reg[3]); */
        }
        else if (sscanf(line, "%d %d %d %d\n", &instruction.opcode, &instruction.a, &instruction.b, &instruction.c) ==
                 4)
        {
            eval.instruction = instruction;
            /* printf("the instruction is: %d, %d, %d, %d\n", instruction.opcode, instruction.a, instruction.b, */
            /*        instruction.c); */
        }
        else if (sscanf(line, "After:  [%d, %d, %d, %d]\n", &after_reg[0], &after_reg[1], &after_reg[2],
                        &after_reg[3]) == 4)
        {
            memcpy(eval.after, after_reg, sizeof(int[4]));
            arrpush(evals, eval);
            /* printf("the values scanned after are: %d, %d, %d, %d\n", after_reg[0], after_reg[1], after_reg[2], */
            /*        after_reg[3]); */
        }
    }

    arrforeach(idx, eval, evals)
    {
        /* printf("Before: [%d, %d, %d, %d]\n%d %d %d %d\nAfter:  [%d, %d, %d, %d]\n\n", eval.before[0], eval.before[1],
         */
        /*        eval.before[2], eval.before[3], eval.instruction.opcode, eval.instruction.a, eval.instruction.b, */
        /*        eval.instruction.c, eval.after[0], eval.after[1], eval.after[2], eval.after[3]); */

        int cur = count_instructions(instructions, eval);
        /* printf("op code %d got this instructions matched %d\n", eval.instruction.opcode, cur); */
        total++;
        if (cur >= 3)
        {
            result++;
        }
    }

    printf("total calibration evals: %d\n", total);
    arena_destroy(&arena);
    return result;
}

/* Part 2 implementation */
static int solve_part2(FILE *file)
{
    Arena arena = arena_create(mega_byte); /* 1MB arena */
    int result = 0;
    /* int total = 0; */
    char line[256];
    Eval *evals = NULL;
    Instruction *program = NULL;
    Eval eval = {0};
    size_t idx = 0;
    int one_match[TOTAL_INSTRUCTIONS] = {0};
    int translate_opcode[TOTAL_INSTRUCTIONS] = {0};
    int processing_program = 0;
    int i = 0;
    State program_result = {0};
    Instruction curr_ins = {0};

    for (i = 0; i<TOTAL_INSTRUCTIONS; i++)
    {
        one_match[i] = -1;
    }

    for (i = 0; i<TOTAL_INSTRUCTIONS; i++)
    {
        translate_opcode[i] = -1;
    }

    arrinit(evals, &arena);
    arrinit(program, &arena);

    /* TODO: Implement part 1 solution here
     * Example: reading line by line
     * Example: reading integers directly
     * int value;
     */

    while (fgets(line, sizeof(line), file))
    {
        // Process each line
        // Use sscanf to parse structured data: sscanf(line, "%d %d", &a, &b);
        State before_reg = {0};
        State after_reg = {0};
        Instruction instruction = {0};

        if (sscanf(line, "Before: [%d, %d, %d, %d]\n", &before_reg[0], &before_reg[1], &before_reg[2],
                   &before_reg[3]) == 4)
        {
            processing_program = 0;
            memcpy(eval.before, before_reg, sizeof(int[4]));
            /* printf("the values scanned are: %d, %d, %d, %d\n", before_reg[0], before_reg[1], before_reg[2], */
            /*        before_reg[3]); */
        }
        else if (sscanf(line, "%d %d %d %d\n", &instruction.opcode, &instruction.a, &instruction.b, &instruction.c) ==
                 4)
        {
            if (processing_program == 1)
            {
                arrpush(program, instruction);
            } else
            {
                eval.instruction = instruction;
            }
            /* printf("the instruction is: %d, %d, %d, %d\n", instruction.opcode, instruction.a, instruction.b, */
            /*        instruction.c); */
        }
        else if (sscanf(line, "After:  [%d, %d, %d, %d]\n", &after_reg[0], &after_reg[1], &after_reg[2],
                        &after_reg[3]) == 4)
        {
            memcpy(eval.after, after_reg, sizeof(int[4]));
            arrpush(evals, eval);
            /* printf("the values scanned after are: %d, %d, %d, %d\n", after_reg[0], after_reg[1], after_reg[2], */
            /*        after_reg[3]); */
        } else if (line[0] == '\n')
        {
            processing_program = 1;
        }
    }

  start_test_scan:
    arrforeach(idx, eval, evals)
    {
        /* printf("Before: [%d, %d, %d, %d]\n%d %d %d %d\nAfter:  [%d, %d, %d, %d]\n\n", eval.before[0], eval.before[1],
         */
        /*        eval.before[2], eval.before[3], eval.instruction.opcode, eval.instruction.a, eval.instruction.b, */
        /*        eval.instruction.c, eval.after[0], eval.after[1], eval.after[2], eval.after[3]); */
        int matches[TOTAL_INSTRUCTIONS] = {0};
        int cur = 0;
        for (i = 0; i < TOTAL_INSTRUCTIONS; i++)
        {
            matches[i] = -1;
        }

        cur = count_instructions_part_2(instructions, eval, matches, one_match);
        /* printf("op code %d got this instructions matched %d\n", eval.instruction.opcode, cur); */
        /* total++; */
        if (cur >= 3)
        {
            result++;
        }

        if (cur == 1)
        {
            /* printf("[MATCH] op code %d got this instructions matched %d\n", eval.instruction.opcode, find_matched_idx(matches, TOTAL_INSTRUCTIONS)); */
            translate_opcode[eval.instruction.opcode] = find_matched_idx(matches, TOTAL_INSTRUCTIONS);
            one_match[translate_opcode[eval.instruction.opcode]] = eval.instruction.opcode;

            goto start_test_scan;
        }
    }

    /* for (i = 0; i<TOTAL_INSTRUCTIONS; i++) */
    /* { */
    /*     printf("the code %d -> %d\n", i, translate_opcode[i]); */
    /* } */

    /* printf("program length %lu\n", arrlen(program)); */

    arrforeach(idx, curr_ins, program)
    {
        instructions[translate_opcode[curr_ins.opcode]](program_result, curr_ins.a, curr_ins.b, curr_ins.c);
    }

    /* printf("total calibration evals: %d\n", total); */
    result = program_result[0];
    arena_destroy(&arena);
    return result;
}

/* Print formatted solution */
static void print_solution(int part1_result, int part2_result, double time_ms)
{
    printf("=== day_16 Results ===\n");
    printf("Part 1: %d\n", part1_result);
    printf("Part 2: %d\n", part2_result);
    printf("Time: %.3f ms\n", time_ms);
    printf("===================\n");
}

/* Main function */
int main(int argc, char **argv)
{
    const char *filename;
    FILE *file;
    struct timeval start, end;
    double time_spent;
    int part1_result, part2_result;

    /* Determine input filename */
    if (argc > 1)
    {
        filename = argv[1];
    }
    else
    {
        /* Default to input.txt in the same directory as this solution */
        filename = "input.txt";
    }

    /* Open input file */
    file = fopen(filename, "r");
    if (!file)
    {
        printf("Error: Could not open file '%s'\n", filename);
        return 1;
    }

    /* Solve part 1 */
    gettimeofday(&start, NULL);
    part1_result = solve_part1(file);

    /* Reset file pointer for part 2 */
    rewind(file);

    /* Solve part 2 */
    part2_result = solve_part2(file);
    gettimeofday(&end, NULL);

    fclose(file);

    /* Calculate time */
    time_spent = (end.tv_sec - start.tv_sec) * 1000.0;
    time_spent += (end.tv_usec - start.tv_usec) / 1000.0;

    /* Print results */
    if (part1_result >= 0 && part2_result >= 0)
    {
        print_solution(part1_result, part2_result, time_spent);
    }
    else
    {
        printf("Error: Failed to solve problem\n");
        return 1;
    }

    return 0;
}
