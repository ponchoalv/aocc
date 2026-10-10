/* Advent of Code Template for day_19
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

#define ARENA_IMPLEMENTATION
#include "arena.h"

#define PCH_REALLOC(A, P, N) (arena_realloc(A, P, N, sizeof(void *)))
#define PCH_FREE(A, P) ((void)0)

#define PCH_DS_IMPLEMENTATION
#include "pch_ds.h"

#define TOTAL_INSTRUCTIONS 16
#define TOTAL_REGISTERS 6

typedef long State[TOTAL_REGISTERS];

void addr(long *state, long a, long b, long c)
{
    state[c] = state[a] + state[b];
}

/* addi (add immediate) stores longo register C the result of adding register A and value B. */
void addi(long *state, long a, long b, long c)
{
    state[c] = state[a] + b;
}

/* Multiplication: */

/* mulr (multiply register) stores longo register C the result of multiplying register A and register B. */
void mulr(long *state, long a, long b, long c)
{
    state[c] = state[a] * state[b];
}

/* muli (multiply immediate) stores longo register C the result of multiplying register A and value B. */
void muli(long *state, long a, long b, long c)
{
    state[c] = state[a] * b;
}

/* Bitwise AND: */

/* banr (bitwise AND register) stores longo register C the result of the bitwise AND of register A and register B. */
void banr(long *state, long a, long b, long c)
{
    state[c] = state[a] & state[b];
}
/* bani (bitwise AND immediate) stores longo register C the result of the bitwise AND of register A and value B. */
void bani(long *state, long a, long b, long c)
{
    state[c] = state[a] & b;
}

/* Bitwise OR: */

/* borr (bitwise OR register) stores longo register C the result of the bitwise OR of register A and register B. */
void borr(long *state, long a, long b, long c)
{
    state[c] = state[a] | state[b];
}
/* bori (bitwise OR immediate) stores longo register C the result of the bitwise OR of register A and value B. */
void bori(long *state, long a, long b, long c)
{
    state[c] = state[a] | b;
}

/* Assignment: */

/* setr (set register) copies the contents of register A longo register C. (Input B is ignored.) */
void setr(long *state, long a, long b, long c)
{
    (void)b;
    state[c] = state[a];
}
/* seti (set immediate) stores value A longo register C. (Input B is ignored.) */
void seti(long *state, long a, long b, long c)
{
    (void)b;
    state[c] = a;
}

/* Greater-than testing: */

/* gtir (greater-than immediate/register) sets register C to 1 if value A is greater than register B. Otherwise,
 * register C is set to 0. */
void gtir(long *state, long a, long b, long c)
{
    state[c] = a > state[b];
}

/* gtri (greater-than register/immediate) sets register C to 1 if register A is greater than value B. Otherwise,
 * register C is set to 0. */
void gtri(long *state, long a, long b, long c)
{
    state[c] = state[a] > b;
}

/* gtrr (greater-than register/register) sets register C to 1 if register A is greater than register B. Otherwise,
 * register C is set to 0. */
void gtrr(long *state, long a, long b, long c)
{
    state[c] = state[a] > state[b];
}

/* Equality testing: */

/* eqir (equal immediate/register) sets register C to 1 if value A is equal to register B. Otherwise, register C is set
 * to 0. */
void eqir(long *state, long a, long b, long c)
{
    state[c] = a == state[b];
}
/* eqri (equal register/immediate) sets register C to 1 if register A is equal to value B. Otherwise, register C is set
 * to 0. */
void eqri(long *state, long a, long b, long c)
{
    state[c] = state[a] == b;
}
/* eqrr (equal register/register) sets register C to 1 if register A is equal to register B. Otherwise, register C is
 * set to 0. */
void eqrr(long *state, long a, long b, long c)
{
    state[c] = state[a] == state[b];
}

typedef void (*Operation)(long *, long, long, long);

typedef struct
{
    char *name;
    Operation fn;
} FnTable;

const FnTable INSTRUCTION_TABLE[TOTAL_INSTRUCTIONS] = {
    {"addr", &addr}, {"addi", &addi}, {"mulr", &mulr}, {"muli", &muli}, {"banr", &banr}, {"bani", &bani},
    {"borr", &borr}, {"bori", &bori}, {"setr", &setr}, {"seti", &seti}, {"gtir", &gtir}, {"gtri", &gtri},
    {"gtrr", &gtrr}, {"eqir", &eqir}, {"eqri", &eqri}, {"eqrr", &eqrr}};

Operation str_to_fn(char *fn_name)
{
    size_t idx = 0;
    for (idx = 0; idx < TOTAL_INSTRUCTIONS; ++idx)
    {
        if (strncmp(INSTRUCTION_TABLE[idx].name, fn_name, 4) == 0)
        {
            return INSTRUCTION_TABLE[idx].fn;
        }
    }
    return NULL;
}

/* Problem-specific data structures */
typedef struct
{
    Operation fn;
    long r1, r2, r3;
} Instruction;

/* Function prototypes */
static int solve_part1(FILE *file);
static int solve_part2(FILE *file);
static void print_solution(int part1_result, int part2_result, double time_ms);

