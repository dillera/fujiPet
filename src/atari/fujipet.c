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
#define CHBAS_REG 0x02F4  // Character base register
#define SDLST_REG 0x0230  // Display list pointer
#define SDMCTL_REG 0x022F  // DMA control
#define VBLANK_STATUS 0x0D40B // Vertical blank status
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

// Function to wait for vertical blank to avoid screen artifacts
inline void wait_for_vblank(void) {
    while (!(PEEK(VBLANK_STATUS) & 0x04)) {}
}


void wait_for_key_and_clear(void) {
    cgetc();
    clrscr();
}

// Initialize graphics mode and load custom charset
void init_graphics(void) {
    // Set graphics mode (e.g., Graphics 2)
    POKE(87, 18); // Set ANTIC mode
    load_custom_charset();
    clrscr();
    POKE(COLOR0_REG, 0x00); // Set character cell background to black
}

// Debug function to display memory info
void display_memory_info(void) {
    char buffer[40];
    sprintf(buffer, "CHBAS:  $%02X", PEEK(CHBAS_REG));
    cputsxy(0, 0, buffer);
    // Custom charset address now managed in pet_tiles.c
    // cputsxy(0, 1, buffer);
    sprintf(buffer, "ANIM FRAME: %d", current_animation_frame);
    cputsxy(0, 2, buffer);
}

// Draw an animated egg centered in the big border
void draw_egg(void) {
    // Center of 12x12 border is (14,10) for the middle character
    // We'll draw a 3-char tall egg centered at (14,9)-(14,11)
    // Use current_animation_frame to alternate 'O' and 'o' for animation
    char egg_char = (current_animation_frame % 2 == 0) ? 'O' : 'o';
    cputcxy(13, 9, '(');      // Top-left
    cputcxy(14, 9, egg_char); // Top-center (egg body, animated)
    cputcxy(15, 9, ')');      // Top-right
    cputcxy(13, 10, ' ');     // Padding
    cputcxy(14, 10, egg_char); // Center
    cputcxy(15, 10, ' ');     // Padding
    cputcxy(13, 11, '(');     // Bottom-left
    cputcxy(14, 11, egg_char); // Bottom-center
    cputcxy(15, 11, ')');     // Bottom-right
}

// Draw a large 12x12 ATASCII graphics box for the pet
void draw_big_pet_border(void) {
    unsigned char x, y;
    // ATASCII box-drawing codes (solid lines)
    const unsigned char ATASCII_HORIZ = 0x12; // 11 0x0B; 
    const unsigned char ATASCII_VERT  = 0x13; // 12 0x0C; 
    const unsigned char ATASCII_UL    = 0x11; // 14 0x0E;
    const unsigned char ATASCII_UR    = 0x05; // 15  0x0F;
    const unsigned char ATASCII_LL    = 0x1A; // 28 0x1C; 
    const unsigned char ATASCII_LR    = 0x03; // 29 0x1D;
    // Box origin (upper-left corner)
    unsigned char box_x0 = 8;
    unsigned char box_y0 = 4;
    unsigned char box_x1 = box_x0 + 11;
    unsigned char box_y1 = box_y0 + 11;
    // Top and bottom
    for (x = box_x0 + 1; x < box_x1; ++x) {
        cputcxy(x, box_y0, ATASCII_HORIZ);    // Top
        cputcxy(x, box_y1, ATASCII_HORIZ);    // Bottom
    }
    // Sides
    for (y = box_y0 + 1; y < box_y1; ++y) {
        cputcxy(box_x0, y, ATASCII_VERT);     // Left
        cputcxy(box_x1, y, ATASCII_VERT);     // Right
    }
    // Corners
    cputcxy(box_x0, box_y0, ATASCII_UL);
    cputcxy(box_x1, box_y0, ATASCII_UR);
    cputcxy(box_x0, box_y1, ATASCII_LL);
    cputcxy(box_x1, box_y1, ATASCII_LR);
}

