#ifndef POOL_H
#define POOL_H

#include <stdint.h>
#include <stdlib.h>

#define SLOT_SIZE 64
typedef struct slot {
  struct slot *next;
  unsigned char data[SLOT_SIZE];
} Slot;

typedef struct {
  size_t num_slots;
  Slot *total_slots;
} PoolAllocator;

#endif