#include "slab.h"

#include <stdlib.h>
#include <stdio.h>
#include <sys/mman.h>
#include <unistd.h>

Cache *cache_new(size_t obj_size)
{
  Cache *cache = malloc(sizeof(Cache));
  size_t page_size = (size_t)sysconf(_SC_PAGESIZE);
  
  obj_size = (obj_size + sizeof(void *) - 1) & ~(sizeof(void *) - 1);
  cache->object_size;
  cache->full_slab = NULL;
  cache->ready_slab = NULL;
  cache->slab_capacity = page_size/obj_size;

  cache->tot_mem = page_size;
  return cache;
}

void slab_new(Cache *cache)
{
  void *memory = mmap(NULL, cache->tot_mem, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  size_t offset = 0;

  Slab *slab = (Slab *)memory;
  offset += sizeof(Slab);

  slab->state = READY;
  slab->next = NULL;
  slab->slot = (Slot *)(memory + offset);
  offset += sizeof(Slot);

  slab->slot = (Slot *)(slab->slot + cache->object_size);
  Slot *current = slab->slot;

  for(int i = 1; i < cache->slab_capacity; i++)
  {
    current->next = (Slot *)(slab->slot + i*cache->object_size);
    current = current->next;
  }

  slab->next = cache->ready_slab;
  cache->ready_slab = slab;
}

void *slab_allocate(Cache *cache)
{
  if(cache->ready_slab == NULL)
    return NULL;

  Slab *slab = cache->ready_slab;

  if(!slab->slot->next)
  {
    cache->ready_slab = slab->next;
    slab->next = cache->full_slab;
    cache->full_slab = slab;
  }

  if(slab->slot->next == slab->slot)
    printf("hello");

  Slot *slot = slab->slot;
  slab->slot = slot->next;
  return (void *)slot;
}

