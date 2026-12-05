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

/* Problem-specific data structures */
typedef struct
{
    /* TODO: Define your data structure here */
    int placeholder;
} ProblemData;

typedef enum {
    OPT_NONE = 0,
    OPT_APP,
    OPT_MUL,
    OPT_DIV,
    OPT_REP,
    OPT_OCT,
    OPT_BKS
} OperationType;

typedef struct {
    uint8_t type;
    int64_t val[2];
    int id;
    int count;
} Operation;

typedef struct {
    int64_t part1;
    int part2;
} Result;

typedef struct {
    int64_t key;
} Seen;

uint64_t to_octal_u64(uint64_t n) {
    uint64_t octal = 0;
    uint64_t place = 1;

    while (n > 0) {
        octal += (n % 8) * place;
        n /= 8;
        place *= 10;
    }
    return octal;
}

uint64_t replace_digit(uint64_t n, uint64_t from, uint64_t to) {
    uint64_t result = 0;
    uint64_t place = 1;

    if (n == 0) {
        return (from == 0) ? to : 0;
    }

    while (n > 0) {
        uint64_t digit = n % 10;
        if (digit == from) {
            digit = to;
        }
        result += digit * place;
        place *= 10;
        n /= 10;
    }

    return result;
}

static void apply(Operation *op, int64_t *state) {
    switch(op->type) {
        case OPT_NONE: 
            return;
            break;
        case OPT_APP:
            if (*state == 0) {
                // printf("setting %lld because state is (0) %lld\n", op->val[0], *state);    
                *state = op->val[0];
                // printf("state now is %lld\n", *state);
                return;
            } else {
                *state *= 10;
                *state += op->val[0];
            }
            return;
            break;
        case OPT_MUL:
            *state *= op->val[0];
            return;
            break;
        case OPT_DIV:
            // printf("HOLA 123applying div to %lld by %lld\n", *state, op->val[0]);
            *state /= op->val[0];
            break;
            return;
        case OPT_REP:
            *state = replace_digit(*state, op->val[0], op->val[1]);
            break;
        case OPT_OCT:
            *state = to_octal_u64(*state);
            break;
        case OPT_BKS:
            *state /= 10;
            break;
    }
}

/* Function prototypes */
static Result solve(FILE *file);

/* Part 1 implementation */
static Result solve(FILE *file)
{
    PchArena arena = {0};
    Result result = {0};
    char line[256];
    char *original_line;
    int val = 0;
    int val2 = 0;
    Operation *ops = NULL;
    int read;
    char strop[5] = {0};
    Operation opn = {0};
    int id = 1;

    opn.type = OPT_NONE;
    opn.id = 0;

    arrinit(ops, &arena);


    // TODO: Implement part 1 solution here
    // Example: reading line by line
    fgets(line, sizeof(line), file);
    
    // first only numbers
    original_line = line;
    
    // printf("%s\n", original_line);
    // first scan numbers (OPT_APP)
    while(*original_line != '\0')
    {
        if (sscanf(original_line, "[%d->%d]%n", &val, &val2, &read) == 2) {
            Operation op = {0};
            op.type = OPT_REP;
            op.val[0] = (int64_t)val; 
            op.val[1] = (int64_t)val2; 
            op.count = 2;
            op.id = id++;
            arrpush(ops, op);
            original_line += read;
        } else if (sscanf(original_line, "[/%d]%n", &val,&read) == 1) {
            Operation op = {0};
            op.type = OPT_DIV;
            op.val[0] = (int64_t)val; 
            op.count = 1;
            op.id = id++;
            arrpush(ops, op);
            original_line += read;
        } else if (sscanf(original_line, "[*%d]%n", &val,&read) == 1) {
            Operation op = {0};
            op.type = OPT_MUL;
            op.val[0] = (int64_t)val; 
            op.count = 1;
            op.id = id++;
            arrpush(ops, op);
            original_line += read;
        } else if(sscanf(original_line, "[%d]%n", &val, &read) == 1) {
            Operation op = {0};
            op.type = OPT_APP;
            op.val[0] = (int64_t)val;
            op.count = 1;
            op.id = id++;
            arrpush(ops, op);
            original_line += read;
        } else if (sscanf(original_line, "[%4[^]]]%n", strop,&read) == 1) {
            if (strcmp(strop, "bksp") == 0) {
                Operation op = {0};
                op.type = OPT_BKS;
                op.count = 0;
                op.id = id++;
                arrpush(ops, op);
                original_line += read;
            } else if (strcmp(strop, "oct") == 0) {
                Operation op = {0};
                op.type = OPT_OCT;
                op.count = 0;
                op.id = id++;
                arrpush(ops, op);
                original_line += read;
            } else {
                puts("unexpected");
                original_line++;
            }
        } else {
            original_line++;
        }
    }

    arrpush(ops, opn);
    {
        // int64_t state = 0;
        int i, j, k;
        int len = arrlen(ops);
        int saw = 0;
        // int seen[6][6][6] = {0};
        Seen *seen = NULL;
        bhinit(seen, &arena);

        // printf("%d\n", len);


        for (i = 0; i<len; ++i) {
            Operation op1 = ops[i];
            int64_t s1 = 0;
            apply(&op1, &s1);
            for (j=0; j<len; ++j) {
                Operation op2 = ops[j];
                int64_t s2 = s1;
                apply(&op2, &s2);
                for (k = 0; k <len; ++k) {
                    Operation op3 = ops[k];
                    int64_t s3 = s2;
                    apply(&op3, &s3);
                    saw = bhgeti(seen, s3);
                    if (saw < 0) {
                        // if(s3 > 0) printf("%lld\n", s3);
                        result.part1 += s3;
                        bhputs(seen, s3);
                    }
                }
            }
        }
    }

    {
        // // size_t i = 0;
        // // Operation op = {0};
        // int k;
        // for (k = 0; k < arrlen(ops); k++) {
        //     printf("ops[%d]: type=%d, val0=%lld, val1=%lld\n", k, ops[k].type, ops[k].val[0], ops[k].val[1]);
        // }

        // int64_t test = 0; 
        // apply(&ops[0], &test);
        // printf("%lld\n", test);
        // apply(&ops[2], &test);
        // apply(&ops[1], &test);
        // // debería ser 36

        // printf("debe ser 36 %lld\n", test);
    }

    pch_arena_destroy(&arena);
    // p1:25445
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

    printf("part1: %lld\npart2: %d\ntime spent: %.3fms\n", result.part1, result.part2, time_spent);
    return 0;
}