/* Part 1 implementation */
static int solve_part1(FILE *file)
{
    Arena arena = arena_create(mega_byte); /* 1MB arena */
    char line[256];
    char operation[5];
    long ip = 10;
    State state = {0};
    long r1 = 0, r2 = 0, r3 = 0;
    Instruction *program = NULL;

    arrinit(program, &arena);

    /* Remove this placeholder code and implement your solution */
    while (fgets(line, sizeof(line), file))
    {
        if (sscanf(line, "#ip %ld\n", &ip) == 1)
        {
            /* printf("the instruction is %ld\n", ip); */
            state[ip] = 0;
        }
#if defined(_WIN32)
        else if (sscanf(line, "%4s %ld %ld %ld\n", operation, (unsigned)sizeof(operation), &r1, &r2, &r3) == 4)
#else
        else if (sscanf(line, "%4s %ld %ld %ld\n", operation, &r1, &r2, &r3) == 4)
#endif
        {
            Instruction ins = {0};
            ins.r1 = r1;
            ins.r2 = r2;
            ins.r3 = r3;

            /* printf("%s -> %ld,%ld,%ld\n", operation, r1, r2, r3); */
            ins.fn = str_to_fn(operation);

            arrpush(program, ins);
        }
    }

    /* printf("state[0] %ld\n", state[ip]); */
    {
        size_t idx = 0;

        for (idx = state[ip]; idx < arrlen(program); idx = state[ip] + 1)
        {
            /* if (idx == 1) */
            /* { */
            /*     long d; */

            /*     for (d = 1; d <= state[2]; ++d) */
            /*     { */
            /*         if (state[2] % d == 0) */
            /*         { */
            /*             state[0] += d; */
            /*         } */
            /*     } */

            /*     break; */
            /* } */

            state[ip] = idx;
            /* printf("[%ld, %ld, %ld, %ld, %ld, %ld] -> ", state[0], state[1], state[2], state[3], state[4], state[5]); */
            program[idx].fn(state, program[idx].r1, program[idx].r2, program[idx].r3);
            /* printf("[%ld, %ld, %ld, %ld, %ld, %ld]\n", state[0], state[1], state[2], state[3], state[4], state[5]); */
        }
    }

    arena_destroy(&arena);
    // 978
    return (int)state[0];
}

/* Part 2 implementation */
static int solve_part2(FILE *file)
{
 Arena arena = arena_create(mega_byte); /* 1MB arena */
    char line[256];
    char operation[5];
    long ip = 10;
    State state = {0};
    long r1 = 0, r2 = 0, r3 = 0;
    Instruction *program = NULL;

    arrinit(program, &arena);

    /* Remove this placeholder code and implement your solution */
    while (fgets(line, sizeof(line), file))
    {
        if (sscanf(line, "#ip %ld\n", &ip) == 1)
        {
            /* printf("the instruction is %ld\n", ip); */
            state[ip] = 0;
        }
#if defined(_WIN32)
        else if (sscanf(line, "%4s %ld %ld %ld\n", operation, (unsigned)sizeof(operation), &r1, &r2, &r3) == 4)
#else
        else if (sscanf(line, "%4s %ld %ld %ld\n", operation, &r1, &r2, &r3) == 4)
#endif
            {
            Instruction ins = {0};
            ins.r1 = r1;
            ins.r2 = r2;
            ins.r3 = r3;

            /* printf("%s -> %ld,%ld,%ld\n", operation, r1, r2, r3); */
            ins.fn = str_to_fn(operation);

            arrpush(program, ins);
        }
    }

    /* printf("state[0] %ld\n", state[ip]); */
    {
        size_t idx = 0;
        state[0] = 1;
        for (idx = state[ip]; idx < arrlen(program); idx = state[ip] + 1)
        {
            if (idx == 1)
            {
                long d;

                for (d = 1; d <= state[2]; ++d)
                {
                    if (state[2] % d == 0)
                    {
                        state[0] += d;
                    }
                }

                break;
            }

            state[ip] = idx;
            /* printf("[%ld, %ld, %ld, %ld, %ld, %ld] -> ", state[0], state[1], state[2], state[3], state[4], state[5]); */
            program[idx].fn(state, program[idx].r1, program[idx].r2, program[idx].r3);
            /* printf("[%ld, %ld, %ld, %ld, %ld, %ld]\n", state[0], state[1], state[2], state[3], state[4], state[5]); */
        }
    }

    arena_destroy(&arena);
    // unknown
    return (int)state[0];
}

/* Print formatted solution */
static void print_solution(int part1_result, int part2_result, double time_ms)
{
    printf("=== day_19 Results ===\n");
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
    double time_spent;
    int part1_result, part2_result;

#if defined(_WIN32)
    LARGE_INTEGER frequency, start, end;
    QueryPerformanceFrequency(&frequency);
#else
    struct timeval start, end;
#endif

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
    if (!OPEN_FILE(file, filename, "r"))
    {
        printf("Error: Could not open file '%s'\n", filename);
        return 1;
    }

    /* Solve part 1 */
#if defined(_WIN32)
    QueryPerformanceCounter(&start);
#else
    gettimeofday(&start, NULL);
#endif

    part1_result = solve_part1(file);

    /* Reset file pointer for part 2 */
    rewind(file);

    /* Solve part 2 */
    part2_result = solve_part2(file);

#if defined(_WIN32)
    QueryPerformanceCounter(&end);
    time_spent = (double)(end.QuadPart - start.QuadPart) * 1000.0 / (double)frequency.QuadPart;
#else
    gettimeofday(&end, NULL);
    time_spent = (end.tv_sec - start.tv_sec) * 1000.0;
    time_spent += (end.tv_usec - start.tv_usec) / 1000.0;
#endif

    fclose(file);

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
