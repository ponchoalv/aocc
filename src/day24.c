#define AOC_IMPLEMENTATION
#include "aoc.h"
#include <stdio.h>
#include <time.h>

int main (){

    long long x = 0;
    long long y = 0;
    long long z = 0;

    long long speed_x = 0;
    long long speed_y = 0;
    long long speed_z = 0;

    FILE *fd = fopen("day_24.txt", "r");
    while (fscanf(fd, "%lld, %lld, %lld @ %lld, %lld, %lld\n", &x, &y, &z, &speed_x, &speed_y, &speed_z) != EOF) {
        printf("x=%lld, y=%lld, z=%lld @ speed_x=%lld, speed_y=%lld, speed_z=%lld\n", x, y, z, speed_x, speed_y, speed_z);
    }

}
