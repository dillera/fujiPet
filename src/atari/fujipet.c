#include "fujipet.h"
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

// Memory locations for our character set - ensure proper alignment
// Putting this higher in memory to avoid conflicts
#define CHARSET_MEM_ADDR 0xB000  // Aligned on 1K boundary

// Original character set location
unsigned char original_chbas;

// Animation globals
extern unsigned char current_animation_frame;
unsigned char animation_delay_counter = 0;
#define MAX_ANIMATION_FRAMES 2
#define ANIMATION_DELAY 5

// Function to wait for vertical blank to avoid screen artifacts
inline void wait_for_vblank(void) {
    while (!(PEEK(VBLANK_STATUS) & 0x04)) {}
}

void draw_load_screen(void) {
    // Draw a simple border
    unsigned char i;
    
    // Top and bottom borders
    for (i = 1; i < 39; i++) {
        cputcxy(i, 0, 0x60);  // Horizontal line
        cputcxy(i, 23, 0x60); // Horizontal line
    }
    
    // Side borders
    for (i = 1; i < 23; i++) {
        cputcxy(0, i, 0x5E);  // Vertical line
        cputcxy(39, i, 0x5E); // Vertical line
    }
    
    // Corners
    cputcxy(0, 0, 0x5B);    // Top-left corner
    cputcxy(39, 0, 0x5D);   // Top-right corner
    cputcxy(0, 23, 0x5C);   // Bottom-left corner
    cputcxy(39, 23, 0x5F);  // Bottom-right corner
    
    // Title
    cputsxy(12, 2, "  F U J I N E T  ");
    cputsxy(12, 4, "      P E T      ");
    cputsxy(10, 22, "press a key to continue");
}

void wait_for_key_and_clear(void) {
    cgetc();
    clrscr();
}

// Custom character data for a 2x2 frog (child stage)
// Each character is 8 bytes, 1 byte per row of 8 pixels.
// Bit set (1) = pixel on, Bit clear (0) = pixel off.


// --- Tomagotchi-style 3x3 pet tiles ---
// Top-Left
unsigned char frog_child_tile_tl[] = {
    0x00, // ........
    0x1C, // ...XXX..
    0x3E, // ..XXXXX.
    0x3F, // ..XXXXXX
    0x3F, // ..XXXXXX
    0x1F, // ...XXXXX
    0x0E, // ....XXX.
    0x00  // ........
};
// Top-Center
unsigned char frog_child_tile_tc[] = {
    0x07, // .....XXX
    0x1F, // ...XXXXX
    0x3F, // ..XXXXXX
    0x7F, // .XXXXXXX
    0x7F, // .XXXXXXX
    0x3F, // ..XXXXXX
    0x1F, // ...XXXXX
    0x07  // .....XXX
};
// Top-Right
unsigned char frog_child_tile_tr[] = {
    0x00, // ........
    0x38, // ..XXX...
    0x7C, // .XXXXX..
    0xFC, // XXXXXXX.
    0xFC, // XXXXXXX.
    0xF8, // XXXXX...
    0x70, // .XXX....
    0x00  // ........
};
// Middle-Left
unsigned char frog_child_tile_ml[] = {
    0x00, // ........
    0x3E, // ..XXXXX.
    0x7F, // .XXXXXXX
    0x7F, // .XXXXXXX
    0x7F, // .XXXXXXX
    0x7F, // .XXXXXXX
    0x3E, // ..XXXXX.
    0x00  // ........
};
// Middle-Center (face)
unsigned char frog_child_tile_mc[] = {
    0x1C, // ...XXX..
    0x3E, // ..XXXXX.
    0x7F, // .XXXXXXX
    0x6B, // .XX.1011 (eyes)
    0x7F, // .XXXXXXX
    0x5D, // .1011101 (mouth)
    0x3E, // ..XXXXX.
    0x1C  // ...XXX..
};
// Middle-Right
unsigned char frog_child_tile_mr[] = {
    0x00, // ........
    0x7C, // .XXXXX..
    0xFE, // XXXXXXX.
    0xFE, // XXXXXXX.
    0xFE, // XXXXXXX.
    0xFE, // XXXXXXX.
    0x7C, // .XXXXX..
    0x00  // ........
};
// Bottom-Left
unsigned char frog_child_tile_bl[] = {
    0x00, // ........
    0x0E, // ....XXX.
    0x1F, // ...XXXXX
    0x3F, // ..XXXXXX
    0x3F, // ..XXXXXX
    0x1F, // ...XXXXX
    0x0E, // ....XXX.
    0x00  // ........
};
// Bottom-Center
unsigned char frog_child_tile_bc[] = {
    0x07, // .....XXX
    0x1F, // ...XXXXX
    0x3F, // ..XXXXXX
    0x7F, // .XXXXXXX
    0x3F, // ..XXXXXX
    0x1F, // ...XXXXX
    0x07, // .....XXX
    0x00  // ........
};
// Bottom-Right
unsigned char frog_child_tile_br[] = {
    0x00, // ........
    0x70, // .XXX....
    0xF8, // XXXXX...
    0xFC, // XXXXXXX.
    0xFC, // XXXXXXX.
    0xF8, // XXXXX...
    0x70, // .XXX....
    0x00  // ........
};

