#ifndef _HERO_VIEW_H_
#define _HERO_VIEW_H_

#define SPRITES_NUM 1

int load_hero();

int load_weapon();

void unload_hero();

void unload_weapon();

int draw_hero(int x, int y, char sprite_num, bool flipped);

int draw_weapon(int x, int y, int height);

#endif //_HERO_VIEW_H_
