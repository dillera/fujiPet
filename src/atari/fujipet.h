#ifndef FUJIPET_H
#define FUJIPET_H

#include <stdint.h>
#include "pet_tiles.h"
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
void wait_for_key_and_clear(void);
void draw_egg(void);
void wait_for_vblank(void);


// Expanded pet display function - for larger 3x3 character grid
void draw_pet_expanded(PetStage stage);

// Extended border for 3x3 pet display

void draw_status_bar(void);
void draw_action_icons(void);

// Double buffering functions
void init_double_buffer(void);
void swap_screen_buffers(void);
void clear_back_buffer(void);
void draw_full_screen(void);

// Sound effect functions
void play_hatch_sound(void);
void play_baby_to_child_sound(void);
void play_child_to_teen_sound(void);
void play_teen_to_adult_sound(void);
void play_death_sound(void);

// Background color and border functions
void set_background_for_stage(PetStage stage);

// Pet logic and rendering declarations
void animate_pet(void);
void update_pet_animation(void);


#endif // FUJIPET_H