// Animation frame 2 - blinking/moving tiles
// Blinking effect for frog child - frame 2
unsigned char frog_child_tile_tl_f2[] = {
    0x30, // ..XX....
    0x70, // .XXXX...
    0x70, // .XXXX...
    0x00, // ........  <-- Eyes closed
    0x38, // .XXX....
    0xF0, // XXXX....
    0xF8, // XXXXX...
    0x70  // .XXXX...
};

unsigned char frog_child_tile_tr_f2[] = {
    0x0C, // ....XX..
    0x1E, // ...XXXX.
    0x1E, // ...XXXX.
    0x00, // ........  <-- Eyes closed
    0x0E, // ....XXX.
    0x0F, // ....XXXX
    0x1F, // ...XXXXX
    0x1E  // ...XXXX.
};

unsigned char frog_child_tile_bl_f2[] = {
    0x30, // ..XX....
    0x70, // .XXXX...
    0xF8, // XXXXX...
    0xFC, // XXXXXX..
    0x7E, // .XXXXXX.  <-- Leg moved
    0x38, // ..XXX...
    0x18, // ...XX...
    0x08  // ....X...
};

unsigned char frog_child_tile_br_f2[] = {
    0x0C, // ....XX..
    0x1E, // ...XXXX.
    0x1F, // ...XXXXX
    0x3F, // ..XXXXXX
    0x7E, // .XXXXXX.  <-- Leg moved
    0x1C, // ...XXX..
    0x18, // ...XX...
    0x10  // ...X....
};

// Animation frames for teenager stage
unsigned char frog_teen_tile_tl_f2[] = {
    0x18, // ...XX...
    0x3C, // ..XXXX..
    0x7E, // .XXXXXX.
    0x00, // ........  <-- Eyes closed
    0x3C, // ..XXXX..
    0x7E, // .XXXXXX.
    0x7F, // .XXXXXXX
    0x3E  // ..XXXXX.
};

unsigned char frog_teen_tile_tr_f2[] = {
    0x18, // ...XX...
    0x3C, // ..XXXX..
    0x7E, // .XXXXXX.
    0x00, // ........  <-- Eyes closed
    0x3C, // ..XXXX..
    0x7E, // .XXXXXX.
    0xFE, // XXXXXXX.
    0x7C  // .XXXXX..
};

// Animation frames for adult stage
unsigned char frog_adult_tile_tl_f2[] = {
    0x0C, // ....XX..
    0x1E, // ...XXXX.
    0x3F, // ..XXXXXX
    0x00, // ........  <-- Eyes closed
    0x7F, // .XXXXXXX
    0x7F, // .XXXXXXX
    0x7F, // .XXXXXXX
    0x3F  // ..XXXXXX
};

unsigned char frog_adult_tile_tr_f2[] = {
    0x30, // ..XX....
    0x78, // .XXXX...
    0xFC, // XXXXXX..
    0x00, // ........  <-- Eyes closed
    0xFE, // XXXXXXX.
    0xFE, // XXXXXXX.
    0xFE, // XXXXXXX.
    0xFC  // XXXXXX..
};

// Custom character data for a 2x2 frog (teenager stage)
// Each character is 8 bytes, 1 byte per row of 8 pixels.
unsigned char frog_teen_tile_tl[] = {
    0x18, // ...XX...
    0x3C, // ..XXXX..
    0x7E, // .XXXXXX.
    0x7E, // .XXXXXX.
    0x3C, // ..XXXX..
    0x7E, // .XXXXXX.
    0x7F, // .XXXXXXX
    0x3E  // ..XXXXX.
};

