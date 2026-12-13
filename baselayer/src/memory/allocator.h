#pragma once

#include "defines.h"

typedef struct allocator_t allocator_t;

typedef struct allocator_t {
  void *(*alloc)(allocator_t *self, size_t size_t);
  void (*free)(allocator_t *self, void *block);
};