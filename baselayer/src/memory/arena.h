#pragma once

#include "defines.h"

typedef struct arena_t arena_t;

void arena_create(arena_t *arena, size_t size);
void arena_destroy(arena_t *arena);

void *arena_alloc(arena_t *arena, size_t size);
void arena_reset(arena_t *arena);