#include <lcom/lcf.h>

#include <stdlib.h>

#include "prefs.h"
#include "game.h"
#include "snowball_model.h"
#include "timer.h"

#define SNOWBALL_GRAVITY 0.20f
#define SPAWN_INTERVAL_SECONDS 10

#define SPAWN_DIFFICULTY_DEBUFF_SECONDS 2

static snowball_t snowballs[MAX_SNOWBALLS];
static int last_spawn_tick = 0;

#define SNOWBALL_BOUNCE_BOOST 1.15f

static const int snowball_radius[SNOWBALL_SIZE_COUNT] = {42, 28, 16};
static const float snowball_bounce_speed[SNOWBALL_SIZE_COUNT] = {
    7.2f * SNOWBALL_BOUNCE_BOOST,
    6.3f * SNOWBALL_BOUNCE_BOOST,
    5.5f * SNOWBALL_BOUNCE_BOOST
};
static const float snowball_horizontal_speed[SNOWBALL_SIZE_COUNT] = {2.0f, 2.4f, 2.9f};
static const int snowball_points[SNOWBALL_SIZE_COUNT] = {100, 200, 400};

static int get_ground_y() {
    return GROUND_LEVEL_HEIGHT;
}

static int get_max_x_for_radius(int radius) {
    return (H_RES - 1) - radius;
}

int snowball_get_radius(SnowballSize size) {
    if (size >= SNOWBALL_SIZE_COUNT) {
        return 0;
    }

    return snowball_radius[size];
}

static int find_free_slot() {
    for (int i = 0; i < MAX_SNOWBALLS; i++) {
        if (!snowballs[i].active) {
            return i;
        }
    }

    return -1;
}

static void spawn_ball(SnowballSize size, float x, float y, float vx, float vy) {
    int slot = find_free_slot();
    if (slot < 0) {
        return;
    }

    int radius = snowball_get_radius(size);

    if (x < radius) {
        x = radius;
    }

    if (x > get_max_x_for_radius(radius)) {
        x = get_max_x_for_radius(radius);
    }

    if (y < radius) {
        y = radius;
    }

    if (y > get_ground_y() - radius) {
        y = get_ground_y() - radius;
    }

    snowballs[slot].active = true;
    snowballs[slot].size = size;
    snowballs[slot].x = x;
    snowballs[slot].y = y;
    snowballs[slot].vx = vx;
    snowballs[slot].vy = vy;
}

static void spawn_random_large_ball() {
    int radius = snowball_get_radius(SNOWBALL_LARGE);
    int x = radius + rand() % (H_RES - (2 * radius));
    int dir = (rand() % 2 == 0) ? -1 : 1;

    spawn_ball(SNOWBALL_LARGE, (float)x, (float)(radius + 20),
               dir * snowball_horizontal_speed[SNOWBALL_LARGE],
               -snowball_bounce_speed[SNOWBALL_LARGE]);
}

void snowballs_init() {
    for (int i = 0; i < MAX_SNOWBALLS; i++) {
        snowballs[i].active = false;
    }

    srand((unsigned int)get_int_counter());
    last_spawn_tick = get_int_counter();

    spawn_ball(SNOWBALL_LARGE, (float)(H_RES / 2),
               (float)(snowball_get_radius(SNOWBALL_LARGE) + 20),
               snowball_horizontal_speed[SNOWBALL_LARGE],
               -snowball_bounce_speed[SNOWBALL_LARGE]);
}

static void split_snowball(int idx) {
    snowball_t hit = snowballs[idx];

    snowballs[idx].active = false;

    if (hit.size == SNOWBALL_SMALL) {
        return;
    }

    SnowballSize child_size = (SnowballSize)(hit.size + 1);
    float child_vy = -snowball_bounce_speed[child_size];
    float child_speed = snowball_horizontal_speed[child_size];

    spawn_ball(child_size, hit.x, hit.y, -child_speed, child_vy);
    spawn_ball(child_size, hit.x, hit.y, child_speed, child_vy);
}

