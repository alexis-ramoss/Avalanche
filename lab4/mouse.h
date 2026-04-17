#ifndef _LAB4_MOUSE_H_
#define _LAB4_MOUSE_H_

#include <stdbool.h>
#include <stdint.h>

int (mouse_test_packet_impl)(uint32_t cnt);
int (mouse_test_async_impl)(uint8_t idle_time);

#endif