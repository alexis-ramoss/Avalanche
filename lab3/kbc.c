#include <lcom/lcf.h>
#include "kbc.h"

static int status;

static uint32_t scancode_byte;

static int hook_id;

#ifdef LAB3
int call_counter;
#endif

int get_kbc_status() {
    return status;
}

uint8_t get_scancode_byte() {
    return scancode_byte & 0xFF;
}

int kbc_subscribe_int(uint8_t *bit_no) {

  *bit_no = hook_id = 5;

  int r;

  if((r = sys_irqsetpolicy(KBC_IRQ, IRQ_REENABLE | IRQ_EXCLUSIVE, &hook_id))) return r;

  return 0;
}

int kbc_unsubscribe_int() {

  int r;

  if((r = sys_irqrmpolicy(&hook_id))) return r;

  return 0;
}

void (kbc_ih)() {
    uint32_t st;

    #ifdef LAB3
    call_counter++;
    #endif

    if((status = sys_inb(KBC_ST_REG, &st))) return;

    if(!(st & KBC_OBF)) {
        status = 1;
        return;
    } 

    #ifdef LAB3
    call_counter++;
    #endif

    if((status = sys_inb(KBC_OUT_BUF, &scancode_byte))) return;

    if(st & (KBC_PARITY_ERR | KBC_TIMEOUT_ERR)) status = 1;
}

int kbc_issue_cmd(uint8_t cmd) {
    int counter = 0;
    uint32_t stat;

    while ( counter++ < 20 ) {
        sys_inb(KBC_ST_REG, &stat); /* assuming it returns OK */
        /* loop while 8042 input buffer is not empty */
        if( (stat & KBC_ST_IBF) == 0 ) {
           sys_outb(KBC_CMD_REG, cmd); /* no args command */
           return 0;
        }
    tickdelay(micros_to_ticks(DELAY_US));
    }
    return 1;
}


int kbc_read_cmd_response() {
    int counter = 0;
    uint32_t data, stat;

    while( counter++ < 20 ) {
        sys_inb(KBC_ST_REG, &stat); /* assuming it returns OK */
        /* loop while 8042 output buffer is empty */
        if( stat & KBC_OBF ) {
                sys_inb(KBC_OUT_BUF, &data); /* ass. it returns OK */
            if ( (stat & (KBC_PARITY_ERR | KBC_TIMEOUT_ERR)) == 0 )
                return data;
            else
                return -1;
        }
        tickdelay(micros_to_ticks(DELAY_US));
    }
    return -1;
}

int kbc_poll(uint8_t* byte) {
    uint32_t stat, scan_byte;

    #ifdef LAB3
    call_counter++;
    #endif

    if(sys_inb(KBC_ST_REG, &stat)) return 1;

    if(!(stat & KBC_OBF)) return 1;

    #ifdef LAB3
    call_counter++;
    #endif

    if(sys_inb(KBC_OUT_BUF, &scan_byte)) return 1;

    if(stat & (KBC_PARITY_ERR | KBC_TIMEOUT_ERR)) return 1;

    *byte = scan_byte & 0xFF;

    return 0;
}
