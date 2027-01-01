#include "IO/async_io.h"
#include "memory/arena.h"
#include "memory/cmem.h"
#include "util/logger.h"
#include "util/protothread.h"
#include "vendor/sds.h"

int main() {
  // ==== Init ================
  arena_t arena = {0};
  arena_create(&arena, 1024 * 1024 * 4);
  ALLOC_G = &arena.base;

  async_io_init();

  // Open file
  // async open
  file_t f = {0};
  sds path = sdsnew("assets/26/1/input.txt");
  async_open_file_args_t open_args = {
      .f = &f,
      .path = path,
      .how =
          {
              .flags = O_RDONLY,
              .resolve = RESOLVE_BENEATH | RESOLVE_NO_SYMLINKS,
          },
  };
  protothread_state open_pt = {.locals = &open_args};
  async_io_open_file(&open_pt);

  PT_AWAIT(&open_pt, async_io_tick());

  // Read all data into an map<num, count> (teachnically a darr of structs)
  // read a line into an sds, convert to int, check if in map, increase if so,
  // otherwise add with count 1

  int map[900];

  // Sort map
  // sort the map by count

  // Calc output
  // Choose three highest, multiply them together, output that

  // ==== Shutdown ===========
  async_io_shutdown();

  ALLOC_G = nullptr;
  arena_destroy(&arena);
}