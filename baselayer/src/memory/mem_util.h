#pragma once

#define memnew(allocator, T, ...)                                              \
  ({                                                                           \
    T *_p = allocator.alloc(sizeof(T));                                        \
    *_p = (T){__VA_ARGS__};                                                    \
    _p;                                                                        \
  })