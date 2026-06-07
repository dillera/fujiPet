#include "fujipet.h"
#include "pet_tiles.h"
#include "main.h"
#include "pet_needs.h"
#include <conio.h>
#include <atari.h> // Standard Atari definitions
#include <stdio.h>
#include <string.h> // For memcpy

// Double buffering is now implemented using a single offscreen buffer in screen_buffer.c

// Graphics modes
#define MODE_TEXT0 0
#define MODE_TEXT1 1
#define MODE_TEXT2 2

// ANTIC Control values
#define DMACTL_NARROW 0x21  // Narrow playfield (32 chars)
#define DMACTL_NORMAL 0x22  // Normal playfield (40 chars)
#define GTIA_PRIOR_NORMAL 0x01 // Normal priority

// System and hardware registers
#define SDLST_REG 0x0230  // Display list pointer
#define SDMCTL_REG 0x022F  // DMA control
#define VBLANK_RTCLOK 0x14    // RTCLOK[2]: increments every frame (VBI-driven)
#define COLOR0_REG 0x02C4   // Background color
#define COLOR1_REG 0x02C5   // Character luminance
#define COLOR2_REG 0x02C6   // Character color
#define COLOR4_REG 0x02C8   // Border color
#define GPRIOR_REG 0x026F   // Priority register
#define GRACTL_REG 0xD01D   // Graphics control

// Sound registers
#define AUDF1 0xD200 // Audio frequency channel 1
#define AUDC1 0xD201 // Audio control channel 1
#define AUDCTL 0xD208 // Audio control

// Lifecycle stage colors (Atari color values)
#define COLOR_EGG_BG 0x00     // Black 
#define COLOR_BABY_BG 0x84    // Light blue
#define COLOR_CHILD_BG 0xC4   // Light green
#define COLOR_TEEN_BG 0xA4    // Light pink
#define COLOR_ADULT_BG 0x64   // Purple
#define COLOR_DEAD_BG 0x02    // Dark gray


// Animation globals
extern unsigned char current_animation_frame;
unsigned char animation_delay_counter = 0;
#define MAX_ANIMATION_FRAMES 2
#define ANIMATION_DELAY 5

// Wait for the OS VBI to tick by watching RTCLOK[2] at $14.
// RTCLOK[2] increments every frame (~60 Hz NTSC / 50 Hz PAL).
void wait_for_vblank(void) {
    unsigned char tick = PEEK(VBLANK_RTCLOK);
    while (PEEK(VBLANK_RTCLOK) == tick) ;
}


void wait_for_key_and_clear(void) {
    cgetc();
    clrscr();
}

// Initialize graphics mode and load custom charset
void init_graphics(void) {
    clrscr();
    POKE(COLOR0_REG, 0x00);
}

// Debug function removed for clean runtime display

// Draw an animated egg centered in the larger border (cols 3-36, rows 1-15).
void draw_egg(void) {
    char egg_char = (current_animation_frame % 2 == 0) ? 'O' : 'o';
    unsigned char pet_x0 = 18;
    unsigned char pet_y0 = 7;
    cputcxy(pet_x0,     pet_y0,     '(');
    cputcxy(pet_x0 + 1, pet_y0,     egg_char);
    cputcxy(pet_x0 + 2, pet_y0,     ')');
    cputcxy(pet_x0,     pet_y0 + 1, '(');
    cputcxy(pet_x0 + 1, pet_y0 + 1, egg_char);
    cputcxy(pet_x0 + 2, pet_y0 + 1, ')');
    cputcxy(pet_x0,     pet_y0 + 2, '(');
    cputcxy(pet_x0 + 1, pet_y0 + 2, egg_char);
    cputcxy(pet_x0 + 2, pet_y0 + 2, ')');
}

