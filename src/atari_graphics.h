#ifndef ATARI_GRAPHICS_H
#define ATARI_GRAPHICS_H

#include "pet_tiles.h"

void init_graphics(void);
void draw_egg(unsigned char anim_frame);

void play_hatch_sound(void);

void draw_status_bar(void);
void draw_action_icons(void);

// Load screen helpers
void wait_for_key_and_clear(void);

#endif // ATARI_GRAPHICS_H