static bool does_harpoon_hit_ball(const snowball_t *ball, int x, int y1, int y2) {
    int radius = snowball_get_radius(ball->size);
    int cx = (int)ball->x;
    int cy = (int)ball->y;

    int closest_y = cy;

    if (cy < y1) {
        closest_y = y1;
    } else if (cy > y2) {
        closest_y = y2;
    }

    int dx = x - cx;
    int dy = closest_y - cy;

    return (dx * dx + dy * dy) <= radius * radius;
}

static int clamp_int(int value, int min, int max) {
    if (value < min) {
        return min;
    }

    if (value > max) {
        return max;
    }

    return value;
}

bool snowballs_hit_player(int player_x, int player_y, int player_w, int player_h) {
    int player_right = player_x + player_w;
    int player_bottom = player_y + player_h;

    for (int i = 0; i < MAX_SNOWBALLS; i++) {
        if (!snowballs[i].active) {
            continue;
        }

        int radius = snowball_get_radius(snowballs[i].size);
        int cx = (int)snowballs[i].x;
        int cy = (int)snowballs[i].y;

        int closest_x = clamp_int(cx, player_x, player_right);
        int closest_y = clamp_int(cy, player_y, player_bottom);

        int dx = cx - closest_x;
        int dy = cy - closest_y;

        if (dx * dx + dy * dy <= radius * radius) {
            return true;
        }
    }

    return false;
}

bool snowballs_hit_by_harpoon(int harpoon_x, int y_top, int y_bottom) {
    if (y_top > y_bottom) {
        int tmp = y_top;
        y_top = y_bottom;
        y_bottom = tmp;
    }

    int hit_idx = -1;
    float best_y = -1.0f;

    for (int i = 0; i < MAX_SNOWBALLS; i++) {
        if (!snowballs[i].active) {
            continue;
        }

        if (does_harpoon_hit_ball(&snowballs[i], harpoon_x, y_top, y_bottom)) {
            if (snowballs[i].y > best_y) {
                best_y = snowballs[i].y;
                hit_idx = i;
            }
        }
    }

    if (hit_idx >= 0) {
        int points = snowball_points[snowballs[hit_idx].size];
        split_snowball(hit_idx);
        return points;
    }

    return 0;
}

void snowballs_update() {
    int spawn_interval = (SPAWN_INTERVAL_SECONDS - get_difficulty() * SPAWN_DIFFICULTY_DEBUFF_SECONDS ) * (int)sys_hz();
    int now = get_int_counter();

    if (now - last_spawn_tick >= spawn_interval) {
        spawn_random_large_ball();
        last_spawn_tick = now;
    }

    for (int i = 0; i < MAX_SNOWBALLS; i++) {
        if (!snowballs[i].active) {
            continue;
        }

        snowball_t *ball = &snowballs[i];
        int radius = snowball_get_radius(ball->size);

        ball->vy += SNOWBALL_GRAVITY;
        ball->x += ball->vx;
        ball->y += ball->vy;

        if (ball->x - radius <= 0) {
            ball->x = radius;
            ball->vx = -ball->vx;
        } else if (ball->x + radius >= H_RES - 1) {
            ball->x = get_max_x_for_radius(radius);
            ball->vx = -ball->vx;
        }

        if (ball->y - radius < 0) {
            ball->y = radius;
            ball->vy = 0;
        }

        if (ball->y + radius >= get_ground_y()) {
            ball->y = get_ground_y() - radius;
            ball->vy = -snowball_bounce_speed[ball->size];
        }
    }
}

size_t get_snowball_count() {
    size_t count = 0;

    for (int i = 0; i < MAX_SNOWBALLS; i++) {
        if (snowballs[i].active) {
            count++;
        }
    }

    return count;
}

snowball_t *get_snowballs() {
    return snowballs;
}
