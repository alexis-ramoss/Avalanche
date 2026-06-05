#ifndef _HUD_MODEL_H_
#define _HUD_MODEL_H_

void hud_init();

void hud_update();

void hud_add_score(int points);

int hud_get_score();

int hud_get_elapsed_seconds();

#endif /* _HUD_MODEL_H_ */
