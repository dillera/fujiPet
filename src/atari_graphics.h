#ifndef ATARI_GRAPHICS_H
#define ATARI_GRAPHICS_H

void init_graphics(void);
void draw_egg(void);
void draw_pet_baby(void);
void play_hatch_sound(void);
void draw_pet_child(void);
void draw_pet_teenager(void);
void draw_pet_adult(void);
void draw_status_bar(void);
void draw_action_icons(void);

// Load screen helpers
void draw_load_screen(void);
void wait_for_key_and_clear(void);

#endif // ATARI_GRAPHICS_H
