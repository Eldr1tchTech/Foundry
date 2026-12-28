#pragma once

#include "util/protothread.h"
#include <liburing.h>

typedef void (*ring_helper_completion_fn)(protothread_state *pt, int res,
                                          unsigned flags);

typedef struct ring_helper_op_data_t {
  ring_helper_completion_fn completion_fn;
  protothread_state *pt;
} ring_helper_op_data_t;

bool ring_helper_init();
void ring_helper_shutdown();

struct io_uring_sqe *ring_helper_get_sqe();

#define ring_helper_queue(kind, op_data, ...)                                  \
  ({                                                                           \
    struct io_uring_sqe *_sqe = ring_helper_get_sqe();                         \
    if (_sqe) {                                                                \
      io_uring_prep_##kind(_sqe __VA_OPT__(, ) __VA_ARGS__);                   \
      io_uring_sqe_set_data(_sqe, (op_data));                                  \
    }                                                                          \
    _sqe != nullptr;                                                           \
  })

void ring_helper_tick(bool block);