// Animation functions
void update_pet_animation(void) {
    // Increment animation delay counter
    animation_delay_counter++;
    
    // Update animation frame when delay counter reaches threshold
    if (animation_delay_counter >= ANIMATION_DELAY) {
        animation_delay_counter = 0;
        current_animation_frame = (current_animation_frame + 1) % MAX_ANIMATION_FRAMES;
        load_animation_frame(current_animation_frame);
    }
}

void load_animation_frame(unsigned char frame_number) {
    unsigned char *charset = (unsigned char*)0xB000;
    unsigned char i;
    wait_for_vblank();
    // Only ever update codes 128–136 for animation frames
    switch(g_pet.stage) {
        case PET_STAGE_EGG:
            // Egg uses standard charset, nothing to animate
            break;
        case PET_STAGE_BABY:
            if (frame_number == 0) {
                for (i = 0; i < 8; i++) {
                    charset[(128 * 8) + i] = frog_child_tile_tl[i];
                    charset[(129 * 8) + i] = frog_child_tile_tc[i];
                    charset[(130 * 8) + i] = frog_child_tile_tr[i];
                    charset[(131 * 8) + i] = frog_child_tile_ml[i];
                    charset[(132 * 8) + i] = frog_child_tile_mc[i];
                    charset[(133 * 8) + i] = frog_child_tile_mr[i];
                    charset[(134 * 8) + i] = frog_child_tile_bl[i];
                    charset[(135 * 8) + i] = frog_child_tile_bc[i];
                    charset[(136 * 8) + i] = frog_child_tile_br[i];
                }
            } else {
                for (i = 0; i < 8; i++) {
                    charset[(128 * 8) + i] = frog_child_tile_tl_f2[i];
                    charset[(129 * 8) + i] = frog_child_tile_tc[i];
                    charset[(130 * 8) + i] = frog_child_tile_tr_f2[i];
                    charset[(131 * 8) + i] = frog_child_tile_ml[i];
                    charset[(132 * 8) + i] = frog_child_tile_mc[i];
                    charset[(133 * 8) + i] = frog_child_tile_mr[i];
                    charset[(134 * 8) + i] = frog_child_tile_bl_f2[i];
                    charset[(135 * 8) + i] = frog_child_tile_bc[i];
                    charset[(136 * 8) + i] = frog_child_tile_br_f2[i];
                }
            }
            break;
        case PET_STAGE_CHILD:
        case PET_STAGE_TEENAGER:
        case PET_STAGE_ADULT:
        case PET_STAGE_DEAD:
            // All later stages use the same tiles for now
            for (i = 0; i < 8; i++) {
                charset[(128 * 8) + i] = frog_child_tile_tl[i];
                charset[(129 * 8) + i] = frog_child_tile_tc[i];
                charset[(130 * 8) + i] = frog_child_tile_tr[i];
                charset[(131 * 8) + i] = frog_child_tile_ml[i];
                charset[(132 * 8) + i] = frog_child_tile_mc[i];
                charset[(133 * 8) + i] = frog_child_tile_mr[i];
                charset[(134 * 8) + i] = frog_child_tile_bl[i];
                charset[(135 * 8) + i] = frog_child_tile_bc[i];
                charset[(136 * 8) + i] = frog_child_tile_br[i];
            }
            break;
            
        default:
            break;
    }
}

