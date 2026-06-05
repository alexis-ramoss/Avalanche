#ifndef _DISPLAY_TEXT_H_
#define _DISPLAY_TEXT_H_

#include <stdint.h>

#define SMALL_FONT_W 16
#define SMALL_FONT_H 24
#define LARGE_FONT_W 32
#define LARGE_FONT_H 48
#define FONT_COLS 10

int load_atlas();

void unload_atlas();

uint32_t get_letter_offset(char c, uint8_t size);

int draw_text(const char* text, uint16_t x, uint16_t y, uint8_t size, uint32_t color);

int draw_letter(char c, uint16_t x, uint16_t y, uint8_t size, uint32_t color, uint8_t* bytes);

int draw_text_centered(const char* text, uint16_t x, uint16_t y, uint8_t size, uint32_t color);

#endif /* _DISPLAY_TEXT_H_ */
