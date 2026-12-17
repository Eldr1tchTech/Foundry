#include "arena.h"

#include "memory/cmem.h"
#include "util/logger.h"

#include <sys/mman.h>

typedef struct arena_t {
  allocator_t base;
  void *block;
  size_t size;
  size_t offset;
} arena_t;

void *arena_alloc_fn(allocator_t *self, size_t size) {
  return arena_alloc((arena_t *)self, size);
}

void arena_free_fn([[maybe_unused]] allocator_t *self,
                   [[maybe_unused]] void *block) {}

void arena_create(arena_t *arena, size_t size) {
  arena->block = mmap(nullptr, size, PROT_READ | PROT_WRITE,
                      MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  if (arena->block == MAP_FAILED) {
    LOG_ERROR("arena_create - mmap failed.");
    arena->block = nullptr;
    arena->size = 0;

    arena->base.alloc = nullptr;
    arena->base.free = nullptr;
  } else {
    arena->size = size;
    arena->base.alloc = arena_alloc_fn;
    arena->base.free = arena_free_fn;
  }

  arena->offset = 0;
}

void arena_destroy(arena_t *arena) {
  int r = munmap(arena->block, arena->size);
  if (r == -1) {
    LOG_ERROR("arena_destroy - munmap failed.");
  }
}

void *arena_alloc_aligned(arena_t *arena, size_t size, size_t align) {
  uintptr_t base = (uintptr_t)arena->block;
  uintptr_t aligned = align_up(base + arena->offset, align);
  size_t start = aligned - base;

  if (start > arena->size || size > arena->size - start) {
    LOG_INFO("arena_alloc - arena out of memory.");
    return nullptr;
  }

  arena->offset = start + size;
  return (void *)aligned;
}

void *arena_alloc(arena_t *arena, size_t size) {
  return arena_alloc_aligned(arena, size, alignof(max_align_t));
}

void arena_reset(arena_t *arena) { arena->offset = 0; }