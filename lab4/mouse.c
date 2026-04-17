
#include <lcom/lcf.h>
#include "mouse.h"

static int hook_id;

static int status;

static uint32_t received_byte;


uint8_t get_mouse_received_byte() {
    return received_byte & 0xFF;
}

int get_mouse_status() {
    return status;
}

int mouse_subscribe_int(uint8_t *bit_no) {

  *bit_no = hook_id = 6;

  int r;

  if((r = sys_irqsetpolicy(MOUSE_IRQ, IRQ_REENABLE | IRQ_EXCLUSIVE, &hook_id))) return r;

  return 0;
}

int mouse_unsubscribe_int() {

  int r;

  if((r = sys_irqrmpolicy(&hook_id))) return r;

  return 0;
}


void (mouse_ih)(){

    uint32_t st;

    if((status = sys_inb(MOUSE_ST_REG, &st))) return;

    if(!(st & MOUSE_OBF)) {
        status = 1;
        return;
    } 

    if((status = sys_inb(MOUSE_OUT_BUF, &received_byte))) return;

    if(st & (MOUSE_PARITY_ERR | MOUSE_TIMEOUT_ERR)) status = 1;
}

int mouse_disable_data_reporting() {
    if(mouse_issue_cmd(MOUSE_CMD)) return 1;

    if(mouse_write_cmd_arg(MOUSE_DIS_REP)) return 1;

    int r;

    if((r = mouse_read_cmd_response()) == -1) return 1;

    if((r & 0xFF) == MOUSE_CMD_SUCCESS) return 0;
    return 1;
}

int my_mouse_enable_data_reporting() {
    if(mouse_issue_cmd(MOUSE_CMD)) return 1;

    if(mouse_write_cmd_arg(MOUSE_EN_REP)) return 1;

    int r;

    if((r = mouse_read_cmd_response()) == -1) return 1;

    if((r & 0xFF) == MOUSE_CMD_SUCCESS) return 0;
    return 1;
}

int mouse_issue_cmd(uint8_t cmd) {
    int counter = 0;
    uint32_t stat;

    while ( counter++ < 20 ) {
        sys_inb(MOUSE_ST_REG, &stat); /* assuming it returns OK */
        /* loop while 8042 input buffer is not empty */
        if( (stat & MOUSE_ST_IBF) == 0 ) {
           sys_outb(MOUSE_CMD_REG, cmd); /* no args command */
           return 0;
        }
    tickdelay(micros_to_ticks(DELAY_US));
    }
    return 1;
}


int mouse_read_cmd_response() {
    int counter = 0;
    uint32_t data, stat;

    while( counter++ < 20 ) {
        sys_inb(MOUSE_ST_REG, &stat); /* assuming it returns OK */
        /* loop while 8042 output buffer is empty */
        if( stat & MOUSE_OBF ) {
                sys_inb(MOUSE_OUT_BUF, &data); /* ass. it returns OK */
            if ( (stat & (MOUSE_PARITY_ERR | MOUSE_TIMEOUT_ERR)) == 0 )
                return data;
            else
                return -1;
        }
        tickdelay(micros_to_ticks(DELAY_US));
    }
    return -1;
}

int mouse_write_cmd_arg(uint8_t arg) {
    int counter = 0;
    uint32_t stat;

    while ( counter++ < 20 ) {
        sys_inb(MOUSE_ST_REG, &stat);

        if( (stat & MOUSE_ST_IBF) == 0 ) {
            sys_outb(MOUSE_IN_BUF, arg);
            return 0;
        }
        tickdelay(micros_to_ticks(DELAY_US));
    }

    return 1;
}

