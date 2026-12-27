#include "IO/async_io.h"

void init() { async_io_init(); }

void shutdown() { async_io_shutdown(); }

int main() {
  // Open file
  // async open
  init();

  // Read all data into an map<num, count> (teachnically a darr of structs)
  // read a line into an sds, convert to int, check if in map, increase if so,
  // otherwise add with count 1

  // Sort map
  // sort the map by count

  // Calc output
  // Choose three highest, multiply them together, output that
  shutdown();
}