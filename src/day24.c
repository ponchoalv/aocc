#define AOC_IMPLEMENTATION
#include "aoc.h"
#include <stdio.h>
#include <time.h>

#define AREA_MIN 200000000000000
#define AREA_MAX 400000000000000

typedef struct {
    long long x;
    long long y;
    long long z;
    long long speed_x;
    long long speed_y;
    long long speed_z;
} Particle;

typedef struct {
    size_t count;
    size_t capacity;
    Particle *items;
} Particles;

static bool particles_collide_in_area(const Particle *a, const Particle *b);

int main (){
    Arena arena = arena_create(2 * mega_byte);
    Particles particles = {0};

    long long x = 0;
    long long y = 0;
    long long z = 0;

    long long speed_x = 0;
    long long speed_y = 0;
    long long speed_z = 0;

    FILE *fd = fopen("day_24.txt", "r");
    while (fscanf(fd, "%lld, %lld, %lld @ %lld, %lld, %lld\n", &x, &y, &z, &speed_x, &speed_y, &speed_z) != EOF) {
        Particle p = {x, y, z, speed_x, speed_y, speed_z};
        aoc_da_append(&particles, p, &arena);
    }

    clock_t start = clock();
    size_t i,j, count_collisions = 0;
    for (i = 0; i < particles.count; i++) {
        for (j = i + 1; j < particles.count; j++) {
            if (particles_collide_in_area(&particles.items[i], &particles.items[j])) {
                count_collisions++;
            }
        }
    }

    printf("Total collisions: %zu\n", count_collisions);
    clock_t end = clock();
    double time_spent = (double)(end - start) * 1000 / CLOCKS_PER_SEC;
    printf("Time spent checking collisions: %f ms\n", time_spent);
    arena_destroy(&arena);
    fclose(fd);
    return 0;
}

static bool particles_collide_in_area(const Particle *a, const Particle *b) {
    /* t is the time for particle A to reach the collision point */
    /* s is the time for particle B to reach the collision point */
    double t, s;

    double x, y;

    t = (-1 * (b->x  - a->x)*b->speed_y + b->speed_x * (b->y - a->y)) / (double)(-1 * a->speed_x * b->speed_y + b->speed_x * a->speed_y);

    s = (a->speed_x*(b->y - a->y) - a->speed_y*(b->x - a->x)) / (double)(-1 * a->speed_x * b->speed_y + b->speed_x * a->speed_y);

    
    x = a->x + a->speed_x * t;
    y = a->y + a->speed_y * t;
    #ifdef NDEBUG
    printf("a={%lld, %lld} b={%lld, %lld} t=%f, s=%f, collision_point={%f, %f}\n", a->x, a->y, b->x, b->y, t, s, x, y);
    #endif

    return (t >= 0 && s >= 0) && (x >= AREA_MIN && x <= AREA_MAX) && (y >= AREA_MIN && y <= AREA_MAX);
}