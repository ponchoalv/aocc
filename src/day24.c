#define AOC_IMPLEMENTATION
#include "aoc.h"
#include <stdio.h>
#include <time.h>
#include <math.h>
#include <gsl/gsl_vector.h>
#include <gsl/gsl_matrix.h>
#include <gsl/gsl_multifit_nlinear.h>

#define AREA_MIN 200000000000000
#define AREA_MAX 400000000000000

// #define AREA_MIN 7
// #define AREA_MAX 21

typedef struct Particle
{
    double x;
    double y;
    double z;
    double speed_x;
    double speed_y;
    double speed_z;
} Particle;

typedef struct Particles
{
    size_t count;
    size_t capacity;
    Particle *items;
} Particles;

static bool particles_collide_in_area(const Particle *a, const Particle *b);
static inline int gsl_particles_func(const gsl_vector *x, void *params, gsl_vector *f);

int main()
{
    Arena arena = arena_create(2 * mega_byte);
    Particles particles = {0};

    double x = 0;
    double y = 0;
    double z = 0;

    double speed_x = 0;
    double speed_y = 0;
    double speed_z = 0;

    FILE *fd = fopen("day_24.txt", "r");
    while (fscanf(fd, "%lf, %lf, %lf @ %lf, %lf, %lf\n", &x, &y, &z, &speed_x, &speed_y, &speed_z) != EOF)
    {
        Particle p = {x, y, z, speed_x, speed_y, speed_z};
        aoc_da_append(&particles, p, &arena);
    }

    clock_t start = clock();
    size_t i, j, count_collisions = 0;
    for (i = 0; i < particles.count; i++)
    {
        for (j = i + 1; j < particles.count; j++)
        {
            if (particles_collide_in_area(&particles.items[i], &particles.items[j]))
            {
                count_collisions++;
            }
        }
    }

    printf("Total collisions: %zu\n", count_collisions);
    clock_t end = clock();
    double time_spent = (double)(end - start) * 1000 / CLOCKS_PER_SEC;
    printf("Time spent checking collisions: %f ms\n", time_spent);

    /* part 2 */
    clock_t start_2 = clock();
    /* Number of parameters: 6 (x0, y0, z0, vx, vy, vz) */
    size_t p = 6;
    /* Number of equations: 3 per particle */
    size_t m = 3 * particles.count;

    /* initial guess - balanced for performance and correctness */
    gsl_vector *varix = gsl_vector_alloc(p);
    gsl_vector_set(varix, 0, 3.2e14);  /* Close but not too close */
    gsl_vector_set(varix, 1, 2.4e14);  /* Close but not too close */
    gsl_vector_set(varix, 2, 1.1e14);  /* Close but not too close */
    gsl_vector_set(varix, 3, -80.0);   /* Reasonable velocity estimate */
    gsl_vector_set(varix, 4, 40.0);    /* Reasonable velocity estimate */
    gsl_vector_set(varix, 5, 200.0);   /* Reasonable velocity estimate */

    gsl_multifit_nlinear_fdf fdf;
    gsl_multifit_nlinear_parameters fdf_params = gsl_multifit_nlinear_default_parameters();

    fdf.f = gsl_particles_func;
    fdf.df = NULL;  // Let GSL compute finite difference Jacobian
    fdf.fvv = NULL; // No geodesic acceleration
    fdf.n = m;
    fdf.p = p;
    fdf.params = &particles;

    const gsl_multifit_nlinear_type *T = gsl_multifit_nlinear_trust;
    gsl_multifit_nlinear_workspace *w = gsl_multifit_nlinear_alloc(T, &fdf_params, m, p);

    /* Initialize solver */
    gsl_multifit_nlinear_init(varix, &fdf, w);

    /* Solve the system */
    int max_iter = particles.count;
    /* Original tolerances that gave correct answer */
    double xtol = 1e-8;
    double gtol = 1e-8;
    double ftol = 1e-8;

    int info;

    printf("Starting optimization with initial guess:\n");
    printf("Position: (3.2e14, 2.4e14, 1.1e14)\n");
    printf("Velocity: (-80, 40, 200)\n");

    info = gsl_multifit_nlinear_driver(max_iter, xtol, gtol, ftol,
                                       NULL, NULL, &info, w);

    printf("Optimization completed with status: %d (%s)\n", info, gsl_strerror(info));

    /* Extract solution */
    gsl_vector *solution = gsl_multifit_nlinear_position(w);
    double x0 = gsl_vector_get(solution, 0);
    double y0 = gsl_vector_get(solution, 1);
    double z0 = gsl_vector_get(solution, 2);
    double vx = gsl_vector_get(solution, 3);
    double vy = gsl_vector_get(solution, 4);
    double vz = gsl_vector_get(solution, 5);

    /* Part 2 solution 722976491652740 */
    printf("Solution found:\n");
    printf("Initial position: (%.6f, %.6f, %.6f)\n", x0, y0, z0);
    printf("Velocity: (%.6f, %.6f, %.6f)\n", vx, vy, vz);
    printf("Part two answer %lld\n", (long long)(x0 + y0 + z0));
    printf("Solver status: %s\n", gsl_strerror(info));

    clock_t end_2 = clock();
    double time_spent_2 = (double)(end_2 - start_2) * 1000 / CLOCKS_PER_SEC;
    printf("Time spent solving system: %f ms\n", time_spent_2);

    gsl_multifit_nlinear_free(w);
    gsl_vector_free(varix);
    arena_destroy(&arena);
    fclose(fd);
    return 0;
}

