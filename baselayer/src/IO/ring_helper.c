#include "ring_helper.h"

#include "util/logger.h"
#include "util/protothread.h"
#include <liburing.h>
#include <stddef.h>
#include <string.h>

typedef void (*ring_helper_completion_fn)(ring_helper_op_data_t *op_data,
                                          int res, unsigned flags);

typedef struct ring_helper_op_data_t {
  ring_helper_completion_fn completion_fn;
  protothread_state *pt;
} ring_helper_op_data_t;

typedef struct ring_helper_g {
  struct io_uring ring;
} ring_helper_g;

static ring_helper_g state;

bool ring_helper_init() {
  struct io_uring_params params = {.flags = IORING_SETUP_SQPOLL};

  int ret = io_uring_queue_init_params(256, &state.ring, &params);
  if (ret < 0) {
    LOG_ERROR("ring_helper_init - io uring init failed.");
    return false;
  }

  ret = io_uring_register_files_sparse(&state.ring, 65536);
  if (ret < 0) {
    LOG_ERROR("ring_helper_init - register files failed.");
    return false;
  }

  return true;
}

void ring_helper_shutdown() { io_uring_queue_exit(&state.ring); }

struct io_uring_sqe *ring_helper_get_sqe() {
  struct io_uring_sqe *sqe = io_uring_get_sqe(&state.ring);
  if (sqe)
    return sqe;

  ring_helper_tick(false);
  sqe = io_uring_get_sqe(&state.ring);
  if (sqe)
    return sqe;

  LOG_ERROR("ring_helper_get_sqe - failed to acquire sqe.");
  return nullptr;
}

static size_t dispatch(ring_helper_op_data_t *op_data, int res,
                       unsigned flags) {
  op_data->completion_fn(op_data, res, flags);
}

static size_t drain() {
  struct io_uring_cqe *cqe;
  unsigned head, n = 0;

  io_uring_for_each_cqe(&state.ring, head, cqe) {
    // TODO: Maybe switch this to a bool, as it only matters if this has drained
    // anything, not how much
    n++;

    if (cqe->user_data == 0 || cqe->user_data == LIBURING_UDATA_TIMEOUT)
      continue;

    dispatch((ring_helper_op_data_t *)cqe->user_data, cqe->res, cqe->flags);
  }

  io_uring_cq_advance(&state.ring, n);
  return n;
}

void ring_helper_tick(bool block) {
  unsigned n = drain();

  int ret = io_uring_submit_and_wait(&state.ring, (block && n == 0) ? 1 : 0);
  if (ret < 0 && ret != -EINTR && ret != -EAGAIN && ret != -EBUSY) {
    LOG_ERROR("ring_helper_tick - %s", strerror(-ret));
  }
}