unsigned char frog_teen_tile_tr[] = {
    0x18, // ...XX...
    0x3C, // ..XXXX..
    0x7E, // .XXXXXX.
    0x7E, // .XXXXXX.
    0x3C, // ..XXXX..
    0x7E, // .XXXXXX.
    0xFE, // XXXXXXX.
    0x7C  // .XXXXX..
};

unsigned char frog_teen_tile_bl[] = {
    0x3E, // ..XXXXX.
    0x7F, // .XXXXXXX
    0x7F, // .XXXXXXX
    0x3F, // ..XXXXXX
    0x1E, // ...XXXX.
    0x0C, // ....XX..
    0x1C, // ...XXX..
    0x36  // ..XX.XX.
};

unsigned char frog_teen_tile_br[] = {
    0x7C, // .XXXXX..
    0xFE, // XXXXXXX.
    0xFE, // XXXXXXX.
    0xFC, // XXXXXX..
    0x78, // .XXXX...
    0x30, // ..XX....
    0x38, // ..XXX...
    0x6C  // .XX.XX..
};

// Custom character data for a 2x2 frog (adult stage)
unsigned char frog_adult_tile_tl[] = {
    0x0C, // ....XX..
    0x1E, // ...XXXX.
    0x3F, // ..XXXXXX
    0x7F, // .XXXXXXX
    0x7F, // .XXXXXXX
    0x7F, // .XXXXXXX
    0x7F, // .XXXXXXX
    0x3F  // ..XXXXXX
};

unsigned char frog_adult_tile_tr[] = {
    0x30, // ..XX....
    0x78, // .XXXX...
    0xFC, // XXXXXX..
    0xFE, // XXXXXXX.
    0xFE, // XXXXXXX.
    0xFE, // XXXXXXX.
    0xFE, // XXXXXXX.
    0xFC  // XXXXXX..
};

unsigned char frog_adult_tile_bl[] = {
    0x3F, // ..XXXXXX
    0x7F, // .XXXXXXX
    0x7F, // .XXXXXXX
    0x7F, // .XXXXXXX
    0x3F, // ..XXXXXX
    0x1F, // ...XXXXX
    0x0F, // ....XXXX
    0x66  // .XX..XX.
};

unsigned char frog_adult_tile_br[] = {
    0xFC, // XXXXXX..
    0xFE, // XXXXXXX.
    0xFE, // XXXXXXX.
    0xFE, // XXXXXXX.
    0xFC, // XXXXXX..
    0xF8, // XXXXX...
    0xF0, // XXXX....
    0x66  // .XX..XX.
};

// Custom character data for a 2x2 dead pet
unsigned char dead_pet_tile_tl[] = {
    0x18, // ...XX...
    0x24, // ..X..X..
    0x42, // .X....X.
    0x81, // X......X
    0x42, // .X....X.
    0x24, // ..X..X..
    0x18, // ...XX...
    0x3C  // ..XXXX..
};

unsigned char dead_pet_tile_tr[] = {
    0x18, // ...XX...
    0x24, // ..X..X..
    0x42, // .X....X.
    0x81, // X......X
    0x42, // .X....X.
    0x24, // ..X..X..
    0x18, // ...XX...
    0x3C  // ..XXXX..
};

unsigned char dead_pet_tile_bl[] = {
    0x7E, // .XXXXXX.
    0xFF, // XXXXXXXX
    0xDB, // XX.XX.XX
    0x99, // X..XX..X
    0x81, // X......X
    0x81, // X......X
    0x81, // X......X
    0xFF  // XXXXXXXX
};

unsigned char dead_pet_tile_br[] = {
    0x7E, // .XXXXXX.
    0xFF, // XXXXXXXX
    0xDB, // XX.XX.XX
    0x99, // X..XX..X
    0x81, // X......X
    0x81, // X......X
    0x81, // X......X
    0xFF  // XXXXXXXX
};

// Character codes to use for the frog child
#define FROG_CHILD_TILE_TL_CODE 204
#define FROG_CHILD_TILE_TR_CODE 205
#define FROG_CHILD_TILE_BL_CODE 206
#define FROG_CHILD_TILE_BR_CODE 207

