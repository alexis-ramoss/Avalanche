#ifndef _KBD_SCANCODES_H_
#define _KBD_SCANCODES_H_

int hero_action(uint8_t scancode);

#define SCAN_MAKE_ESC 0x01
#define SCAN_BREAK_ESC 0x81

#define SCAN_MAKE_W 0x11
#define SCAN_BREAK_W 0x91

#define SCAN_MAKE_A 0x1E
#define SCAN_BREAK_A 0x9E

#define SCAN_MAKE_S 0x1F
#define SCAN_BREAK_S 0x9F

#define SCAN_MAKE_D 0x20
#define SCAN_BREAK_D 0xA0

#define SCAN_MAKE_SPACE 0x39
#define SCAN_BREAK_SPACE 0xB9

#endif //_KBD_SCANCODES_H_
