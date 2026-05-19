#ifndef _SNOWY_MOUNTAINS_H_
#define _SNOWY_MOUNTAINS_H_

#include <lcom/xpm.h>

static xpm_row_t const snowy_mountains_xpm[] = {
    "32 16 5", /* number of columns and rows, in pixels, and colors */
    "  11",    /* ' ' denotes color value 11 (sky/light blue) */
    ". 15",    /* '.' denotes color value 15 (white snow) */
    "* 7",     /* '*' denotes color value 7 (shadow/light gray) */
    "x 8",     /* 'x' denotes color value 8 (mountain rock/dark gray) */
    "@ 0",     /* '@' denotes color value 0 (base/black) */
    "                                ", /* pixels */
    "           .                    ",
    "          ...                   ",
    "         .*...         .        ",
    "        .xx*...       ...       ",
    "       .xxxx*...     .*...      ",
    "      .xxxxxx*...   .xx*...     ",
    "     .xxxxxxxx*... .xxxx*...    ",
    "    .xxxxxxxxxx*...xxxxxx*...   ",
    "   .xxxxxxxxxxxx*x.xxxxxxx*...  ",
    "  .xxxxxxxxxxxxxx.xxxxxxxxx*... ",
    " .xxxxxxxxxxxxxxxxxxxxxxxxxx*...",
    "@@xxxxxxxxxxxxxxxxxxxxxxxxxxx@@@",
    "@@@@@@xxxxxxxxxxxxxxxxxxxx@@@@@@",
    "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@",
    "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@"};

#endif