// Letter positions in ASCII to use for our custom tiles
#define LETTER_H_CODE 72  // ASCII for 'H'
#define LETTER_I_CODE 73  // ASCII for 'I'
#define LETTER_J_CODE 74  // ASCII for 'J'
#define LETTER_K_CODE 75  // ASCII for 'K'

// Letter positions for teenager stage
#define LETTER_L_CODE 76  // ASCII for 'L'
#define LETTER_M_CODE 77  // ASCII for 'M'
#define LETTER_N_CODE 78  // ASCII for 'N'
#define LETTER_O_CODE 79  // ASCII for 'O'

// Letter positions for adult stage
#define LETTER_P_CODE 80  // ASCII for 'P'
#define LETTER_Q_CODE 81  // ASCII for 'Q'
#define LETTER_R_CODE 82  // ASCII for 'R'
#define LETTER_S_CODE 83  // ASCII for 'S'

// Letter positions for dead stage
#define LETTER_T_CODE 84  // ASCII for 'T'
#define LETTER_U_CODE 85  // ASCII for 'U'
#define LETTER_V_CODE 86  // ASCII for 'V'
#define LETTER_W_CODE 87  // ASCII for 'W'

// Debug function to display memory info
void display_memory_info(void) {
    char buffer[40];
    sprintf(buffer, "CHBAS:  $%02X", PEEK(CHBAS_REG));
    cputsxy(0, 0, buffer);
    sprintf(buffer, "CHARSET: $%04X", CHARSET_MEM_ADDR);
    cputsxy(0, 1, buffer);
    sprintf(buffer, "ANIM FRAME: %d", current_animation_frame);
    cputsxy(0, 2, buffer);
}

// Function to load custom characters into a properly aligned memory location
void load_custom_charset(void) {
    // Pointer to Atari's ROM character set - located at 0xE000
    unsigned char *charset_rom = (unsigned char *)0xE000;
    // Pointer to our RAM charset location
    unsigned char *charset_dest = (unsigned char *)CHARSET_MEM_ADDR;
    unsigned int i;
    
    // Store the original character set so we can restore it later
    original_chbas = OS.chbas;
    
    // Copy the entire character set from ROM to our RAM location
    // This copies 128 characters (0-127), each 8 bytes in size, including digits '0'-'9'
    memcpy(charset_dest, charset_rom, 128 * 8);
    // Only overwrite codes 128–136 for custom 3x3 pet tiles
    for (i = 0; i < 8; i++) {
        charset_dest[128 * 8 + i] = frog_child_tile_tl[i]; // Top-left
        charset_dest[129 * 8 + i] = frog_child_tile_tc[i]; // Top-center
        charset_dest[130 * 8 + i] = frog_child_tile_tr[i]; // Top-right
        charset_dest[131 * 8 + i] = frog_child_tile_ml[i]; // Middle-left
        charset_dest[132 * 8 + i] = frog_child_tile_mc[i]; // Middle-center
        charset_dest[133 * 8 + i] = frog_child_tile_mr[i]; // Middle-right
        charset_dest[134 * 8 + i] = frog_child_tile_bl[i]; // Bottom-left
        charset_dest[135 * 8 + i] = frog_child_tile_bc[i]; // Bottom-center
        charset_dest[136 * 8 + i] = frog_child_tile_br[i]; // Bottom-right
    }

    
    // Wait for vertical blank before switching character sets to avoid artifacts
    wait_for_vblank();
    
    // Point CHBAS to our custom character set
    POKE(CHBAS_REG, CHARSET_MEM_ADDR >> 8);
}

// Restore the original character set
void restore_original_charset(void) {
    wait_for_vblank();
    POKE(CHBAS_REG, original_chbas);
}

// Debug: Print CHBAS and first bytes of custom charset for codes 128-136
void debug_print_custom_charset(void) {
    char buf[40];
    unsigned char *charset = (unsigned char *)CHARSET_MEM_ADDR;
    unsigned char chbas = PEEK(CHBAS_REG);
    int code; // cc65 requires declarations before code
    cputsxy(0, 5, "CHBAS:");
    sprintf(buf, "$%02X", chbas);
    cputsxy(8, 5, buf);
    for (code = 128; code <= 136; code++) {
        sprintf(buf, "%3d: %02X %02X %02X %02X %02X %02X %02X %02X", code,
            charset[code * 8 + 0], charset[code * 8 + 1], charset[code * 8 + 2], charset[code * 8 + 3],
            charset[code * 8 + 4], charset[code * 8 + 5], charset[code * 8 + 6], charset[code * 8 + 7]);
        cputsxy(0, 6 + (code - 128), buf);
    }
}

