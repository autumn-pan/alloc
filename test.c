#include "arena.h"
#include "pool.h"
#include "slab.h"
#include "bump.h"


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

  printf("\n\nInitiating arena test: \n");

  printf("a: %i, b: %i ", n->a, n->b);
  printf("c: %i, d: %i", n2->a, n2->b);
}

void test_pool()
{
  PoolAllocator *pool = pool_new(5);
  Numbers *n = pool_allocate(pool);
  Numbers *n2 = pool_allocate(pool);

  n->a = 1;
  n->b = 2;

  n2->a = 3;
  n2->b = 4;

  printf("\n\nInitiating pool test: \n");

  printf("a: %i, b: %i ", n->a, n->b);
  printf("c: %i, d: %i", n2->a, n2->b);
}

void test_slab()
{
  Cache *cache = cache_new(10);
  slab_new(cache);
  Numbers *n = slab_allocate(cache);

  n->a = 1;
  n->b = 2;

  printf("\n\nInitiating slab test: \n");
  printf("a: %i, b: %i", n->a, n->b);
}

void test_bump()
{
  BumpAllocator *bump = allocator(128, sizeof(Numbers));
  Numbers *n = bump_allocate(bump);
  Numbers *n2 = bump_allocate(bump);


  n->a = 1;
  n->b = 2;

  n2->a = 3;
  n2->b = 4;


  printf("\n\nInitiating bump test: \n");
  printf("a: %i, b: %i ", n->a, n->b);
  printf("c: %i, d: %i ", n2->a, n2->b);
}

void main()
{
  test_bump();
  test_arena();
  test_slab();
  test_pool();
  printf("\n\nAll tests complete\n");
}
