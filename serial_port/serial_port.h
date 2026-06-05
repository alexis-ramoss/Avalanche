#ifndef _SERIAL_PORT_H_
#define _SERIAL_PORT_H_

#include <lcom/lcf.h>

/* Serial Port Base Address and IRQ */
#define COM1_ADDR          0x3F8
#define COM1_IRQ           4

/* Serial Port Register Offsets */
#define SERP_DLL           0 /* Divisor Latch LSB */
#define SERP_DLM           1 /* Divisor Latch MSB */
#define SERP_IER           1 /* Interrupt Enable Register */
#define SERP_IIR           2 /* Interrupt Identification Register */
#define SERP_FCR           2 /* FIFO Control Register */
#define SERP_LCR           3 /* Line Control Register */
#define SERP_LSR           5 /* Line Status Register */

/* Fixed frequency for the serial port divisor */
#define FIXED_FREQUENCY    115200

/* LCR (Line Control Register) Flags */
#define LCR_WORD_LENGTH_6  BIT(0)
#define LCR_WORD_LENGTH_7  BIT(1)
#define LCR_WORD_LENGTH_8  (BIT(0) | BIT(1))
#define LCR_STOP_2         BIT(2)
#define LCR_DLAB_DISABLE_MASK 0x7F /* Mask to disable Divisor Latch Access Bit */
#define LCR_PARITY_EVEN    (BIT(3) | BIT(4))
#define LCR_DLAB           BIT(7)

/* IER (Interrupt Enable Register) Flags */
#define IER_ENREC_INT      BIT(0) /* Enable Received Data Available Interrupt */
#define IER_ENT_INT        BIT(1) /* Enable Transmitter Holding Register Empty Interrupt */
#define IER_EN_LS_INT      BIT(2) /* Enable Receiver Line Status Interrupt */

/* FCR (FIFO Control Register) Flags */
#define FCR_EN_1           BIT(0) /* Enable FIFOs */

/* IIR (Interrupt Identification Register) Flags */
#define IIR_INT_NOT_PENDING BIT(0)
#define IIR_ID_MASK        0x0E
#define IIR_RX_DATA        0x04
#define IIR_CHAR_TIMEOUT   0x0C

/* LSR (Line Status Register) Flags */
#define LSR_RX_DATA        BIT(0)

/* Function Prototypes */

// Register Access Functions (Getters)
int get_lcr(uint8_t *lcr);
int get_ier(uint8_t *p);
int get_iir(uint8_t *iir);
int get_lsr(uint8_t *lsr);

// Setup/Configuration Functions
int set_bit_rate(uint16_t bit_rate);
int setup_lcr(int length, int stop);
int set_fcr(uint8_t fcr);
int fifo_en();
int ier_enable_transmit_lsr();

// Interrupt Management Functions
int ier_enable_receive();
int serial_subscribe_int(uint8_t *bit_no);
 
// Operational Functions
int send_char(uint8_t char_send);

// Cleanup Functions
int serial_port_undo();

#endif /* _SERIAL_PORT_H_ */
