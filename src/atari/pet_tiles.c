#include "pet_tiles.h"
#include <string.h>
#include <peekpoke.h>
#include <atari.h>
#include "main.h"
#include <stdio.h>

// Memory locations for our character set - ensure proper alignment
#define CHARSET_MEM_ADDR 0xB000  // Aligned on 1K boundary
#define CHBAS_REG (*(volatile unsigned char*)0x02F4)

unsigned char original_chbas;

// --- Tomagotchi-style 3x3 pet tiles ---
// Top-Left
unsigned char frog_child_tile_tl[] = { 0x00,0x1C,0x3E,0x3F,0x3F,0x1F,0x0E,0x00 };
unsigned char frog_child_tile_tc[] = { 0x07,0x1F,0x3F,0x7F,0x7F,0x3F,0x1F,0x07 };
unsigned char frog_child_tile_tr[] = { 0x00,0x70,0xF8,0xFC,0xFC,0xF8,0x70,0x00 };
unsigned char frog_child_tile_ml[] = { 0x00,0x3E,0x7F,0x7F,0x7F,0x7F,0x3E,0x00 };
unsigned char frog_child_tile_mc[] = { 0x1C,0x3E,0x7F,0x6B,0x7F,0x5D,0x3E,0x1C };
unsigned char frog_child_tile_mr[] = { 0x00,0x7C,0xFE,0xFE,0xFE,0xFE,0x7C,0x00 };
unsigned char frog_child_tile_bl[] = { 0x00,0x0E,0x1F,0x3F,0x3F,0x1F,0x0E,0x00 };
unsigned char frog_child_tile_bc[] = { 0x07,0x1F,0x3F,0x7F,0x3F,0x1F,0x07,0x00 };
unsigned char frog_child_tile_br[] = { 0x00,0x70,0xF8,0xFC,0xFC,0xF8,0x70,0x00 };

// --- Animation frame 2 - blinking/moving tiles ---
unsigned char frog_child_tile_tl_f2[] = {
    0x30, 0x70, 0x70, 0x00, 0x38, 0xF0, 0xF8, 0x70
};
unsigned char frog_child_tile_tr_f2[] = {
    0x0C, 0x1E, 0x1E, 0x00, 0x0E, 0x0F, 0x1F, 0x1E
};
unsigned char frog_child_tile_bl_f2[] = {
    0x30, 0x70, 0xF8, 0xFC, 0x7E, 0x38, 0x18, 0x08
};
unsigned char frog_child_tile_br_f2[] = {
    0x0C, 0x1E, 0x1F, 0x3F, 0x7E, 0x1C, 0x18, 0x10
};

// --- Animation frames for teenager stage ---
unsigned char frog_teen_tile_tl_f2[] = {
    0x18, 0x3C, 0x7E, 0x00, 0x3C, 0x7E, 0x7F, 0x3E
};
unsigned char frog_teen_tile_tr_f2[] = {
    0x18, 0x3C, 0x7E, 0x00, 0x3C, 0x7E, 0xFE, 0x7C
};

// --- Animation frames for adult stage ---
unsigned char frog_adult_tile_tl_f2[] = {
    0x0C, 0x1E, 0x3F, 0x00, 0x3F, 0x7F, 0x7F, 0x3F
};
unsigned char frog_adult_tile_tr_f2[] = {
    0x30, 0x78, 0xFC, 0x00, 0xFE, 0xFE, 0xFE, 0xFC
};

// --- Teenager stage tiles ---
unsigned char frog_teen_tile_tl[] = {
    0x18, 0x3C, 0x7E, 0x7E, 0x3C, 0x7E, 0x7F, 0x3E
};
unsigned char frog_teen_tile_tr[] = {
    0x18, 0x3C, 0x7E, 0x7E, 0x3C, 0x7E, 0xFE, 0x7C
};
unsigned char frog_teen_tile_bl[] = {
    0x3E, 0x7F, 0x7F, 0x3F, 0x1E, 0x0C, 0x1C, 0x36
};
unsigned char frog_teen_tile_br[] = {
    0x7C, 0xFE, 0xFE, 0xFC, 0x78, 0x30, 0x38, 0x6C
};

// --- Adult stage tiles ---
unsigned char frog_adult_tile_tl[] = {
    0x0C, 0x1E, 0x3F, 0x7F, 0x7F, 0x7F, 0x7F, 0x3F
};
unsigned char frog_adult_tile_tr[] = {
    0x30, 0x78, 0xFC, 0xFE, 0xFE, 0xFE, 0xFE, 0xFC
};
unsigned char frog_adult_tile_bl[] = {
    0x3F, 0x7F, 0x7F, 0x7F, 0x3F, 0x1F, 0x0F, 0x66
};
unsigned char frog_adult_tile_br[] = {
    0xFC, 0xFE, 0xFE, 0xFE, 0xFC, 0xF8, 0xF0, 0x66
};

