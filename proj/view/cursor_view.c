#include <lcom/lcf.h>
#include "graphics_card.h"
#include "assets/cursor_large.xpm"
#include "assets/cursor_small.xpm"
#include "cursor_view.h"
#include "cursor_model.h"


static xpm_image_t img_cursor;

int load_cursor() {
    uint8_t *pixmap = xpm_load((xpm_map_t)cursor_small_xpm, XPM_8_8_8, &img_cursor);

    if (pixmap == NULL) {
        return 1;
    }

    return 0;
}

void unload_cursor() {
    if (img_cursor.bytes) {
        free(img_cursor.bytes);
        img_cursor.bytes = NULL;
    }
}

int draw_cursor() {

    position pos = get_cursor_position();
    if (vg_draw_sprite(pos.x, pos.y, img_cursor) != OK) {
        return 1;
    }
    return 0;
}
