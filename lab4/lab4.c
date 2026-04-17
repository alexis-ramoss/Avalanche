// IMPORTANT: you must include the following line in all your C files
#include <lcom/lcf.h>

#include <stdint.h>
#include <stdio.h>
#include <mouse.h>

// Any header files included below this line should have been created by you

int main(int argc, char *argv[]) {
  // sets the language of LCF messages (can be either EN-US or PT-PT)
  lcf_set_language("EN-US");

  // enables to log function invocations that are being "wrapped" by LCF
  // [comment this out if you don't want/need/ it]
  lcf_trace_calls("/home/lcom/labs/lab4/trace.txt");

  // enables to save the output of printf function calls on a file
  // [comment this out if you don't want/need it]
  lcf_log_output("/home/lcom/labs/lab4/output.txt");

  // handles control over to LCF
  // [LCF handles command line arguments and invokes the right function]
  if (lcf_start(argc, argv))
    return 1;

  // LCF clean up tasks
  // [must be the last statement before return]
  lcf_cleanup();

  return 0;
}


int (mouse_test_packet)(uint32_t cnt) {
  uint8_t bit_no;
  uint32_t irq_set;
  int ipc_status;
  message msg;

  uint8_t bytes[3];
  int byte_index = 0;
  struct packet pp;
  uint32_t packets_count = 0;

  int r = mouse_enable_data_reporting_custom();
  printf("Enable result: %d\n", r);
  if (r != 0) return 1; 
  if (mouse_subscribe_int(&bit_no) != 0) return 1;
  irq_set = BIT(bit_no);

  while (packets_count < cnt) {
    if (driver_receive(ANY, &msg, &ipc_status) != 0) continue;

    if (is_ipc_notify(ipc_status)){
      switch (_ENDPOINT_P(msg.m_source)){
        case HARDWARE:
          if (msg.m_notify.interrupts & irq_set){
            mouse_ih();

            if (byte_index == 0 && !(mouse_byte & BIT(3))){
              printf("Syncing...\n");
            }
            bytes[byte_index] = mouse_byte;
            byte_index++;

            if (byte_index == 3){
              mouse_parse_packet(bytes, &pp);
              mouse_print_packet(&pp);
              byte_index = 0;
              packets_count++;
            }
          }
          break;
      }
    }
  }

  mouse_unsubscribe_int();
  mouse_disable_data_reporting();
  return 0;
}

int (mouse_test_async)(uint8_t idle_time) {
    /* To be completed */
    printf("%s(%u): under construction\n", __func__, idle_time);
    return 1;
}
