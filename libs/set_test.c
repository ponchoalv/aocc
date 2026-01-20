#include <stdio.h>

#define ARENA_IMPLEMENTATION
#include "arena.h"

#define PCH_REALLOC(A, P, N) (A) == NULL ? realloc(P, N) : arena_realloc(A, P, N, sizeof(void *))
#define PCH_FREE(A, P) (A) == NULL ? free(P) : ((void)0)

#define PCH_DS_IMPLEMENTATION
#include "pch_ds.h"

typedef struct Vec2
{
    int x;
    int y;
} Vec2;

typedef struct Kart
{
    Vec2 pos;
    int dir; // 0 1 2 3 -> up right down left
    int t;   // (turn) 0 -> counter-clockwise, 1-> continue, 2->clockwise
} Kart;

typedef struct Visited
{
    Vec2 key;
} Visited;

int main(void)
{
    Arena arena = arena_create(mega_byte);
    Visited *set = NULL;
    Kart *karts = NULL;
    int i = 0, j = 0;
    int found = 0;
    Vec2 p = {0};

    arrinit(karts, &arena);
    bhinit(set, &arena);

    for (i = 0; i < 10; i++)
    {
        for (j = 0; j < 10; j++)
        {
            Kart kart = {0};
            Vec2 p = {0};
            kart.pos.x = j;
            kart.pos.y = i;
            kart.dir = i * j & 3;
            p.x = kart.pos.x;
            p.y = kart.pos.y;
            arrpush(karts, kart);
            bhputs(set, p);
        }
    }
    p.x = 2;
    p.y = 5;
    found = bhgeti(set, p);
    printf("(%d,%d) -> %d\n", set[found].key.x, set[found].key.y, found);

    for (i = 0; i < 10; i++)
    {
        for (j = 2; j < 10; j++)
        {
            Vec2 p = {0};
            int val = 0;
            p.x = j;
            p.y = i;
            found = bhgeti(set, p);
            if (found > -1)
            {

                printf("found print: (%d,%d) -> %d\n", set[found].key.x, set[found].key.y, found);
            }
            val = bhdel(set, p);
            printf("value removed %d: (%d,%d)\n", val, p.x, p.y);
            found = bhgeti(set, p);
            if (found > -1)
            {

                printf("this shouldn't print: (%d,%d) -> %d\n", set[found].key.x, set[found].key.y, found);
            }
        }
    }

    for (i = 0; i < (int)arrlen(set); i++)
    {
        printf("(%d,%d)\n", set[i].key.x, set[i].key.y);
    }

    for (i = 0; i < 10; i++)
    {
        for (j = 2; j < 10; j++)
        {
            Vec2 p = {0};
            int val = 0;
            p.x = j;
            p.y = i;
            bhputs(set, p);
            printf("value removed %d: (%d,%d)\n", val, p.x, p.y);
            found = bhgeti(set, p);
            if (found > -1)
            {

                printf("this should print: (%d,%d) -> %d\n", set[found].key.x, set[found].key.y, found);
            }
            else
            {
                printf("this should never be printed\n");
            }
        }
    }

    printf("this should be a 100:\n");
    for (i = 0; i < (int)arrlen(set); i++)
    {
        printf("(%d,%d)\n", set[i].key.x, set[i].key.y);
    }

    return 0;
}
