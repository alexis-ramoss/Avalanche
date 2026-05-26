#ifndef _HERO_MODEL_H_
#define _HERO_MODEL_H_

typedef struct {
    int x;          
    int y;          
    char sprite_num;
} Hero;

void hero_init(int x, int y);

void hero_move(int dx, int dy);

Hero* get_hero();

#endif //_HERO_MODEL_H_
