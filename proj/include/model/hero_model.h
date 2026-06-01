#ifndef _HERO_MODEL_H_
#define _HERO_MODEL_H_

typedef struct {
    int x;          
    int y;          
    int sprite_num;
} Hero;

#define HERO_WIDTH 60
#define HERO_HEIGHT 80

void hero_init(int x, int y);

void hero_move(int dx, int dy);

Hero* get_hero();

#endif //_HERO_MODEL_H_
