#ifndef POOL_H
#define POOL_H

#include <stdint.h>
#include <stdlib.h>

#define SLOT_SIZE 64
typedef struct slot {
  struct slot *next;
  unsigned char data[SLOT_SIZE];
} PoolSlot;

typedef struct {
  size_t num_slots;
  PoolSlot *total_slots;
} PoolAllocator;

PoolAllocator *pool_new(uint64_t capacity);
void *pool_allocate(PoolAllocator *pool);
void pool_free(PoolAllocator *pool, void *ptr);

#endif