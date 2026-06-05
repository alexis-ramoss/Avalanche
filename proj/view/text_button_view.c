#include <lcom/lcf.h>
#include "display_text.h"
#include "text_button_model.h"

int draw_text_button(text_button* button) {
    if(draw_text_centered(button->text, button->pos.x, button->pos.y, button->height * 2 / 3, button->color))
        return 1;
    return 0;
}