void init_graphics(void) {
    // Turn off screen to avoid artifacts during setup
    POKE(559, 0); // SDMCTL - disable DMA
    
    // Set graphics mode (GRAPHICS 0 - text mode)
    POKE(87, MODE_TEXT0); // Current graphics mode
    
    // Set colors - these are OS shadow registers for hardware registers
    POKE(COLOR0_REG, 0);   // Black background
    POKE(COLOR1_REG, 14);  // Bright text luminance
    POKE(COLOR2_REG, 2);   // Green text color
    
    // Set priority control - characters over playfield
    POKE(GPRIOR_REG, GTIA_PRIOR_NORMAL);
    
    // Clear the screen
    clrscr();
    
    // Load our custom character set (this will also save the original)
    load_custom_charset();
    
    // Configure display for normal width and enable display list DMA
    POKE(559, DMACTL_NORMAL);  // SDMCTL - Normal playfield width with DMA on
    
    // Initialize the double buffering system
    init_double_buffer();
    
    // Draw the initial screen
    draw_load_screen();
    
    // For debugging - display memory information
    // display_memory_info();
}

// Draw a consistent border box for the pet display area
void draw_pet_border(void) {
    // Draw box around the pet display area (centered on screen)
    chlinexy(18, 9, 4);  // Top
    chlinexy(18, 12, 4); // Bottom
    cvlinexy(17, 10, 2); // Left
    cvlinexy(21, 10, 2); // Right
    
    // Draw corners
    cputcxy(17, 9, CH_ULCORNER);
    cputcxy(21, 9, CH_URCORNER);
    cputcxy(17, 12, CH_LLCORNER);
    cputcxy(21, 12, CH_LRCORNER);
}

