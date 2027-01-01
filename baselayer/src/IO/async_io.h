#pragma once

#include "util/protothread.h"
#include "vendor/sds.h"

#include <fcntl.h>
#include <linux/fs.h>
#include <linux/openat2.h>
#include <linux/stat.h>
#include <stddef.h>

// ==== LIFETIME ================
bool async_io_init();
void async_io_shutdown();
void async_io_tick();

// ==== FILE HANDLING ===========
typedef struct file_t {
  int ref; // fd or slot
  size_t refs;
  struct statx statx_buff;
} file_t;

typedef struct async_open_file_args_t {
  sds path;
  file_t *f;
  struct open_how how;
} async_open_file_args_t;

void async_io_open_file(protothread_state *pt);

bool async_io_close_file(file_t *f);

typedef bool (*async_read_handler_fn)(sds buff, void *user_data);

typedef struct async_read_file_args_t {
  file_t *f;
  async_read_handler_fn read_handler_fn;
  void *user_data;
} async_read_file_args_t;

void async_io_read_file(protothread_state *pt);