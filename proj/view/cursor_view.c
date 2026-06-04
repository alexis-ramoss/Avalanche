#include <lcom/lcf.h>
#include "assets/cursor.xpm"
#include "cursor_view.h"
#include "cursor_model.h"

static xpm_image_t img_cursor;

int load_cursor() {
    uint8_t *pixmap = xpm_load((xpm_map_t)cursor_xpm, XPM_8_8_8, &img_cursor);

    if (pixmap == NULL) {
        return 1;
    }

    return 0;
}

int unload_cursor() {
    if (img_cursor.bytes) {
        free(img_cursor.bytes);
        img_cursor.bytes = NULL;
    }
}

int draw_cursor() {

    if (vg_draw_img(0, 0,  ) != OK) {
        return 1;
    }
    return 0;
}