// Draw a larger 3x3 border for expanded pet display
void draw_3x3_pet_border(void) {
    unsigned char x, y;
    // Top and bottom borders
    for (x = 18; x <= 20; x++) {
        cputcxy(x, 8, '-');  // Top
        cputcxy(x, 13, '-'); // Bottom
    }
    // Left and right borders
    for (y = 9; y <= 12; y++) {
        cputcxy(17, y, '|'); // Left
        cputcxy(21, y, '|'); // Right
    }
    // Corners
    cputcxy(17, 8, '+');  // Upper Left
    cputcxy(21, 8, '+');  // Upper Right
    cputcxy(17, 13, '+'); // Lower Left
    cputcxy(21, 13, '+'); // Lower Right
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

// Load animation frame data into character set
void load_animation_frame(unsigned char frame_number) {
    unsigned char *charset = (unsigned char*)(CHARSET_MEM_ADDR);
    unsigned char i;
    PetStage current_stage = g_pet.stage;
    // Wait for vertical blank before modifying character set
    wait_for_vblank();
    // Only ever update codes 128–136 for animation frames
    switch(current_stage) {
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

void draw_egg(void) {
    // Draw pet border
    draw_pet_border();
    
    // Draw egg in the center of the display area
    cputcxy(19, 10, '(');
    cputcxy(20, 10, 'O');
    cputcxy(19, 11, ')');
}

// Draw an expanded pet using 3x3 character grid
void draw_pet_expanded(PetStage stage, unsigned char anim_frame) {
    // Draw a larger border for the expanded pet
    draw_3x3_pet_border();
    
    // Set the background color based on the pet stage
    switch(stage) {
        case PET_STAGE_EGG:
            POKE(COLOR0_REG, 0); // Black
            break;
        case PET_STAGE_BABY:
            POKE(COLOR0_REG, 108); // Light blue
            break;
        case PET_STAGE_CHILD:
            POKE(COLOR0_REG, 184); // Light green
            break;
        case PET_STAGE_TEENAGER:
            POKE(COLOR0_REG, 170); // Light pink
            break;
        case PET_STAGE_ADULT:
            POKE(COLOR0_REG, 88); // Purple
            break;
        case PET_STAGE_DEAD:
            POKE(COLOR0_REG, 2); // Dark gray
            break;
        default:
            break;
    }
    
    // Select animation frames based on pet stage and animation frame
    if (stage == PET_STAGE_EGG) {
        // Egg is a simple animation - just make it pulse
        cputcxy(19, 10, anim_frame ? 'O' : 'o');
    } else if (stage == PET_STAGE_DEAD) {
        // Dead pet - an 'X' with a simple animation
        // Top row
        cputcxy(18, 9, '\\');  // Top-left
        cputcxy(19, 9, ' ');  // Top-center
        cputcxy(20, 9, '/');  // Top-right
        
        // Middle row
        cputcxy(18, 10, ' '); // Middle-left
        cputcxy(19, 10, anim_frame ? 'X' : 'x'); // Middle-center with animation
        cputcxy(20, 10, ' '); // Middle-right
        
        // Bottom row
        cputcxy(18, 11, '/'); // Bottom-left
        cputcxy(19, 11, ' '); // Bottom-center
        cputcxy(20, 11, '\\'); // Bottom-right
    } else {
        // Use our custom character codes for the pet (always 128–136)
        // Top row
        cputcxy(18, 9, 128);  // Top-left
        cputcxy(19, 9, 129);  // Top-center
        cputcxy(20, 9, 130);  // Top-right
        // Middle row
        cputcxy(18, 10, 131); // Middle-left
        cputcxy(19, 10, 132); // Middle-center
        cputcxy(20, 10, 133); // Middle-right
        // Bottom row
        cputcxy(18, 11, 134); // Bottom-left
        cputcxy(19, 11, 135); // Bottom-center
        cputcxy(20, 11, 136); // Bottom-right

    }
}

void draw_pet_baby(void) {
    // Draw pet border
    draw_pet_border();
    
    // Draw the 2x2 baby pet using our custom tiles in positions H I J K
    cputcxy(19, 10, 'H'); // Top-left
    cputcxy(20, 10, 'I'); // Top-right
    cputcxy(19, 11, 'J'); // Bottom-left
    cputcxy(20, 11, 'K'); // Bottom-right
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
            POKE(COLOR0_REG, COLOR_EGG_BG);
            break;
        case PET_STAGE_BABY:
            POKE(COLOR0_REG, COLOR_BABY_BG);
            break;
        case PET_STAGE_CHILD:
            POKE(COLOR0_REG, COLOR_CHILD_BG);
            break;
        case PET_STAGE_TEENAGER:
            POKE(COLOR0_REG, COLOR_TEEN_BG);
            break;
        case PET_STAGE_ADULT:
            POKE(COLOR0_REG, COLOR_ADULT_BG);
            break;
        case PET_STAGE_DEAD:
            POKE(COLOR0_REG, COLOR_DEAD_BG);
            break;
        default:
            POKE(COLOR0_REG, 0); // Default black
            break;
    }
}

void draw_pet_child(void) {
    // Draw pet border
    draw_pet_border();
    
    // Draw the 2x2 frog child pet using our custom tiles in positions H I J K
    // Top row
    cputcxy(19, 10, 'H'); // Top-left
    cputcxy(20, 10, 'I'); // Top-right
    // Bottom row
    cputcxy(19, 11, 'J'); // Bottom-left
    cputcxy(20, 11, 'K'); // Bottom-right
}

void draw_pet_teenager(void) {
    // Draw pet border
    draw_pet_border();
    
    // Draw the 2x2 teenager pet using our custom tiles in positions L M N O
    // Top row
    cputcxy(19, 10, 'L'); // Top-left
    cputcxy(20, 10, 'M'); // Top-right
    // Bottom row
    cputcxy(19, 11, 'N'); // Bottom-left
    cputcxy(20, 11, 'O'); // Bottom-right
}

void draw_pet_adult(void) {
    // Draw pet border
    draw_pet_border();
    
    // Draw the 2x2 adult pet using our custom tiles in positions P Q R S
    // Top row
    cputcxy(19, 10, 'P'); // Top-left
    cputcxy(20, 10, 'Q'); // Top-right
    // Bottom row
    cputcxy(19, 11, 'R'); // Bottom-left
    cputcxy(20, 11, 'S'); // Bottom-right
}

void draw_pet_dead(void) {
    // Draw pet border
    draw_pet_border();
    
    // Draw the 2x2 dead pet using our custom tiles in positions T U V W
    // Top row
    cputcxy(19, 10, 'T'); // Top-left
    cputcxy(20, 10, 'U'); // Top-right
    // Bottom row
    cputcxy(19, 11, 'V'); // Bottom-left
    cputcxy(20, 11, 'W'); // Bottom-right
}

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