#ifndef _SNOWBALL_MODEL_H_
#define _SNOWBALL_MODEL_H_

#include <stdbool.h>
#include <stddef.h>

typedef enum {
    SNOWBALL_LARGE = 0,
    SNOWBALL_MEDIUM,
    SNOWBALL_SMALL,
    SNOWBALL_SIZE_COUNT
} SnowballSize;

typedef struct {
    bool active;
    float x;
    float y;
    float vx;
    float vy;
    SnowballSize size;
} snowball_t;

#define MAX_SNOWBALLS 32

void snowballs_init();

void snowballs_update();

bool snowballs_hit_by_harpoon(int harpoon_x, int y_top, int y_bottom);

bool snowballs_hit_player(int player_x, int player_y, int player_w, int player_h);

size_t get_snowball_count();

snowball_t *get_snowballs();

int snowball_get_radius(SnowballSize size);

#endif /* _SNOWBALL_MODEL_H_ */
