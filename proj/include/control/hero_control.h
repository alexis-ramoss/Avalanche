#ifndef _HERO_CONTROL_H_
#define _HERO_CONTROL_H_

void hero_update();

void hero_handle_key(uint8_t scancode);

void hero_control_reset();

void hero_control_process_movement();

void fire_weapon();

#endif //_HERO_CONTROL_H_
