#include "pool.h"
#include "arena.h"

PoolAllocator *pool_new(uint64_t capacity)
{
  PoolAllocator *pool = malloc(sizeof(PoolAllocator));
  if(!pool)
  {
    return NULL;
  }

  pool->num_slots = capacity;

  ArenaAllocator *arena = arena_new(sizeof(PoolSlot)*(capacity+1));
  pool->total_slots = arena_allocate(arena, sizeof(PoolSlot));

  PoolSlot *current = pool->total_slots;
  for(int i = 1; i < capacity; i++)
  {
    current->next = arena_allocate(arena, sizeof(PoolSlot));
    current = current->next;
  }

  return pool;
}

void *pool_allocate(PoolAllocator *pool)
{
  PoolSlot *slot = pool->total_slots;
  pool->total_slots = slot->next;
  return slot->data;
}

void pool_free(PoolAllocator *pool, void *ptr)
{
  if(!ptr)
    return;

  PoolSlot *slot = (PoolSlot *)ptr;
  slot->next = pool->total_slots;
  pool->total_slots = slot;
}

 