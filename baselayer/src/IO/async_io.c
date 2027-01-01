#include "async_io.h"
#include "IO/ring_helper.h"
#include "memory/cmem.h"
#include "util/logger.h"
#include "util/protothread.h"
#include <fcntl.h>

// TODO: Add an LRU_cache
bool async_io_init() { return ring_helper_init(); }
void async_io_shutdown() { ring_helper_shutdown(); }
void async_io_tick() { ring_helper_tick(true); }

// ==== FILE HANDLING ===========
void async_open_file_completion_fn(protothread_state *pt, int res,
                                   unsigned flags) {
  if (res < 0) {
    LOG_ERROR("async_open_file_completion_fn - %d", res);
    pt->error = res;
  } else {
    async_open_file_args_t *locals = pt->locals;
    locals->f->refs++;
    locals->f->ref = res;
  }

  pt->self(pt);
}

void async_io_open_file(protothread_state *pt) {
  async_open_file_args_t *locals = pt->locals;

  PT_BEGIN(pt, async_io_open_file);

  ring_helper_op_data_t *op_data =
      memnew(ALLOC_G, ring_helper_op_data_t, .pt = pt,
             .completion_fn = async_open_file_completion_fn);

  PT_ASYNC(pt,
           ring_helper_queue(openat2_direct, op_data, AT_FDCWD, locals->path,
                             &locals->how, IORING_FILE_INDEX_ALLOC));

  PT_END(pt);
}

bool async_io_close_file(file_t *f) {
  if (--f->refs) {
    return false;
  } else {
    ring_helper_queue(close_direct, nullptr, f->ref);
    f->ref = 0;
    return true;
  }
}

void async_read_file_completion_fn(protothread_state *pt, int res,
                                   unsigned flags) {}

void async_io_read_file(protothread_state *pt) {
  async_read_file_args_t *locals = pt->locals;

  PT_BEGIN(pt, async_io_read_file);

  ring_helper_op_data_t *op_data =
      memnew(ALLOC_G, ring_helper_op_data_t, .pt = pt,
             .completion_fn = async_read_file_completion_fn);

  PT_ASYNC(pt, ring_helper_queue(read, op_data, locals->f->ref));

  PT_END(pt);
}