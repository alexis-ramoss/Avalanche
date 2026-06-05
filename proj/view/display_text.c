#include <lcom/lcf.h>
#include "graphics_card.h"
#include "assets/ui/atlas_large.xpm"
#include "assets/ui/atlas_small.xpm"
#include "game.h"
#include "display_text.h"

static xpm_image_t img_atlas_large;
static xpm_image_t img_atlas_small;

int load_atlas() {
    uint8_t *pixmap = xpm_load((xpm_map_t)atlas_large_xpm, XPM_8_8_8, &img_atlas_large);

    if (pixmap == NULL) {
        return 1;
    }

    pixmap = xpm_load((xpm_map_t)atlas_small_xpm, XPM_8_8_8, &img_atlas_small);

    if (pixmap == NULL) {
        return 1;
    }

    return 0;
}

void unload_atlas() {
    if (img_atlas_large.bytes) {
        free(img_atlas_large.bytes);
        img_atlas_large.bytes = NULL;
    }

    if (img_atlas_small.bytes) {
        free(img_atlas_small.bytes);
        img_atlas_small.bytes = NULL;
    }
}

uint32_t get_letter_offset(char c, uint8_t size) {
    uint8_t index = 0; // default

    if (c == '-') {
        index = 0;
    } else if (c == '.') {
        index = 1;
    } else if (c == '/') {
        index = 2;
    } else if (c >= '0' && c <= '9') {
        index = 3 + (c - '0');
    } else if (c >= 'A' && c <= 'Z') {
        index = 14 + (c - 'A');
    } else if (c >= 'a' && c <= 'z') {
        index = 14 + (c - 'a');
    }

    uint16_t width = size;
    uint16_t height = width == SMALL_FONT_W ? SMALL_FONT_H : LARGE_FONT_H;
    uint16_t atlas_width = FONT_COLS * width;

    uint16_t col = index % FONT_COLS;
    uint16_t row = index / FONT_COLS;

    return 3 * (row * height * atlas_width + col * width);
}

int draw_text(const char* text, uint16_t x, uint16_t y, uint8_t size, uint32_t color) {
    xpm_image_t atlas = size == SMALL_FONT_W ? img_atlas_small : img_atlas_large;
    uint8_t* bytes = atlas.bytes;
    int i = 0;
    char c;
    while ((c = text[i++])) {
        if(draw_letter(c, x, y, size, color, bytes)) {
            return 1;
        }
        x += size;
    }
    return 0;
}

int draw_text_centered(const char* text, uint16_t x, uint16_t y, uint8_t size, uint32_t color) {
    uint16_t width = size;
    uint16_t height = width == SMALL_FONT_W ? SMALL_FONT_H : LARGE_FONT_H;

    uint16_t length = 0;
    while(text[length]) length++;

    return draw_text(text, x - width * length / 2, y - height / 2, size, color);
}

int draw_letter(char c, uint16_t x, uint16_t y, uint8_t size, uint32_t color, uint8_t* bytes) {
    bytes += get_letter_offset(c, size);
    uint16_t width = size;
    uint16_t height = width == SMALL_FONT_W ? SMALL_FONT_H : LARGE_FONT_H;
    const uint32_t white = 0x00FFFFFF;

    for (uint16_t i = 0; i < height; i++) {
        if (y + i >= V_RES)
            break; // Vertical clipping
        for (uint16_t j = 0; j < width; j++) {
            if (x + j >= H_RES)
                break; // Horizontal clipping

            uint32_t atlas_color = 0;
            memcpy(&atlas_color, bytes + (i * width * FONT_COLS + j) * 3, 3);

            if (atlas_color == white) {
                if (vg_draw_pixel(x + j, y + i, color) != OK)
                    return 1;
            }
        }
    }
    return 0;
}
