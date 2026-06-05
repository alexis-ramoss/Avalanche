#include <lcom/lcf.h>
#include "graphics_card.h"
#include "assets/cursor_large.xpm"
#include "assets/cursor_small.xpm"
#include "cursor_view.h"
#include "cursor_model.h"
#include "prefs.h"


static xpm_image_t img_cursor_small;
static xpm_image_t img_cursor_large;

int load_cursor() {
    uint8_t *pixmap = xpm_load((xpm_map_t)cursor_small_xpm, XPM_8_8_8, &img_cursor_small);

    if (pixmap == NULL) {
        return 1;
    }

    pixmap = xpm_load((xpm_map_t)cursor_large_xpm, XPM_8_8_8, &img_cursor_large);

    if (pixmap == NULL) {
        return 1;
    }

    return 0;
}

void unload_cursor() {
    if (img_cursor_small.bytes) {
        free(img_cursor_small.bytes);
        img_cursor_small.bytes = NULL;
    }

    if (img_cursor_large.bytes) {
        free(img_cursor_large.bytes);
        img_cursor_large.bytes = NULL;
    }
}

int draw_cursor() {

    position pos = get_cursor_position();
    if (vg_draw_sprite(pos.x, pos.y, is_cursor_small() ? img_cursor_small : img_cursor_large) != OK) {
        return 1;
    }
    return 0;
}
