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
    char *seed;
    size_t start, length;
} Seed;

typedef struct {
    char* part1;
    char* part2;
} Result;

// static int aparece_al_final(const char *pass, size_t antes, const char *target,
//                             size_t apariciones[2], size_t *cantidad)
// {
//     size_t total = arrlen(pass);
//     size_t k = strlen(target);
//     size_t limite, j;

//     if (k == 0 || total < k) return 0;

//     limite = antes >= k ? antes - k + 1 : 1;
//     for (j = total - k + 1; j > limite; --j) {
//         size_t inicio = j - 1;
//         if (memcmp(pass + inicio, target, k) == 0) {
//             apariciones[(*cantidad)++] = inicio;
//             if (*cantidad == 2) return 1;
//         }
//     }
//     return 0;
// }

// https://es.wikipedia.org/wiki/N%C3%BAmero_triangular
static uint64_t triangular(uint64_t n)
{
   return n * (n + 1) / 2;
}

static uint64_t nfor(uint64_t q)
{
   uint64_t lo = 1, hi = 1;

   while (triangular(hi) < q)
       hi *= 2;

   while (lo < hi) {
       uint64_t mid = lo + (hi - lo) / 2;
       if (triangular(mid) < q)
           lo = mid + 1;
       else
           hi = mid;
   }

   return lo;
}

/* Function prototypes */
static Result solve(FILE *file);

/* Part 1 implementation */
static Result solve(FILE *file)
{
    PchArena arena = {0};
    Result result = {0};
    char line[256];
    char dictionary[20];
    Seed seed = {0};
    size_t val = 0;
    char *pass = NULL;
    int N=1;

    arrinit(pass, &arena);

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
        if(sscanf(line, "Seed: %10s", dictionary) == 1) {
            seed.seed = strdup(dictionary);
        } else if (sscanf(line, "Password start: %lu", &val) == 1) {
            seed.start = val;
        } else if (sscanf(line, "Password length: %lu", &val) == 1) {
            seed.length = val;
        }
    }

    arrpushn(pass, seed.seed, strlen(seed.seed));

    do {
        int i = 0;
        for (i = (2*N)-2; i >= N-1; --i) {
            arrpush(pass, pass[i]);
        }
        ++N;
    } while(arrlen(pass) <= seed.start + seed.length);

    arrpush(pass, '\0');
    pass[seed.start+seed.length-1] = '\0';
    printf("pass: %s\n", pass+seed.start-1);
    // printf("pass: %s\n", pass);

    printf("seed: '%s', start: %lu, length: %lu\n", seed.seed, seed.start, seed.length);

    result.part1 = strdup(pass+seed.start-1);
    arrclear(pass);
    {
        size_t pass_start = seed.start + 100000000000000;
        size_t seed_len = (size_t)strlen(seed.seed);

        while(arrlen(pass) < seed.length) {
            size_t pos = pass_start;

            while (pos > seed_len) {
               uint64_t q = pos - seed_len;
               uint64_t n = nfor(q);
               uint64_t d = q - triangular(n - 1) - 1;
               pos = 2 * n - 1 - d;  /* posición de origen, desde 1 */
            }

            arrpush(pass, seed.seed[pos - 1]);
            pass_start++;
        }

        arrpush(pass, '\0');
        result.part2 = strdup(pass);
    }
    // {
    //     size_t apariciones[2];
    //     size_t cantidad = 0;
    //     const int max_bloques = 10000;

    //     arrclear(pass);
    //     arrpushn(pass, seed.seed, strlen(seed.seed));
    //     N = 1;
    //     do {
    //         size_t antes = arrlen(pass);
    //         int i;
    //         for (i = (2 * N) - 2; i >= N - 1; --i) {
    //             char c = pass[i];
    //             arrpush(pass, c);
    //         }
    //         if (aparece_al_final(pass, antes, seed.seed, apariciones, &cantidad)) break;
    //     } while (++N <= max_bloques);

    //     printf("Seed matches (excluding the original): %lu\n", (unsigned long)cantidad);
    //     if (cantidad >= 1) {
    //         printf("First match at %lu\n", (unsigned long)(apariciones[0] + 1));
    //     }
    //     if (cantidad == 2) printf("Second match at %lu\n", (unsigned long)(apariciones[1] + 1));
    // }


    //             printf("pass: %s\n", pass);
    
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

    printf("part1: %s\npart2: %s\ntime spent: %.3fms\n", result.part1,
           result.part2 ? result.part2 : "pending", time_spent);
    return 0;
}
