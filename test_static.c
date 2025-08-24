#include "src/arena.h"
#include <stdio.h>

int main() {
    Arena arena = arena_create(1024);
    printf("Available: %ld bytes\n", arena_available(&arena));
    void *ptr = arena_malloc(&arena, 10, sizeof(int), 8);
    printf("Occupied: %ld bytes\n", arena_occupied(&arena));
    arena_destroy(&arena);
    return 0;
}
