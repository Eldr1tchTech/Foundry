#pragma once

#include "defines.h"

static uintptr_t align_up(uintptr_t n, size_t align) {
  return (n + align - 1) & ~(uintptr_t)(align - 1);
}

typedef struct allocator_t allocator_t;

typedef struct allocator_t {
  void *(*alloc)(allocator_t *self, size_t size_t);
  void (*free)(allocator_t *self, void *block);
} allocator_t;

extern allocator_t *ALLOC_G;

#define memnew(allocator, T, ...)                                              \
  ({                                                                           \
    T *_p = (allocator)->alloc((allocator), sizeof(T));                        \
    *_p = (T){__VA_ARGS__};                                                    \
    _p;                                                                        \
  })
