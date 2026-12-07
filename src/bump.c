#include "bump.h"

BumpAllocator *allocator(size_t capacity, size_t block_size)
{
  BumpAllocator *bump = malloc(sizeof(BumpAllocator));
  if(!bump)
  {
    return NULL;
  }

  bump->capacity = capacity;
  bump->block_size = block_size;
  bump->memory = malloc(capacity);
  bump->offset = 0;

  return bump;
}

void *bump_allocate(BumpAllocator *bump)
{
  if(bump->offset + bump->block_size > bump->capacity)
    return NULL;

  void *block = bump->memory + bump->offset;
  bump->offset += bump->block_size;

  return block;
}