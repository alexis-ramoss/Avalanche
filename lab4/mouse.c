#include <lcom/lcf.h>

#include "mouse.h"

int (mouse_test_packet_impl)(uint32_t cnt) {
  (void)cnt;
  return 1;
}

int (mouse_test_async_impl)(uint8_t idle_time) {
  (void)idle_time;
  return 1;
}