// --- Dead pet stage tiles ---
unsigned char dead_pet_tile_tl[] = {
    0x18, 0x24, 0x42, 0x81, 0x42, 0x24, 0x18, 0x3C
};
unsigned char dead_pet_tile_tr[] = {
    0x18, 0x24, 0x42, 0x81, 0x42, 0x24, 0x18, 0x3C
};
unsigned char dead_pet_tile_bl[] = {
    0x7E, 0xFF, 0xDB, 0x99, 0x81, 0x81, 0x81, 0xFF
};
unsigned char dead_pet_tile_br[] = {
    0x7E, 0xFF, 0xDB, 0x99, 0x81, 0x81, 0x81, 0xFF
};

// --- Character/tile code macros ---
#define FROG_CHILD_TILE_TL_CODE 204
#define FROG_CHILD_TILE_TR_CODE 205
#define FROG_CHILD_TILE_BL_CODE 206
#define FROG_CHILD_TILE_BR_CODE 207

#define LETTER_H_CODE 72  // ASCII for 'H'
#define LETTER_I_CODE 73  // ASCII for 'I'
#define LETTER_J_CODE 74  // ASCII for 'J'
#define LETTER_K_CODE 75  // ASCII for 'K'

#define LETTER_L_CODE 76  // ASCII for 'L'
#define LETTER_M_CODE 77  // ASCII for 'M'
#define LETTER_N_CODE 78  // ASCII for 'N'
#define LETTER_O_CODE 79  // ASCII for 'O'

#define LETTER_P_CODE 80  // ASCII for 'P'
#define LETTER_Q_CODE 81  // ASCII for 'Q'
#define LETTER_R_CODE 82  // ASCII for 'R'
#define LETTER_S_CODE 83  // ASCII for 'S'

#define LETTER_T_CODE 84  // ASCII for 'T'
#define LETTER_U_CODE 85  // ASCII for 'U'
#define LETTER_V_CODE 86  // ASCII for 'V'
#define LETTER_W_CODE 87  // ASCII for 'W'

// End of transferred tile data

void load_custom_charset(void) {
    unsigned char *charset_rom = (unsigned char *)0xE000;
    unsigned char *charset_dest = (unsigned char *)CHARSET_MEM_ADDR;
    unsigned int i;
    original_chbas = CHBAS_REG;
    // Copy ROM charset to RAM
    memcpy(charset_dest, charset_rom, 1024);
    // Patch custom tiles at codes 128-136
    for (i = 0; i < 8; i++) {
        charset_dest[(128 * 8) + i] = frog_child_tile_tl[i];
        charset_dest[(129 * 8) + i] = frog_child_tile_tc[i];
        charset_dest[(130 * 8) + i] = frog_child_tile_tr[i];
        charset_dest[(131 * 8) + i] = frog_child_tile_ml[i];
        charset_dest[(132 * 8) + i] = frog_child_tile_mc[i];
        charset_dest[(133 * 8) + i] = frog_child_tile_mr[i];
        charset_dest[(134 * 8) + i] = frog_child_tile_bl[i];
        charset_dest[(135 * 8) + i] = frog_child_tile_bc[i];
        charset_dest[(136 * 8) + i] = frog_child_tile_br[i];
    }
    // Wait for vertical blank before switching
    while (!(PEEK(0xD40B) & 0x04)) {}
    CHBAS_REG = (CHARSET_MEM_ADDR >> 8);
}

void restore_original_charset(void) {
    while (!(PEEK(0xD40B) & 0x04)) {}
    CHBAS_REG = original_chbas;
}


void debug_print_custom_charset(void) {
    char buf[40];
    unsigned char *charset = (unsigned char *)CHARSET_MEM_ADDR;
    unsigned char chbas = CHBAS_REG;
    int code;
    for (code = 128; code <= 136; code++) {
        sprintf(buf, "%3d: %02X %02X %02X %02X %02X %02X %02X %02X", code,
            charset[code * 8 + 0], charset[code * 8 + 1], charset[code * 8 + 2], charset[code * 8 + 3],
            charset[code * 8 + 4], charset[code * 8 + 5], charset[code * 8 + 6], charset[code * 8 + 7]);
        cputsxy(0, 6 + (code - 128), buf);
    }
}