// Clean single-line box, cols 3-36 rows 1-15 — no decoration, just lines.
void draw_big_pet_border(void) {
    unsigned char x, y;
    unsigned char box_x0 = 3,  box_y0 = 1;
    unsigned char box_x1 = 36, box_y1 = 15;

    for (x = box_x0 + 1; x < box_x1; ++x) {
        cputcxy(x, box_y0, 0x12);
        cputcxy(x, box_y1, 0x12);
    }
    for (y = box_y0 + 1; y < box_y1; ++y) {
        cputcxy(box_x0, y, 0x13);
        cputcxy(box_x1, y, 0x13);
    }
    cputcxy(box_x0, box_y0, 0x11);
    cputcxy(box_x1, box_y0, 0x05);
    cputcxy(box_x0, box_y1, 0x1A);
    cputcxy(box_x1, box_y1, 0x03);
}

// Animation functions
void update_pet_animation(void) {
    unsigned char delay_threshold;
    unsigned char pet_active = 0;
    
    // Vary animation speed based on pet stage and needs
    switch (g_pet.stage) {
        case PET_STAGE_EGG:
            // Eggs animate slowly
            delay_threshold = ANIMATION_DELAY * 2;
            break;
            
        case PET_STAGE_BABY:
            // Babies are energetic and animate faster
            delay_threshold = ANIMATION_DELAY / 2;
            break;
            
        case PET_STAGE_TEENAGER:
            // Teenagers show more activity when their needs are low
            if (g_pet.needs[NEED_HUNGER] < 40 || g_pet.needs[NEED_HAPPINESS] < 40) {
                delay_threshold = ANIMATION_DELAY / 2;  // Fast when unhappy/hungry
                pet_active = 1;
            } else {
                delay_threshold = ANIMATION_DELAY;      // Normal otherwise
            }
            break;
            
        case PET_STAGE_DEAD:
            // Dead pets barely animate
            delay_threshold = ANIMATION_DELAY * 3;
            break;
            
        default: // Child and adult
            // Standard animation speed with some variation based on happiness
            if (g_pet.needs[NEED_HAPPINESS] > 80) {
                // Happy pets move more energetically
                delay_threshold = ANIMATION_DELAY - 5;
            } else if (g_pet.needs[NEED_HUNGER] < 30) {
                // Hungry pets move less
                delay_threshold = ANIMATION_DELAY + 10;
            } else {
                // Normal animation speed
                delay_threshold = ANIMATION_DELAY;
            }
    }
    
    // Increment animation delay counter
    animation_delay_counter++;
    
    // Update animation frame when delay counter reaches threshold
    if (animation_delay_counter >= delay_threshold) {
        animation_delay_counter = 0;
        
        // Active pets cycle through animation frames differently
        if (pet_active) {
            // More dynamic animation pattern for active pets
            current_animation_frame = (current_animation_frame + 2) % MAX_ANIMATION_FRAMES;
        } else {
            // Standard animation pattern
            current_animation_frame = (current_animation_frame + 1) % MAX_ANIMATION_FRAMES;
        }
        
        // Load custom charset updates the tile display
        load_custom_charset(g_pet.stage);
    }
}

// Draw border + icons once; call this on startup and stage transitions.
void draw_full_screen(void) {
    clrscr();
    draw_big_pet_border();
    draw_action_icons();
}

// Draw an expanded pet using 3x3 character grid
void draw_pet_expanded(PetStage stage) {
    unsigned char pet_x0 = 18;  // centered in cols 3-36
    unsigned char pet_y0 = 7;   // centered in rows 1-15
    unsigned int scr;
    unsigned int row0, row1, row2;

    draw_big_pet_border();

    if (stage == PET_STAGE_EGG) {
        draw_egg();
    } else {
        /* Write screen codes directly to screen RAM to bypass cc65 ATASCII conversion.
           CUSTOM_CHAR_START (96) → charset positions 96-104 (ROM 'a'-'i' area). */
        scr = (unsigned int)OS.savmsc;
        row0 = scr + (unsigned int)pet_y0 * 40U;
        row1 = row0 + 40U;
        row2 = row1 + 40U;
        POKE(row0 + pet_x0,     CUSTOM_CHAR_START + 0);
        POKE(row0 + pet_x0 + 1, CUSTOM_CHAR_START + 1);
        POKE(row0 + pet_x0 + 2, CUSTOM_CHAR_START + 2);
        POKE(row1 + pet_x0,     CUSTOM_CHAR_START + 3);
        POKE(row1 + pet_x0 + 1, CUSTOM_CHAR_START + 4);
        POKE(row1 + pet_x0 + 2, CUSTOM_CHAR_START + 5);
        POKE(row2 + pet_x0,     CUSTOM_CHAR_START + 6);
        POKE(row2 + pet_x0 + 1, CUSTOM_CHAR_START + 7);
        POKE(row2 + pet_x0 + 2, CUSTOM_CHAR_START + 8);
    }
}

