#ifndef FUJIPET_H
#define FUJIPET_H

#include <stdint.h>
#include <conio.h>
#include <peekpoke.h>

// Include main.h to get common definitions
#include "main.h"

// Double buffer screen memory addresses
// We'll use a simpler approach with just one off-screen buffer
#define SCREEN_SIZE 960  // Size of the screen buffer (40x24)

// ANTIC screen memory pointer (SAVMSC) at 0x58,0x59
#define SAVMSC 0x58  // Screen memory pointer low byte
#define SAVMSC_HIGH 0x59  // Screen memory pointer high byte

// Function declarations for Atari-specific graphics
void init_graphics(void);
void draw_load_screen(void);
void wait_for_key_and_clear(void);
void draw_egg(void);
void draw_pet_baby(void);
void draw_pet_child(void);
void draw_pet_teenager(void);
void draw_pet_adult(void);
void draw_pet_dead(void);

// Expanded pet display function - for larger 3x3 character grid
void draw_pet_expanded(PetStage stage, unsigned char anim_frame);

// Extended border for 3x3 pet display
void draw_3x3_pet_border(void);
void draw_status_bar(void);
void draw_action_icons(void);

// Double buffering functions
void init_double_buffer(void);
void swap_screen_buffers(void);
void clear_back_buffer(void);

// Sound effect functions
void play_hatch_sound(void);
void play_baby_to_child_sound(void);
void play_child_to_teen_sound(void);
void play_teen_to_adult_sound(void);
void play_death_sound(void);

// Background color and border functions
void set_background_for_stage(PetStage stage);
void draw_pet_border(void);

// Character set management functions
void wait_for_vblank(void);
void load_custom_charset(void);
void restore_original_charset(void);

// Animation functions
void animate_pet(void);
void update_pet_animation(void);
void load_animation_frame(unsigned char frame_number);

// Expanded pet display
void draw_3x3_pet_border(void);
void draw_pet_expanded(PetStage stage, unsigned char anim_frame);

// Character codes for the frog tiles
#define FROG_CHILD_TILE_TL_CODE 204
#define FROG_CHILD_TILE_TR_CODE 205
#define FROG_CHILD_TILE_BL_CODE 206
#define FROG_CHILD_TILE_BR_CODE 207

#endif // FUJIPET_H
