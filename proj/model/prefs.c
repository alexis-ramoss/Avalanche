#include "game.h"

static uint8_t fps = 30;

static Difficulty difficulty = EASY;

static bool sound = true;

uint8_t get_fps() { return fps; }

void toggle_fps() { if(fps == 30) fps = 60; else fps = 30; }

Difficulty get_difficulty() { return difficulty; }

void toggle_difficulty() { difficulty = (difficulty + 1) % 3; }

bool is_sound_on() { return sound; }

void toggle_sound() { sound = !sound; }
