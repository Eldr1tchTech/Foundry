#include "async_io.h"
#include "IO/ring_helper.h"

bool async_io_init() { return ring_helper_init(); }
void async_io_shutdown() { ring_helper_shutdown(); }
void async_io_tick() { ring_helper_tick(true); }