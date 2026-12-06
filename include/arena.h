#ifndef ARENA_H
#define ARENA_H

#include <stdint.h>
#include <stdlib.h>

typedef struct {
  uint8_t *buffer;
  size_t capacity;
  size_t offset;
} ArenaAllocator;

ArenaAllocator arena_new(size_t capacity);
void *arena_allocate(ArenaAllocator arena, size_t size);
void free_arena(ArenaAllocator arena);

#endif






