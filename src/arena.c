#include "arena.h"

#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

ArenaAllocator *arena_new(size_t capacity)
{
  ArenaAllocator *a = malloc(sizeof(ArenaAllocator));
  a->buffer = malloc(capacity);
  a->capacity = capacity;
  a->offset = 0;

  return a;
} 

void *arena_allocate(ArenaAllocator *arena, size_t size) 
{
  printf("flag");
  fflush(stdout);

  size_t align = _Alignof(max_align_t);
  size_t ptr = (size_t)(arena->buffer + arena->offset);
  size_t aligned = (ptr + (align - 1)) & ~(align - 1);
  size_t diff = aligned - ptr;

  if(size + arena->offset + diff > arena->capacity)
    return NULL;

  arena->offset += diff + size;
  return (void *)aligned;
}

void free_arena(ArenaAllocator *arena)
{
  free(arena->buffer);
  arena->capacity = 0;
  arena->offset = 0;
  free(arena);
}
