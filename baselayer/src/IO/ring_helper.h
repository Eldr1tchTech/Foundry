#pragma once

#include "util/protothread.h"

#include <liburing.h>

typedef struct ring_helper_op_data_t ring_helper_op_data_t;

bool ring_helper_init();
void ring_helper_shutdown();

struct io_uring_sqe *ring_helper_get_sqe();

void ring_helper_tick(bool block);

// TODO: weird macro for queueing