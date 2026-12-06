#include "arena.h"
#include <stdio.h>

typedef struct {
  uint8_t a;
  uint8_t b;
} Numbers;

void test_arena() 
{
  ArenaAllocator arena = arena_new(128);

  Numbers *n = arena_allocate(arena, sizeof(Numbers));

  n->a = 0;
  n->b = 5;

  printf("a: %i, b: %i", n->a, n->b);
}

void main()
{
  test_arena();
}

