#include <stdio.h>

#define ARENA_IMPLEMENTATION
#include "arena.h"

/* if we want to keep some structs in the the (global) heap and other in our
 * arena the user should decide */
#define PCH_REALLOC(A, P, N) (A) == NULL ? realloc(P, N) : arena_realloc(A, P, N, sizeof(void *))
#define PCH_FREE(A, P) (A) == NULL ? free(P) : ((void)0)

#define PCH_DS_IMPLEMENTATION
#include "pch_ds.h"

#define STBDS_NO_SHORT_NAMES
#define STB_DS_IMPLEMENTATION
#include "stb_ds.h"

typedef struct Point
{
    int x;
    int y;
} Point;

typedef struct Map
{
    Point key;
    int value;
} Map;

typedef struct MapStr
{
    char *key;
    int value;
} MapStr;

typedef struct SetStr
{
    char *key;
} SetStr;

typedef struct PointSet
{
    Point key;
} PointSet;

typedef char **StringArray;
typedef Point *Points;
typedef int *Numbers;

/* need to write proper tests */
int main(void)
{
    Map *map = NULL;
    MapStr *mapstr = NULL;
    StringArray strarr = NULL;
    StringArray sfromslice = NULL;
    MapStr *valueMapStr = NULL;
    Map *valueMap = NULL;
    SetStr *sets = NULL;
    PointSet *points = NULL;
    char *poped;
    Arena arena = arena_create(mega_byte * 1);
    Points ps = NULL;
    Point p = {0};
    Point p2 = {0};
    int x = 0, y = 0;
    char *something = NULL;
    Numbers ring = NULL;
    int val;

    size_t i = 0;
    pch_slice slice;

    arrinit(strarr, &arena);
    rinit(ring, &arena);
    arrsetcap(strarr, 2048);
    arrsetcap(ps, 100);

    p.x = 2;
    p.y = 4;

    p2.x = 2;
    p2.y = 4;
    printf("hashed 1 %zu\n", pch_hash_bytes_fast(&p, sizeof(p)));
    printf("hashed 2 %zu\n", pch_hash_bytes_fast(&p, sizeof(p2)));

    bhinit(points, &arena);

    bhputs(points, p);
    p.x = 5;
    bhputs(points, p);
    p.y = 2;
    bhputs(points, p);

    p.x = 1;
    bhputs(points, p);

    val = bhgeti(points, p);
    assert(val != -1);

    p.x = 5;
    val = bhgeti(points, p);
    assert(val != -1);

    p.x = 5;
    p.y = 4;
    val = bhgeti(points, p);
    assert(val != -1);

    p.x = 2;
    p.y = 4;
    val = bhgeti(points, p);
    assert(val != -1);

    p.x = 100;
    p.y = 200;
    val = bhgeti(points, p);
    assert(val == -1);

    // stbds_hmput(map, p, 1);

    // stbds_hmput(map, p, 23);

    shinit(sets, &arena);

    shputs(sets, "hola");
    shputs(sets, "chau");
    shputs(sets, "pepe");

    val = shgeti(sets, "hola");
    assert(val != -1);

    val = shgeti(sets, "chau");
    assert(val != -1);

    val = shgeti(sets, "pepe");
    assert(val != -1);

    val = shgeti(sets, "notexists");
    assert(val == -1);

    printf("does hola exists: %s\n", shgeti(sets, "hola") == -1 ? "no" : "yes");
    printf("does chau exists: %s\n", shgeti(sets, "chau") == -1 ? "no" : "yes");
    printf("does pepe exists: %s\n", shgeti(sets, "pepe") == -1 ? "no" : "yes");
    printf("does notexists exists?  %s\n", shgeti(sets, "notexists") == -1 ? "no" : "yes");

    bhinit(map, &arena);

    if ((val = bhget(map, p)) && mfok(map))
    {
        printf("shouldn't print value in p %d\n", val);
    }
    else
    {
        printf("not found on empty map\n");
    }

    bhput(map, p, 55);
    p2.x = 3;
    p2.y = 4;
    bhput(map, p2, 35);

    // printf("founded %d\n",
    //        pch_is_key_equal(map, &p2, sizeof(*map), sizeof(p), 0, 0));
    // p.x = 4;

    if ((val = bhget(map, p)) && mfok(map))
    {
        printf("value in p %d\n", val);
    }

    p.x = 45;
    if ((val = bhget(map, p)) && mfok(map))
    {
        printf("shouldn't print value in p %d\n", val);
    }
    else
    {
        printf("not found\n");
    }

    if ((val = bhget(map, p2)) && mfok(map))
    {
        printf("value in p2 %d\n", val);
    }

    valueMap = bhgetp(map, p2);
    printf("the result was %s and the got is key (%d,%d) and value %d and map len is %zu\n",
           mfok(map) ? "found" : "not found", valueMap->key.x, valueMap->key.y, valueMap->value, mlen(map));

    val = bhdel(map, p2);
    if (val)
    {
        printf("key p2 was removed from the map\n");
        printf("now the map len is %zu\n", mlen(map));
    }
    else
    {
        printf("failed to removed the key\n");
        printf("now the map len is %zu\n", mlen(map));
    }

    mclear(map);
    if ((val = bhget(map, p2)) && mfok(map))
    {
        printf("value in p2 %d\n", val);
    }
    else
    {
        printf("not found\n");
    }

    shinit(mapstr, &arena);

    shput(mapstr, "hola", 1);
    shput(mapstr, "hola", 3);
    shput(mapstr, "chau", 5);
    something = strdup("hola");

    printf("value in hola p %d\n", shget(mapstr, "hola"));
    printf("value in chaus p %d\n", shget(mapstr, "chau"));
    printf("value in chaus p %d\n", shget(mapstr, something));

    mclear(mapstr);
    printf("the map len is %zu\n", mlen(mapstr));
    if ((val = shget(mapstr, "hola")) && mfok(mapstr))
    {
        printf("value in hola p %d\n", val);
    }
    else
    {
        printf("not found\n");
    }

    shput(mapstr, "hola", 455);
    if ((val = shget(mapstr, "hola")) && mfok(mapstr))
    {
        printf("value in hola p %d\n", val);
    }
    else
    {
        printf("not found\n");
    }

    // shput(mapstr, "chau", 2223);
    shput(mapstr, "pepitos", 23);
    valueMapStr = shgetp(mapstr, "pepitos");
    printf("the result was %s and the got is key %s and value %d\n", mfok(mapstr) ? "found" : "not found",
           valueMapStr->key, valueMapStr->value);

    val = shdel(mapstr, "pepito");
    if (val)
    {
        printf("key pepito was removed from the map\n");
        printf("now the map len is %zu\n", mlen(mapstr));
    }
    else
    {
        printf("failed to removed the key\n");
        printf("now the map len is %zu\n", mlen(mapstr));
    }

    val = shdel(mapstr, "hola");

    if (val)
    {
        printf("key hola was removed from the map\n");
        printf("now the map len is %zu\n", mlen(mapstr));
    }
    else
    {
        printf("failed to removed the key\n");
        printf("now the map len is %zu\n", mlen(mapstr));
    }

    // printf("value in chaus p %d\n", shget(mapstr, "chau"));
    // printf("value in chaus p %d\n", shget(mapstr, something));

    p.x = 2;
    p.y = 5;
    p.x = 2;
    p.y = 5;

    printf("hashed 3 %zu\n", pch_hash_bytes_fast(&p, sizeof(p)));
    printf("hashed 3 %zu\n", pch_hash_bytes_fast(&p, sizeof(p2)));

    // stbds_hmput(map, p, 22);
    // stbds_hmput(map, p2, 223);

    printf("hashed string 1 %zu\n", pch_hash_string_fast("pepe"));
    printf("hashed string 2 %zu\n", pch_hash_string_fast("pepe"));
    printf("hashed string 3 %zu\n", pch_hash_string_fast(strdup("pepe")));

    // for (i = 0; (long)i < stbds_hmlen(map); i++) {
    //   printf("the value at (%d,%d), is %d\n", map[i].key.x, map[i].key.y,
    //          map[i].value);
    // }

    printf("is ring empty? %s\n", rempty(ring) ? "true" : "false");
    printf("tail is %zu and len is %zu\n", rtail(ring), rlen(ring));
    val = renq(ring, 1);
    printf("tail is %zu with value %d and len is %zu\n", rtail(ring), val, rlen(ring));
    val = renq(ring, 2);
    printf("tail is %zu and with value %d len is %zu\n", rtail(ring), val, rlen(ring));
    val = renq(ring, 3);
    printf("tail is %zu and with value %d len is %zu\n", rtail(ring), val, rlen(ring));
    val = renq(ring, 4);
    printf("tail is %zu and with value %d len is %zu\n", rtail(ring), val, rlen(ring));
    printf("is ring empty? %s\n", rempty(ring) ? "true" : "false");
    printf("is ring full? %s\n", rfull(ring) ? "true" : "false");
    printf("rhead is %zu\n", rhead(ring));
    val = rdeq(ring);
    printf("rhead is %zu and val is %d and len is %zu\n", rhead(ring), val, rlen(ring));
    val = rdeq(ring);
    printf("rhead is %zu and val is %d and len is %zu\n", rhead(ring), val, rlen(ring));
    val = rdeq(ring);
    printf("rhead is %zu and val is %d and len is %zu\n", rhead(ring), val, rlen(ring));
    val = rdeq(ring);
    printf("rhead is %zu and val is %d and len is %zu\n", rhead(ring), val, rlen(ring));
    printf("is ring empty? %s\n", rempty(ring) ? "true" : "false");
    renq(ring, 1);
    printf("tail is %zu and len is %zu\n", rtail(ring), rlen(ring));
    renq(ring, 2);
    printf("tail is %zu and len is %zu\n", rtail(ring), rlen(ring));
    renq(ring, 3);
    printf("tail is %zu and len is %zu\n", rtail(ring), rlen(ring));
    renq(ring, 4);
    printf("tail is %zu and len is %zu\n", rtail(ring), rlen(ring));
    printf("is ring empty? %s\n", rempty(ring) ? "true" : "false");
    printf("is ring full? %s\n", rfull(ring) ? "true" : "false");
    rsetcap(ring, 128);
    printf("is ring full? %s\n", rfull(ring) ? "true" : "false");
    printf("rhead is %zu\n", rhead(ring));
    val = rdeq(ring);
    printf("rhead is %zu and val is %d and len is %zu\n", rhead(ring), val, rlen(ring));
    val = rdeq(ring);
    printf("rhead is %zu and val is %d and len is %zu\n", rhead(ring), val, rlen(ring));
    val = rdeq(ring);
    printf("rhead is %zu and val is %d and len is %zu\n", rhead(ring), val, rlen(ring));
    val = rdeq(ring);
    printf("rhead is %zu and val is %d and len is %zu\n", rhead(ring), val, rlen(ring));
    renq(ring, 8);
    printf("tail is %zu and len is %zu\n", rtail(ring), rlen(ring));
    renq(ring, 9);
    printf("tail is %zu and len is %zu\n", rtail(ring), rlen(ring));
    renq(ring, 5);
    printf("tail is %zu and len is %zu\n", rtail(ring), rlen(ring));
    renq(ring, 6);
    printf("tail is %zu and len is %zu\n", rtail(ring), rlen(ring));
    renq(ring, 7);

    val = rdeq(ring);
    printf("rhead is %zu and val is %d and len is %zu\n", rhead(ring), val, rlen(ring));
    val = rdeq(ring);
    printf("rhead is %zu and val is %d and len is %zu\n", rhead(ring), val, rlen(ring));
    val = rdeq(ring);
    printf("rhead is %zu and val is %d and len is %zu\n", rhead(ring), val, rlen(ring));
    val = rdeq(ring);
    printf("rhead is %zu and val is %d and len is %zu\n", rhead(ring), val, rlen(ring));
    val = rdeq(ring);
    printf("rhead is %zu and val is %d and len is %zu\n", rhead(ring), val, rlen(ring));
    printf("is ring empty? %s\n", rempty(ring) ? "true" : "false");
    // val = rdeq(ring);
    // printf("rhead is %zu and val is %d and len is %zu\n", rhead(ring), val, rlen(ring));
    // printf("is ring empty? %s\n", rempty(ring) ? "true" : "false");
    // val = rdeq(ring);
    // printf("rhead is %zu and val is %d and len is %zu\n", rhead(ring), val, rlen(ring));

    printf("is ring empty? %s\n", rempty(ring) ? "true" : "false");

    val = renq(ring, 1);
    printf("tail is %zu with value %d and len is %zu\n", rtail(ring), val, rlen(ring));
    val = renq(ring, 2);
    printf("tail is %zu and with value %d len is %zu\n", rtail(ring), val, rlen(ring));
    val = renq(ring, 3);
    printf("tail is %zu and with value %d len is %zu\n", rtail(ring), val, rlen(ring));

    val = rdeq(ring);
    printf("rhead is %zu and val is %d and len is %zu\n", rhead(ring), val, rlen(ring));
    val = rdeq(ring);
    printf("rhead is %zu and val is %d and len is %zu\n", rhead(ring), val, rlen(ring));
    val = rdeq(ring);
    printf("rhead is %zu and val is %d and len is %zu\n", rhead(ring), val, rlen(ring));

    printf("is ring empty? %s\n", rempty(ring) ? "true" : "false");
    for (i = 0; i < 512; i++)
    {
        val = renq(ring, i);
        printf("tail is %zu and with value %d len is %zu\n", rtail(ring), val, rlen(ring));
    }

    for (i = 0; i < 256; i++)
    {
        val = rdeq(ring);
        printf("head is %zu and with value %d len is %zu\n", rhead(ring), val, rlen(ring));
    }

    rclear(ring);

    for (i = 6000; i < 6512; i++)
    {
        val = renq(ring, i);
        printf("tail is %zu and with value %d len is %zu\n", rtail(ring), val, rlen(ring));
    }

    for (i = 0; !rempty(ring); i++)
    {
        val = rdeq(ring);
        printf("head is %zu and with value %d len is %zu\n", rhead(ring), val, rlen(ring));
    }

    // val = rdeq(ring);
    // printf("rhead is %zu and val is %d\n", rhead(ring), val);
    printf("the tail is %zu, and the head is %zu\n", rhead(ring), rtail(ring));
    // printf("hslen, %zu\n", shlen(map));
    printf("arrlen, %zu\n", arrlen(strarr));

    arrpush(strarr, "one");
    arrpush(strarr, "two");
    arrpush(strarr, "three");
    arrpush(strarr, "four");
    arrpush(strarr, "five");
    arrpush(strarr, "six");
    arrpush(strarr, "seven");

    printf("arrlen, %zu\n", arrlen(strarr));
    // slice = arrtoslicer(strarr, 2);
    slice = arrtoslice(strarr, 2, 3);

    for (i = 0; i < slice.count; i++)
    {
        printf("the value at %zu is %s\n", i, ((char **)slice.items)[i]);
    }

    sliceforeach(i, poped, slice, char *)
    {
        printf("the value at foreach %zu is %s\n", i, poped);
    }

    // slicetoarr(slice, sfromslice, &arena);
    slicetoarr(slice, sfromslice, NULL);
    arrforeach(i, poped, sfromslice)
    {
        printf("the value in the da from slice at %zu is %s\n", i, poped);
    }

    // arrclone(strarr, sfromslice, &arena);
    arrclone(strarr, sfromslice, NULL);
    arrforeach(i, poped, sfromslice)
    {
        printf("the value in the cloned da at %zu is %s\n", i, poped);
    }

    for (x = 0; x < 10; x++)
    {
        for (y = 0; y < 10; y++)
        {
            p.x = x;
            p.y = y;
            arrpush(ps, p);
        }
    }

    printf("point arrlen, %zu\n", arrlen(ps));

    // for (i = 0; i < arrlen(ps); i++) {
    //   printf("the point at %zu is (%d, %d)\n", i, ps[i].x, ps[i].y);
    // }

    // arrforeach(i, p, ps) {
    //   printf("the point at %zu is (%d, %d)\n", i, p.x, p.y);
    // }

    for (i = 0; i < arrlen(strarr); i++)
    {
        printf("the value at %zu is: %s\n", i, strarr[i]);
        if (i == 2)
        {
            arrreplace(strarr, i, "pepitoooo", poped);
        }
    }

    printf("replaced value at 2 is: %s\n", poped);

    poped = arrpop(strarr);
    printf("poped value is: %s\n", poped);

    arrforeach(i, poped, strarr)
    {
        printf("the value at %zu is: %s\n", i, poped);
    }

    arrshift(strarr, poped);
    printf("shifted value is: %s\n", poped);
    arrforeach(i, poped, strarr)
    {
        printf("the value at %zu is: %s\n", i, poped);
    }

    printf("the value to insert is: %s\n", "pepe");
    poped = arrinsat(strarr, arrlen(strarr) - 4, "pepe");
    printf("the value that was in the position we inserted: %s\n", poped);
    arrforeach(i, poped, strarr)
    {
        printf("the value at %zu is: %s\n", i, poped);
    }

    // shput(map, "one", 1);
    // shput(map, "two", 1);
    // shput(map, "three", 1);

    // printf("hslen, %zu\n", shlen(map));

    // printf("value for one is : %d\n", shget(map, "one"));

    // shfree(map);
    arrfree(strarr);
    arrfree(ps);
    arena_destroy(&arena);
    return 0;
}
