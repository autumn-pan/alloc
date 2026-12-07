#ifndef BUMP_H
#define BUMP_H

#include <stdlib.h>
#include <stdint.h>

typedef struct
{
  uint8_t *memory;
  size_t capacity;
  size_t block_size;
  size_t offset;
} BumpAllocator;

#endif