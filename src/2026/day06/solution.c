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

// typedef struct Light;

typedef struct {
    int key;
} Edge;

/* Problem-specific data structures */
typedef struct 
{
    int id;
    Edge *e;
} Light;

typedef struct 
{
    int key;
    Light value;
} Lights;

typedef struct {
    int part1;
    int part2;
} Result;

static void disconnect_light(Lights **lights, int id) {
    int saw = bhgeti(*lights, id);
    if (saw >= 0) {
        size_t idx = 0;
        Edge e = {0};
        arrforeach(idx, e, (*lights)[saw].value.e) {
            int se = bhgeti(*lights, e.key);
            if (se >= 0) {
                bhdel((*lights)[se].value.e, id);
            }
        }
        bhdel(*lights, id);
    } else {
        printf("unexpected %d\n", id);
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
    Lights *lights = NULL;
    int id=0;
    int read = 0;

    bhinit(lights, &arena);

    /* TODO: Implement part 1 solution here
     * Example: reading line by line
     * while (fgets(line, sizeof(line), file)) {
     *     // Process each line
     *     // Use sscanf to parse structured data: sscanf(line, "%d %d", &a, &b);
     * }
     *
     * Example: reading integers directly
     * int value;
     * while (fscanf(file, "%d", &value) == 1) {
     *     // Process each integer
     * }
     */

    /* Remove this placeholder code and implement your solution */
    while (fgets(line, sizeof(line), file))
    {
        char *l = line;
        Light light = {0};
        Edge *edges = NULL;
        char c;
        
        while(*l) 
        {
            if (sscanf(l, "%d%c%n", &id, &c, &read) == 2 && c == '-') {
                int saw = bhgeti(lights, id);
                if (saw < 0) {
                    // printf("\nadding new id %d -> ", id);
                    light.id = id;
                    bhinit(edges, &arena);
                } else {
                    // printf("\nupdating id %d -> ", id);
                    light = lights[saw].value;
                    edges  = light.e;
                }

                l += read;
            } else if((sscanf(l, "%d%c%n", &id, &c, &read) == 2 && c ==',') || (sscanf(l, "%d%n", &id, &read) == 1)) {
                int saw = bhgeti(lights, id);
                // printf("with edge %d ", id);
                if (saw < 0) {
                    Light elight = {0};
                    Edge *ec = NULL;
                    bhinit(ec, &arena);
                    bhputs(ec, light.id);
                    elight.id = id;
                    elight.e = ec;
                    // printf("new light with id %d and adding edge %d", id, light.id);
                    bhput(lights, elight.id, elight);
                } else {
                    // printf("updating edge %d adding the light %d", lights[saw].key, light.id);
                    bhputs(lights[saw].value.e, light.id);
                }
                bhputs(edges, id);
                l += read;
            } else {
                ++l;
            }

            light.e = edges;
            bhput(lights, light.id, light);
        }
        // result.part1++;
        // result.part2++;
        // puts(line);
    }

    {
        // size_t idx;
        // Lights l = {0};
        // // disconnect_light(&lights, 8);
        // arrforeach(idx, l, lights) {
        //     size_t i;
        //     printf("id->%d ", l.key);
        //     // printf("len e %lu\n", mlen(l.value.e));
        //     for (i=0; i < mlen(l.value.e); ++i) {
        //         if(i == 0) printf("[");
        //         printf("%d", l.value.e[i].key);
        //         if( i== mlen(l.value.e) - 1) printf("]");
        //         else printf(" ");
        //     }
        //     puts("");
        // }
        // Lights l = {0};
        // Lights l4 = {0};
        // int cl2 = 0;
        int *corners = NULL;
        arrinit(corners, &arena);
        while(mlen(lights) > 4) {
            size_t i = 0;
            // cl4 = 0;
            // select light to remove
            // l = lights[0];
            arrclear(corners);
            for (i = 0; i < mlen(lights); ++i) {
                size_t edges_count = mlen(lights[i].value.e);
                if (edges_count == 2 || edges_count == 1) {
                    arrpush(corners, lights[i].key);
                }
            }
            // remove corners or length 1 connections
            {
                int corid = 0;
                i = 0;
                arrforeach(i, corid, corners) {
                    disconnect_light(&lights, corid);     
                }
            }
            
            if (arrlen(corners) < 4) {
                break;
            }

        }
        // printf("%lu\n", mlen(lights));
        // printf("corners %lu, (%d,%d,%d,%d)\n", arrlen(corners), corners[0], corners[1], corners[2], corners[3]);
        // printf("lights left %lu\n", arrlen(lights));
            
        // arrforeach(idx, l, lights){
            // printf("%d\n",l.value.id);
        // }
        // 1538
        result.part1 = lights[0].key;
    }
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

    printf("part1: %d\npart2: %d\ntime spent: %.3fms\n", result.part1, result.part2, time_spent);
    return 0;
}
