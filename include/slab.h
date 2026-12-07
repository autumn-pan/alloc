#ifndef SLAB_H
#define SLAB_H

#include <stdlib.h>
#include <stdint.h>

typedef struct pool_slot {
  struct pool_slot *next;
} Slot;

typedef enum {
  READY,
  FULL
} SlabState;

typedef struct slab {
  SlabState state;
  struct slab *next;
  Slot *slot;
} Slab;

typedef struct {
  Slab *ready_slab ;
  Slab *full_slab;
  size_t object_size;
  size_t slab_capacity;

  size_t tot_mem;
} Cache;

Cache *cache_new(size_t obj_size);
void slab_new(Cache *cache);
void *slab_allocate(Cache *cache);

#endif