// Sound effect functions for each lifecycle stage transition
void play_hatch_sound(void) {
    volatile long i;
    POKE(AUDCTL, 0);        // Set clock mode first (64 kHz base)
    POKE(AUDF1, 80);        // ~790 Hz
    POKE(AUDC1, 0xAC);      // Square wave ($A), volume 12 ($C)
    for (i=0; i<3000; ++i) ;
    POKE(AUDC1, 0);
}

void play_baby_to_child_sound(void) {
    volatile long i;
    POKE(AUDCTL, 0);
    POKE(AUDF1, 60);        // ~1050 Hz
    POKE(AUDC1, 0xAC);      // Square wave, volume 12
    for (i=0; i<2500; ++i) ;
    POKE(AUDC1, 0);
}

void play_child_to_teen_sound(void) {
    volatile long i;
    POKE(AUDCTL, 0);
    POKE(AUDF1, 40);        // ~1568 Hz
    POKE(AUDC1, 0xAC);      // Square wave, volume 12
    for (i=0; i<2500; ++i) ;
    POKE(AUDC1, 0);
}

void play_teen_to_adult_sound(void) {
    volatile long i;
    POKE(AUDCTL, 0);
    POKE(AUDF1, 20);        // ~3047 Hz
    POKE(AUDC1, 0xAC);      // Square wave, volume 12
    for (i=0; i<2000; ++i) ;
    POKE(AUDC1, 0);
}

void play_death_sound(void) {
    volatile long i;
    unsigned char j;    // unsigned char is fine; AUDF is 8-bit
    POKE(AUDCTL, 0);
    for (j = 20; j < 180; j += 10) {   // Increasing AUDF = falling pitch
        POKE(AUDF1, j);
        POKE(AUDC1, 0xA8);  // Square wave, volume 8 (somber)
        for (i=0; i<800; ++i) ;
    }
    POKE(AUDC1, 0);
}

// Function to set background color based on lifecycle stage
void set_background_for_stage(PetStage stage) {
    wait_for_vblank();
    
    switch(stage) {
        case PET_STAGE_EGG:
            POKE(COLOR4_REG, COLOR_EGG_BG);
            break;
        case PET_STAGE_BABY:
            POKE(COLOR4_REG, COLOR_BABY_BG);
            break;
        case PET_STAGE_CHILD:
            POKE(COLOR4_REG, COLOR_CHILD_BG);
            break;
        case PET_STAGE_TEENAGER:
            POKE(COLOR4_REG, COLOR_TEEN_BG);
            break;
        case PET_STAGE_ADULT:
            POKE(COLOR4_REG, COLOR_ADULT_BG);
            break;
        case PET_STAGE_DEAD:
            POKE(COLOR4_REG, COLOR_DEAD_BG);
            break;
        default:
            POKE(COLOR4_REG, 0); // Default black for overall background
            break;
    }
}

// Lifecycle stage names
const char *pet_stage_name(PetStage stage) {
    switch (stage) {
        case PET_STAGE_EGG: return "Egg";
        case PET_STAGE_BABY: return "Baby";
        case PET_STAGE_CHILD: return "Child";
        case PET_STAGE_TEENAGER: return "Teen";
        case PET_STAGE_ADULT: return "Adult";
        case PET_STAGE_DEAD: return "Dead";
        default: return "Unknown";
    }
}

extern unsigned int g_tick_count; 
extern Pet g_pet; 

