#include "arena.h"

#include "memory/allocator.h"
#include "util/logger.h"

#include <stddef.h>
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
    arena->offset = 0;
    arena->base.alloc = nullptr;
    arena->base.free = nullptr;
    return;
  }
  arena->size = size;
  arena->offset = 0;
  arena->base.alloc = arena_alloc_fn;
  arena->base.free = arena_free_fn;
}

void arena_destroy(arena_t *arena) {
  int r = munmap(arena->block, arena->size);
  if (r == -1) {
    LOG_ERROR("arena_destroy - munmap failed.");
  }
}

// TODO: Figure out alignment
void *arena_alloc(arena_t *arena, size_t size) {
  if (arena->offset + size > arena->size) {
    LOG_INFO("arena_alloc - arena out of memory.");
    return nullptr;
  }

  arena->offset += size;
  return arena->block + arena->offset - size;
}

void arena_reset(arena_t *arena) { arena->offset = 0; }