// Draw an expanded pet using 3x3 character grid
void draw_pet_expanded(PetStage stage) {
    unsigned char pet_x0 = 13;
    unsigned char pet_y0 = 8;

    // Draw the new large ATASCII border
    draw_big_pet_border();
    
    // Background color is now set by set_background_for_stage() before this is called.
    if (stage == PET_STAGE_EGG) {
        draw_egg();
    } else if (stage == PET_STAGE_DEAD) {
        // Dead pet - an 'X' with a simple animation, centered like the living pet
        // Top row
        cputcxy(pet_x0,     pet_y0,     '\\');  // Top-left (escaped backslash)
        cputcxy(pet_x0 + 1, pet_y0,     ' ');   // Top-center
        cputcxy(pet_x0 + 2, pet_y0,     '/');   // Top-right
        
        // Middle row
        cputcxy(pet_x0,     pet_y0 + 1, ' ');    // Middle-left
        cputcxy(pet_x0 + 1, pet_y0 + 1, (current_animation_frame % 2 == 0) ? 'X' : 'x'); // Middle-center with animation
        cputcxy(pet_x0 + 2, pet_y0 + 1, ' ');    // Middle-right
        
        // Bottom row
        cputcxy(pet_x0,     pet_y0 + 2, '/');    // Bottom-left
        cputcxy(pet_x0 + 1, pet_y0 + 2, ' ');    // Bottom-center
        cputcxy(pet_x0 + 2, pet_y0 + 2, '\\');  // Bottom-right (escaped backslash)
    } else {
        // Use our custom character codes for the pet (always 128–136)
        // Center 3x3 pet in the 12x12 box
        // Top row
        cputcxy(pet_x0,     pet_y0,     128);  // Top-left
        cputcxy(pet_x0 + 1, pet_y0,     129);  // Top-center
        cputcxy(pet_x0 + 2, pet_y0,     130);  // Top-right
        // Middle row
        cputcxy(pet_x0,     pet_y0 + 1, 131); // Middle-left
        cputcxy(pet_x0 + 1, pet_y0 + 1, 132); // Middle-center
        cputcxy(pet_x0 + 2, pet_y0 + 1, 133); // Middle-right
        // Bottom row
        cputcxy(pet_x0,     pet_y0 + 2, 134); // Bottom-left
        cputcxy(pet_x0 + 1, pet_y0 + 2, 135); // Bottom-center
        cputcxy(pet_x0 + 2, pet_y0 + 2, 136); // Bottom-right
    }
}

// Sound effect functions for each lifecycle stage transition
void play_hatch_sound(void) {
    volatile long i;
    POKE(AUDF1, 80);    // Frequency (higher value = lower tone)
    POKE(AUDC1, 0xA2);  // Pure tone, medium volume
    POKE(AUDCTL, 0);    // Audio control
    for (i=0; i<2000; ++i) ; 
    POKE(AUDC1, 0);     // Silence
}

void play_baby_to_child_sound(void) {
    volatile long i;
    POKE(AUDF1, 60);    // Higher tone than hatch
    POKE(AUDC1, 0xA6);  // Pure tone, medium volume
    POKE(AUDCTL, 0);    // Audio control
    for (i=0; i<2000; ++i) ; 
    POKE(AUDC1, 0);     // Silence
}

void play_child_to_teen_sound(void) {
    volatile long i;
    POKE(AUDF1, 40);    // Even higher tone 
    POKE(AUDC1, 0xA8);  // Pure tone, medium-high volume
    POKE(AUDCTL, 0);    // Audio control
    for (i=0; i<2000; ++i) ; 
    POKE(AUDC1, 0);     // Silence
}

void play_teen_to_adult_sound(void) {
    volatile long i;
    POKE(AUDF1, 20);    // High celebratory tone
    POKE(AUDC1, 0xAA);  // Pure tone, high volume
    POKE(AUDCTL, 0);    // Audio control
    for (i=0; i<2000; ++i) ; 
    POKE(AUDC1, 0);     // Silence
}

void play_death_sound(void) {
    volatile long i, j;
    // Descending tones
    for (j = 20; j < 120; j += 10) {
        POKE(AUDF1, j);     // Decreasing tone
        POKE(AUDC1, 0xA6);  // Pure tone, medium volume
        POKE(AUDCTL, 0);    // Audio control
        for (i=0; i<500; ++i) ; 
    }
    POKE(AUDC1, 0);     // Silence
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
    unsigned char i; // Declare variables at the beginning of the function
    
    // Draw a line to separate status area
    for (i = 0; i < 40; i++) {
        cputcxy(i, 20, '-');
    }
    
    // Display tick count
    sprintf(buf, "Tick: %2u", g_tick_count); // Fixed width to align properly
    cputsxy(0, 21, buf);
    
    // Display current stage
    sprintf(buf, "Stage: %s", pet_stage_name(g_pet.stage));
    cputsxy(0, 22, buf);
    
    // Display current need
    sprintf(buf, "Need: %s", get_current_need_name());
    cputsxy(0, 23, buf);
}

void draw_action_icons(void) {
    // TODO: Draw action icons and highlight selected
}