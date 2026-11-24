#ifndef _H_ELF_MACHINE_
#define _H_ELF_MACHINE_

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

const FnTable INSTRUCTION_TABLE[TOTAL_INSTRUCTIONS] = {{"addr", addr}, {"addi", addi}, {"mulr", mulr}, {"muli", muli},
                                                       {"banr", banr}, {"bani", bani}, {"borr", borr}, {"bori", bori},
                                                       {"setr", setr}, {"seti", seti}, {"gtir", gtir}, {"gtri", gtri},
                                                       {"gtrr", gtrr}, {"eqir", eqir}, {"eqri", eqri}, {"eqrr", eqrr}};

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

#endif // _H_ELF_MACHINE_
