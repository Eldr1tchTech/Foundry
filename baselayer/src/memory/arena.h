#pragma once

#include "defines.h"

#include "memory/cmem.h"

typedef struct arena_t {
  allocator_t base;
  void *block;
  size_t size;
  size_t offset;
} arena_t;
void arena_create(arena_t *arena, size_t size);
void arena_destroy(arena_t *arena);

void *arena_alloc(arena_t *arena, size_t size);
void arena_reset(arena_t *arena);