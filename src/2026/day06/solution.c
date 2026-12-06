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
    struct {
        int x;
        int y;
    } pos;
    int dA;
    int dB;
} Light;

typedef struct 
{
    int id;
    int distance;
} Node;

// typedef struct
// {
//     Node key;
// } Seen;

typedef struct 
{
    int key;
    Light value;
} Lights;

typedef struct {
    int part1;
    struct {
        int x;
        int y;
    } part2;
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

static int distance_from_to_id(Lights *lights, int from, int to, PchArena *arena) {
    Edge *seen = NULL;
    Node *queue = NULL;
    Node node = {0};

    rinit(queue, arena);
    bhinit(seen, arena);

    node.id = bhget(lights, from).id;
    node.distance = 0;
    bhputs(seen, node.id);
    renq(queue, node);


    while (!rempty(queue)) {
        node = rdeq(queue);

        if(node.id == to) {
            return node.distance;
        }

        {
            size_t idx = 0;
            Edge e = {0};
            int saw = 0;
            arrforeach(idx, e, bhget(lights, node.id).e) {
                Node n = {0};
                n.id = e.key;
                n.distance = node.distance + 1;
                saw = bhgeti(seen, n.id);
                if (saw < 0) {
                    bhputs(seen, n.id);
                    // printf("on %d pushing %d with distance %d\n", node.id, n.id,  n.distance);
                    renq(queue, n);
                }
            }
        }
    }

    return 0;
}

static void parse_lights_grid(char *line, Lights **lights, PchArena *arena) {
        char *l = line;
        Light light = {0};
        Edge *edges = NULL;
        char c;
        int id=0;
        int read = 0;
        
        while(*l) 
        {
            if (sscanf(l, "%d%c%n", &id, &c, &read) == 2 && c == '-') {
                int saw = bhgeti(*lights, id);
                if (saw < 0) {
                    light.id = id;
                    bhinit(edges, arena);
                } else {
                    light = (*lights)[saw].value;
                    edges  = light.e;
                }

                l += read;
            } else if((sscanf(l, "%d%c%n", &id, &c, &read) == 2 && c ==',') || (sscanf(l, "%d%n", &id, &read) == 1)) {
                int saw = bhgeti(*lights, id);
                if (saw < 0) {
                    Light elight = {0};
                    Edge *ec = NULL;
                    bhinit(ec, arena);
                    bhputs(ec, light.id);
                    elight.id = id;
                    elight.e = ec;
                    bhput(*lights, elight.id, elight);
                } else {
                    bhputs((*lights)[saw].value.e, light.id);
                }
                bhputs(edges, id);
                l += read;
            } else {
                ++l;
            }

            light.e = edges;
            bhput(*lights, light.id, light);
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
    Lights *lights2 = NULL;

    bhinit(lights, &arena);
    bhinit(lights2, &arena);


    /* Remove this placeholder code and implement your solution */
    while (fgets(line, sizeof(line), file))
    {
        parse_lights_grid(line, &lights, &arena);
        parse_lights_grid(line, &lights2, &arena);
    }

    // part 1
    {
        int *corners = NULL;
        arrinit(corners, &arena);
        while(mlen(lights) > 1) {
            size_t i = 0;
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
        }
        // 1538
        result.part1 = lights[0].key;
    }

    // part 2
    {
        // find the 4 corners
        // (maybe not) find min path to connect the 4 corners.
        // choose one corner and set it as (0,0)
        // find the path to ID 1, 2 and 3, the distance should be (0,0) -> (47,30): 77, (0,0) -> (29,59): 88, (0,0) -> (56,35): 91
        // The light with ID 1 goes at coordinates 47,30.
        // The light with ID 2 goes at coordinates 29,59.
        // The light with ID 3 goes at coordinates 56,35.

        // in example would be
        // 1 at 11,20, 
        // 2 at 10,22, 
        // 3 at 12,20

        // using the distances didn't work, I need to do something else
        {
            // size_t idx =0;
            // Lights l = {0};
            // int d1;
            // int d2;
            // int d3;

            // // int y1 = 11;
            // // int x1 = 20;

            // // int y2 = 10;
            // // int x2 = 22;
 
            // // int y3 = 12;
            // // int x3 = 20;

            // int y1 = 47;
            // int x1 = 30;

            // int y2 = 29;
            // int x2 = 59;
 
            // int y3 = 56;
            // int x3 = 35;

            // arrforeach(idx, l, lights2) {
            //     size_t i = 0;
            //     Edge e = {0};
            //     printf("id:%d -> [", l.key);
            //     arrforeach(i, e, l.value.e) {
            //         printf("%d ", e.key);
            //     }
            //     printf("]\n");
            // }
            
            // d1 = distance_from_to_id(lights2, 1, 7, &arena);
            // d2 = distance_from_to_id(lights2, 2, 7, &arena);
            // d3 = distance_from_to_id(lights2, 3, 7, &arena);
            
            // d1 = distance_from_to_id(lights2, 1, 2026, &arena);
            // d2 = distance_from_to_id(lights2, 2, 2026, &arena);
            // d3 = distance_from_to_id(lights2, 3, 2026, &arena);

            // printf("distance entre 1 y 2026 -> (%d)\n", d1);
            // printf("distance entre 2 y 2026 -> (%d)\n", d2);
            // printf("distance entre 3 y 2026 -> (%d)\n", d3);

            {
                // int A = 2.0 * (x2-x1);
                // int B = 2.0 * (y2-y1); 
                // int C = ((d1*d1) - (d2*d2) - (x1*x1) + (x2*x2) - (y1*y1) + (y2*y2));
                // int D = 2.0 * (x3-x2);
                // int E = 2.0 * (y3-y2);
                // int F = ((d2*d2) - (d3*d3) - (x2*x2) + (x3*x3) - (y2*y2) + (y3*y3));

                // int denom = (A * E) - (D * B);
                // result.part2.x = ((C*E) - (F*B))/denom;
                // result.part2.y = ((A*F) - (D*C))/denom;

                // int u, u1, u2, u3;
                // int v, v1, v2, v3;

                // u1 = x1+y1-d1;
                // u2 = x2+y2-d2;
                // u3 = x3+y3-d3;

                // v1 = x1-y1-d1;
                // v2 = x2-y2-d2;
                // v3 = x3-y3-d3;

                // u = (u1 > u2) ? ((u1 > u3) ? u1 : u3) : ((u2 > u3) ? u2 : u3);
                // v = (v1 > v2) ? ((v1 > v3) ? v1 : v3) : ((v2 > v3) ? v2 : v3);

                // result.part2.x = (u+v) / 2;
                // result.part2.y = (u-v) / 2;
            //     int u_opts[6];
            //     int v_opts[6];
            //     int i, j, u, v, x, y;

            //     u_opts[0] = x1 + y1 + d1;
            //     u_opts[1] = x1 + y1 - d1;
            //     u_opts[2] = x2 + y2 + d2;
            //     u_opts[3] = x2 + y2 - d2;
            //     u_opts[4] = x3 + y3 + d3;
            //     u_opts[5] = x3 + y3 - d3;

            //     v_opts[0] = x1 - y1 + d1;
            //     v_opts[1] = x1 - y1 - d1;
            //     v_opts[2] = x2 - y2 + d2;
            //     v_opts[3] = x2 - y2 - d2;
            //     v_opts[4] = x3 - y3 + d3;
            //     v_opts[5] = x3 - y3 - d3;

            //     for (i = 0; i < 6; i++) {
            //         for (j = 0; j < 6; j++) {
            //             u = u_opts[i];
            //             v = v_opts[j];

            //             if ((u + v) % 2 != 0) {
            //                 continue;
            //             }

            //             x = (u + v) / 2;
            //             y = (u - v) / 2;

            //             if (abs(x - x1) + abs(y - y1) == d1 &&
            //                 abs(x - x2) + abs(y - y2) == d2 &&
            //                 abs(x - x3) + abs(y - y3) == d3) {
            //                 result.part2.x = x;
            //                 result.part2.y = y;
            //             }
            //         }
            //     }
            }
        }
        {
            int corners[4] = {0};
            int cc = 0;
            int min_distance = INT_MAX;
            int A = 0, B = 0;
            size_t i;
            size_t tl = mlen(lights2);
            int ids[4] = {1, 2, 3, 2026};

            // busco las corners
            for(i=0; i<tl && cc < 4; ++i) {
                if(mlen(lights2[i].value.e) == 2) {
                    corners[cc++] = lights2[i].value.id;
                }
            }

            // busco dos coordenadas que tengan la menor distancia
            for (i=0; i<4; ++i) {
                size_t j;
                for (j=i+1; j<4; ++j) {
                    int dist = distance_from_to_id(lights2, corners[i], corners[j], &arena);
                    if (dist < min_distance) {
                        A = corners[i];
                        B = corners[j];
                        min_distance = dist;
                    }
                    printf("distance between %d and %d is %d\n", corners[i], corners[j], distance_from_to_id(lights2, corners[i], corners[j], &arena));
                }
            }
            printf("A=%d, B=%d\n", A, B);

            // calculo la distancia a A y B de cada nodo y con eso su x, y relativo
            // x = (dA - dB + min_distance) / 2
            // y = (dA + dB - min_distance) / 2
            for(i = 0; i<4; ++i) {
                int index = bhgeti(lights2, ids[i]);
                Light *ls =  &lights2[index].value;
                ls->dA = distance_from_to_id(lights2, A, ids[i], &arena);
                ls->dB = distance_from_to_id(lights2, B, ids[i], &arena);
                ls->pos.x = (ls->dA - ls->dB + min_distance) / 2;
                ls->pos.y = (ls->dA + ls->dB - min_distance) / 2;

                printf("id:%d, x:%d, y:%d\n", ids[i], ls->pos.x, ls->pos.y);
            }

            // A=1627, B=704
            // id:1, x:13, y:36
            // id:2, x:31, y:7
            // id:3, x:4, y:31
            // id:2026, x:17, y:28

            // busco una combinación que me permita ajustar la grilla para que los puntos de referencia de alineen
            {
                int ys[3] = {0};
                int xs[3] = {0};
                // int dx1 = 0, dy1 = 0, dx2 = 0, dy2 = 0, dx3 = 0, dy3 = 0, dx4 = 0, dy4 = 0, dx5 = 0, dy5 = 0, dx6 = 0, dy6 = 0;
                int *dx = NULL;
                int *dy = NULL;

                int rsx[2] = {1, -1};
                int rsy[2] = {1, -1};
                
                arrinit(dx, &arena);
                arrinit(dy, &arena);

                xs[0] = 47;
                xs[1] = 29;
                xs[2] = 56;

                ys[0] = 30;
                ys[1] = 59;
                ys[2] = 35;

                for(i = 0; i<3; ++i)
                {   
                    size_t j = 0;              
                    for(j = i+1; j < 3; ++j) {
                        arrpush(dx, xs[i]-xs[j]);
                        arrpush(dy, ys[i]-ys[j]);
                    }
                }

                for(i = 0; i < arrlen(dx); ++i) {
                    printf("%lu x 47-29 diff %d y 30-59 diff %d\n",i,  dx[i], dy[i]);
                }
                // x 47-29 diff 18 y 30-59 diff -29
                // x 47-29 diff -9 y 30-59 diff -5
                // x 47-29 diff -27 y 30-59 diff 24
                
                // for(ri = 1; )
                {
                    int rix = 0;
                    int riy = 0;
                    int rx = 1;
                    int ry = 1;
             

                    for(rix = 0; rix < 2; ++rix) {
                        for(riy = 0; riy < 2; ++riy) {
                            int match = 1;
                            int k = 0;
                            for(i = 0; i<3; ++i)
                            {   
                                size_t j = 0;         
                                for(j = i+1; j < 3; ++j) {
                                    Light l = bhget(lights2, ids[i]);
                                    Light l2 = bhget(lights2, ids[j]);
                                    int dxl = rsx[rix] * l.pos.x - rsx[rix] * l2.pos.x;
                                    int dyl = rsy[riy] * l.pos.y - rsy[riy] * l2.pos.y;

                                    if(dxl != dx[k] || dyl != dy[k]) {
                                        // we got the right rotation
                                        // rx = rsx[rix];
                                        // ry = rsy[riy];
                                        // printf("rotation is: %d and %d\n", rx, ry);
                                        // goto found_rotation;
                                        match = 0;
                                    }
                                    ++k;
                                }
                            }
                            if (match) {
                                ry = rsy[riy];
                                rx = rsx[rix];
                                printf("rotation is: %d and %d\n", rx, ry);
                                goto found_rotation;
                            }
                        }
                    }
                    found_rotation:;
                    {
                        int final_diff_x = xs[0] - (bhget(lights2, ids[0]).pos.x * rx);
                        int final_diff_y = ys[0] - (bhget(lights2, ids[0]).pos.y * ry);
                        int target2026_x = (bhget(lights2, ids[3]).pos.x * rx);
                        int target2026_y = (bhget(lights2, ids[3]).pos.y * ry);

                        printf("diff is : %d and %d\n", final_diff_x, final_diff_y);
                        printf("target is : %d and %d\n", target2026_x, target2026_y);

                        result.part2.x = target2026_x + final_diff_x;
                        result.part2.y = target2026_y + final_diff_y;
                    }
                }



            }

            {
                // size_t idx;
                // Lights l = {0};
                // arrforeach(idx, l, lights2) {
                //     size_t i = 0;
                //     Edge e = {0};
                //     printf("id:%d, x:%d, y:%d\n", l.key, l.value.pos.x, l.value.pos.y);
                // }
             }


        }
        // will try my first idea, 4 corners (2edges), found the a 'row'
        // 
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

    printf("part1: %d\npart2: (%d,%d)\ntime spent: %.3fms\n", result.part1, result.part2.x, result.part2.y, time_spent);
    return 0;
}