void draw_status_bar(void) {
    char buf[40];
    unsigned char i, bar_length, value;
    unsigned char current_need;
    
    // Draw a decorative border to separate status area
    cputcxy(0, 20, 0x11);  // Left corner
    for (i = 1; i < 39; i++) {
        // Use alternating characters for a more decorative border
        cputcxy(i, 20, (i % 2) ? 0x12 : '-');
    }
    cputcxy(39, 20, 0x05); // Right corner
    
    // Display pet name and stage — fixed-width so leftovers don't persist
    sprintf(buf, "PET: %-8s", pet_stage_name(g_pet.stage));
    cputsxy(1, 21, buf);
    
    // Display age with clock icon
    sprintf(buf, "AGE: %3u days", g_pet.age / 100); // Normalized age display
    cputsxy(22, 21, buf);
    
    // Display needs as graphical bars
    // Hunger bar (0-10 scale)
    cputsxy(1, 22, "HUNGER: ");
    value = g_pet.needs[NEED_HUNGER] / 10; // Scale to 0-10
    bar_length = value > 10 ? 10 : value;
    
    for (i = 0; i < 10; i++) {
        if (i < bar_length) {
            // Filled bar segments
            cputcxy(9 + i, 22, 0x00); // Heart or block character
        } else {
            // Empty bar segments
            cputcxy(9 + i, 22, '.');
        }
    }
    
    // Happiness bar (0-10 scale)
    cputsxy(22, 22, "HAPPY: ");
    value = g_pet.needs[NEED_HAPPINESS] / 10; // Scale to 0-10
    bar_length = value > 10 ? 10 : value;
    
    for (i = 0; i < 10; i++) {
        if (i < bar_length) {
            // Filled bar segments
            cputcxy(29 + i, 22, '*'); // Star character
        } else {
            // Empty bar segments
            cputcxy(29 + i, 22, '.');
        }
    }
    
    // Display health and cleanliness
    cputsxy(1, 23, "HEALTH: ");
    value = g_pet.needs[NEED_HEALTH] / 10; // Scale to 0-10
    bar_length = value > 10 ? 10 : value;
    
    for (i = 0; i < 10; i++) {
        if (i < bar_length) {
            cputcxy(9 + i, 23, '+'); // Plus sign for health
        } else {
            cputcxy(9 + i, 23, '.');
        }
    }
    
    // Fixed-width need name (max 10 chars) so no leftover text
    sprintf(buf, "NEED: %-10s", get_current_need_name());
    cputsxy(22, 23, buf);
    
    // Check if pet has any pressing needs (any need below threshold)
    current_need = 0xFF; // No need by default
    for (i = 0; i < MAX_NEEDS; i++) {
        if (g_pet.needs[i] < 40) { // Arbitrary threshold
            current_need = i;
            break;
        }
    }
    
    // Add animated attention indicator if there's a pressing need
    if (current_need != 0xFF) {
        // Use animation tick to flash an indicator
        if (g_tick_count % 2) {
            cputcxy(20, 23, '!');
        } else {
            cputcxy(20, 23, ' ');
        }
    }
}

void draw_action_icons(void) {
    unsigned char base_y = 17;
    // 5 icons evenly spaced: centers at cols 4, 12, 20, 28, 36
    cputcxy( 4, base_y, 'F');  cputsxy( 2, base_y+1, "FEED");
    cputcxy(12, base_y, 'P');  cputsxy(10, base_y+1, "PLAY");
    cputcxy(20, base_y, 'C');  cputsxy(17, base_y+1, "CLEAN");
    cputcxy(28, base_y, '+');  cputsxy(26, base_y+1, "MEDS");
    cputcxy(36, base_y, '!');  cputsxy(33, base_y+1, "DISCIP");

    // Arrow on the most urgent need
    {
        unsigned char i;
        unsigned char lowest = 0xFF;
        unsigned char idx = 0;
        const unsigned char icon_x[5] = {4, 12, 20, 28, 36};
        for (i = 0; i < MAX_NEEDS; i++) {
            if (g_pet.needs[i] < lowest) {
                lowest = g_pet.needs[i];
                idx = i;
            }
        }
        if (lowest < 40 && idx < 5) {
            cputcxy(icon_x[idx] - 1, base_y, '>');
        }
    }
}