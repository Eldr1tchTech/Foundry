#include "IO/async_io.h"
#include "memory/arena.h"
#include "memory/cmem.h"

int main() {
  // ==== Init ================
  arena_t arena = {0};
  arena_create(&arena, 1024 * 1024 * 4);
  ALLOC_G = arena.base;

  async_io_init();

  // Open file
  // async open

  // Read all data into an map<num, count> (teachnically a darr of structs)
  // read a line into an sds, convert to int, check if in map, increase if so,
  // otherwise add with count 1

  // Sort map
  // sort the map by count

  // Calc output
  // Choose three highest, multiply them together, output that

  // ==== Shutdown ===========
  async_io_shutdown();
}