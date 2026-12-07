#include "arena.h"
#include "pool.h"
#include "slab.h"

#include <stdio.h>

typedef struct {
  uint8_t a;
  uint8_t b;
} Numbers;

void test_arena() 
{
  ArenaAllocator *arena = arena_new(128);

  Numbers *n = arena_allocate(arena, sizeof(Numbers));
  Numbers *n2 = arena_allocate(arena, sizeof(Numbers));

  n->a = 0;
  n->b = 5;
  n2->a = 1;
  n2->b = 2;

  printf("a: %i, b: %i", n->a, n->b);
  printf("a: %i, b: %i", n2->a, n2->b);
}

void test_pool()
{
  PoolAllocator *pool = pool_new(5);
  Numbers *n = pool_allocate(pool);

  n->a = 0;
  n->b = 5;

  Numbers *n2 = pool_allocate(pool);
  n2->a = 2;
  n2->b = 19;

  printf("a: %i, b: %i", n->a, n->b);
  printf("a: %i, b: %i", n2->a, n2->b);
}

void test_slab()
{
  Cache *cache = cache_new(10);
  slab_new(cache);
  Numbers *n = slab_allocate(cache);
  Numbers *n2 = slab_allocate(cache);

  n->a = 0;
  n->b = 5;
  n2->a = 1;
  n2->b = 2;

  printf("a: %i, b: %i", n->a, n->b);
  printf("a: %i, b: %i", n2->a, n2->b);
}

void main()
{
  test_slab();
}