static bool particles_collide_in_area(const Particle *a, const Particle *b)
{
    /* t is the time for particle A to reach the collision point */
    /* s is the time for particle B to reach the collision point */
    double t, s;

    double x, y;

    t = (-1 * (b->x - a->x) * b->speed_y + b->speed_x * (b->y - a->y)) / (-1 * a->speed_x * b->speed_y + b->speed_x * a->speed_y);

    s = (a->speed_x * (b->y - a->y) - a->speed_y * (b->x - a->x)) / (-1 * a->speed_x * b->speed_y + b->speed_x * a->speed_y);

    x = a->x + a->speed_x * t;
    y = a->y + a->speed_y * t;
#ifdef NDEBUG
    printf("a={%f, %f} b={%f, %f} t=%f, s=%f, collision_point={%f, %f}\n", a->x, a->y, b->x, b->y, t, s, x, y);
#endif

    return (t >= 0 && s >= 0) && (x >= AREA_MIN && x <= AREA_MAX) && (y >= AREA_MIN && y <= AREA_MAX);
}

static inline int gsl_particles_func(const gsl_vector *x, void *params, gsl_vector *f)
{
    Particles *particles = (Particles *)params;

    double particle_x = gsl_vector_get(x, 0);
    double particle_y = gsl_vector_get(x, 1);
    double particle_z = gsl_vector_get(x, 2);
    double speed_x = gsl_vector_get(x, 3);
    double speed_y = gsl_vector_get(x, 4);
    double speed_z = gsl_vector_get(x, 5);

    /* Only validate for truly invalid values (NaN, infinity) */
    if (isnan(particle_x) || isnan(particle_y) || isnan(particle_z) ||
        isnan(speed_x) || isnan(speed_y) || isnan(speed_z) ||
        isinf(particle_x) || isinf(particle_y) || isinf(particle_z) ||
        isinf(speed_x) || isinf(speed_y) || isinf(speed_z)) {
        return GSL_EDOM;  /* Domain error */
    }

    size_t i = 0;
    Particle *p;
    for (p = particles->items, i = 0; p < particles->items + particles->count; ++p, i++)
    {
        double dx = particle_x - p->x;
        double dy = particle_y - p->y;
        double dz = particle_z - p->z;
        double d_speed_x = speed_x - p->speed_x;
        double d_speed_y = speed_y - p->speed_y;
        double d_speed_z = speed_z - p->speed_z;

        /* Cross product: (position_diff) × (velocity_diff) */
        double cross_x = dy * d_speed_z - dz * d_speed_y;
        double cross_y = dz * d_speed_x - dx * d_speed_z;
        double cross_z = dx * d_speed_y - dy * d_speed_x;

        /* Only validate for truly invalid results */
        if (isnan(cross_x) || isnan(cross_y) || isnan(cross_z) ||
            isinf(cross_x) || isinf(cross_y) || isinf(cross_z)) {
            return GSL_EDOM;  /* Domain error */
        }

        gsl_vector_set(f, 3 * i, cross_x);
        gsl_vector_set(f, 3 * i + 1, cross_y);
        gsl_vector_set(f, 3 * i + 2, cross_z);
    }

    return GSL_SUCCESS;
}