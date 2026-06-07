#include <_atarios.h> // For low-level Atari OS/hardware definitions
#include "pet_tiles.h"
#include <string.h>
#include <peekpoke.h>
#include <atari.h>
#include "main.h"
#include <stdio.h>

// Wait for a full frame by watching RTCLOK[2] ($14), which the OS VBI
// increments once per frame (~60 Hz NTSC / 50 Hz PAL).
static void local_wait_for_vblank(void) {
    unsigned char tick = PEEK(0x14);
    while (PEEK(0x14) == tick) ;
}

// Global flag to indicate if our custom charset is active
unsigned char g_custom_charset_active = 0;

// Flag to ensure RAM charset is initialized only once
static unsigned char g_ram_charset_initialized = 0;

// Function to copy ROM charset to our RAM buffer
static void ensure_ram_charset_is_initialized(void) {
    // C89/cc65: All declarations must be at the top of the block
    unsigned char* rom_charset_ptr = (unsigned char*)0xE000; // Standard ROM charset location
    unsigned char* ram_charset_ptr = (unsigned char*)CHARSET_MEM_ADDR; // Our RAM buffer
    unsigned int i;
    unsigned char original_sdmctl_init_copy = 0;
    unsigned char dma_was_disabled_for_init_copy = 0;

    if (g_ram_charset_initialized) {
        return;
    }

    // If the hardware CHBAS is already pointing to our target RAM buffer,
    // we MUST disable DMA during the copy to prevent screen corruption.
    if (*CHBAS_HW_PTR == CHARSET_BUFFER_PAGE) {
        original_sdmctl_init_copy = PEEK(0xD400);      // Save current SDMCTL ($D400)
        POKE(0xD400, original_sdmctl_init_copy & ~0x20); // Disable ANTIC DMA (clear bit 5)
        dma_was_disabled_for_init_copy = 1;
    }

    // Copy all 128 characters (1024 bytes)
    for (i = 0; i < 1024; ++i) {
        ram_charset_ptr[i] = rom_charset_ptr[i];
    }

    if (dma_was_disabled_for_init_copy) {
        POKE(0xD400, original_sdmctl_init_copy); // Restore SDMCTL
        local_wait_for_vblank(); // Wait for VBLANK after DMA restoration and data change
    }

    g_ram_charset_initialized = 1;
    // You can use one of the g_debug_messages here if you want to confirm visually
    // sprintf(g_tp0_debug_message, "RAMCSINIT"); 
}

// Definition for a blank tile (all pixels off)
const unsigned char blank_tile[8] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

// To store the original OS CHBAS value (defined in .h as extern)
unsigned char original_os_chbas;

// --- Frog Tile Art (24x24 pixel frog across 3x3 character cells) ---
//
// Layout:  [tl][tc][tr]   <- pixel rows 0-7
//          [ml][mc][mr]   <- pixel rows 8-15
//          [bl][bc][br]   <- pixel rows 16-23
//
// Each byte: bit7=leftmost pixel. Eyes bulge up from tl/tr corners.
// tc rows 2-5: center of head (eye-gap, solid head, wide mouth line).
// ml/mr rows 10-15: legs fanning out sideways.
// bl/br: webbed feet tapering to toe tips.

// --- Frog Tile Art v2 — cartoon face-forward style ---
//
// tl/tr hold the big round eyes (ON pixels = white sclera, OFF gap = dark pupil).
// tc holds the forehead gap between eyes and the wide open mouth.
// ml/mr widen into legs; mc is the body center; bl/br = webbed feet.
//
// Eye circle in tl (rows 0-4): .###. / ##### / #.### / ##### / .###.
//   Pupil = the ONE dark pixel at R2 of tl (bit6=0 in 0xB8) and tr (bit1=0 in 0x1D).

// === EGG STAGE — oval egg (display via draw_egg(), so tiles are placeholders) ===
unsigned char egg_tile_tl[] = { 0x00,0x03,0x0F,0x1F,0x1F,0x1F,0x1F,0x1F };
unsigned char egg_tile_tc[] = { 0x00,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF };
unsigned char egg_tile_tr[] = { 0x00,0xC0,0xF0,0xF8,0xF8,0xF8,0xF8,0xF8 };
unsigned char egg_tile_ml[] = { 0x1F,0x1F,0x1F,0x1F,0x1F,0x1F,0x0F,0x03 };
unsigned char egg_tile_mc[] = { 0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xF8,0xE0 };
unsigned char egg_tile_mr[] = { 0xF8,0xF8,0xF8,0xF8,0xF8,0xF8,0xF0,0xC0 };
unsigned char egg_tile_bl[] = { 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00 };
unsigned char egg_tile_bc[] = { 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00 };
unsigned char egg_tile_br[] = { 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00 };
unsigned char egg_tile_tl_f2[] = { 0x00,0x03,0x0F,0x1F,0x1F,0x1F,0x1F,0x1F };
unsigned char egg_tile_tc_f2[] = { 0x00,0xFF,0xFF,0xF7,0xFF,0xFF,0xFF,0xFF };
unsigned char egg_tile_tr_f2[] = { 0x00,0xC0,0xF0,0xF8,0xF8,0xF8,0xF8,0xF8 };
unsigned char egg_tile_ml_f2[] = { 0x1F,0x1F,0x1F,0x1F,0x1F,0x1F,0x0F,0x03 };
unsigned char egg_tile_mc_f2[] = { 0xFF,0xFF,0xFF,0xFF,0xFB,0xFF,0xF8,0xE0 };
unsigned char egg_tile_mr_f2[] = { 0xF8,0xF8,0xF8,0xF8,0xF8,0xF8,0xF0,0xC0 };
unsigned char egg_tile_bl_f2[] = { 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00 };
unsigned char egg_tile_bc_f2[] = { 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00 };
unsigned char egg_tile_br_f2[] = { 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00 };

// === BABY FROG — tiny tadpole, eyes as two dark spots in tc ===
// Head sits at bottom of tl/tc/tr row, body in ml row.
unsigned char baby_tile_tl[] = { 0x00,0x00,0x00,0x07,0x0F,0x1F,0x1F,0x1F };
unsigned char baby_tile_tc[] = { 0x00,0x00,0x00,0xFF,0xDB,0xFF,0xFF,0xFF };
unsigned char baby_tile_tr[] = { 0x00,0x00,0x00,0xE0,0xF0,0xF8,0xF8,0xF8 };
unsigned char baby_tile_ml[] = { 0x0F,0x07,0x03,0x01,0x00,0x00,0x00,0x00 };
unsigned char baby_tile_mc[] = { 0xFF,0xFF,0xFE,0xFC,0x00,0x00,0x00,0x00 };
unsigned char baby_tile_mr[] = { 0xF0,0xE0,0xC0,0x80,0x00,0x00,0x00,0x00 };
unsigned char baby_tile_bl[] = { 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00 };
unsigned char baby_tile_bc[] = { 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00 };
unsigned char baby_tile_br[] = { 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00 };
// Frame 2: blink (eyes gone in tc row 4)
unsigned char baby_tile_tl_f2[] = { 0x00,0x00,0x00,0x07,0x0F,0x1F,0x1F,0x1F };
unsigned char baby_tile_tc_f2[] = { 0x00,0x00,0x00,0xFF,0xFF,0xFF,0xFF,0xFF };
unsigned char baby_tile_tr_f2[] = { 0x00,0x00,0x00,0xE0,0xF0,0xF8,0xF8,0xF8 };
unsigned char baby_tile_ml_f2[] = { 0x0F,0x07,0x03,0x01,0x00,0x00,0x00,0x00 };
unsigned char baby_tile_mc_f2[] = { 0xFF,0xFF,0xFE,0xFC,0x00,0x00,0x00,0x00 };
unsigned char baby_tile_mr_f2[] = { 0xF0,0xE0,0xC0,0x80,0x00,0x00,0x00,0x00 };
unsigned char baby_tile_bl_f2[] = { 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00 };
unsigned char baby_tile_bc_f2[] = { 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00 };
unsigned char baby_tile_br_f2[] = { 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00 };

// === CHILD FROG — small face, 3-pixel eye circles, short legs ===
// tl R2-R3 = 0x38: small 3-px circle; tc R4 = 0xFF head; tc R5 = 0xC3 open mouth
unsigned char child_tile_tl[] = { 0x00,0x00,0x38,0x38,0xFF,0xFF,0xFF,0xFF };
unsigned char child_tile_tc[] = { 0x00,0x00,0x00,0x00,0xFF,0xC3,0xFF,0xFF };
unsigned char child_tile_tr[] = { 0x00,0x00,0x1C,0x1C,0xFF,0xFF,0xFF,0xFF };
unsigned char child_tile_ml[] = { 0xFF,0xF8,0xE0,0xC0,0xE0,0xF8,0xFF,0x00 };
unsigned char child_tile_mc[] = { 0xFF,0xFF,0xFF,0x00,0x00,0x00,0x00,0x00 };
unsigned char child_tile_mr[] = { 0xFF,0x1F,0x07,0x03,0x07,0x1F,0xFF,0x00 };
unsigned char child_tile_bl[] = { 0xF8,0x68,0x20,0x00,0x00,0x00,0x00,0x00 };
unsigned char child_tile_bc[] = { 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00 };
unsigned char child_tile_br[] = { 0x1F,0x16,0x04,0x00,0x00,0x00,0x00,0x00 };
// Frame 2: mouth closed
unsigned char child_tile_tl_f2[] = { 0x00,0x00,0x38,0x38,0xFF,0xFF,0xFF,0xFF };
unsigned char child_tile_tc_f2[] = { 0x00,0x00,0x00,0x00,0xFF,0xFF,0xFF,0xFF };
unsigned char child_tile_tr_f2[] = { 0x00,0x00,0x1C,0x1C,0xFF,0xFF,0xFF,0xFF };
unsigned char child_tile_ml_f2[] = { 0xFF,0xF8,0xE0,0xC0,0xE0,0xF8,0xFF,0x00 };
unsigned char child_tile_mc_f2[] = { 0xFF,0xFF,0xFF,0x00,0x00,0x00,0x00,0x00 };
unsigned char child_tile_mr_f2[] = { 0xFF,0x1F,0x07,0x03,0x07,0x1F,0xFF,0x00 };
unsigned char child_tile_bl_f2[] = { 0xF8,0x68,0x20,0x00,0x00,0x00,0x00,0x00 };
unsigned char child_tile_bc_f2[] = { 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00 };
unsigned char child_tile_br_f2[] = { 0x1F,0x16,0x04,0x00,0x00,0x00,0x00,0x00 };

// === TEEN FROG — 5-px eye circles at R1-R3 of tl/tr, open mouth ===
// tl: R1=0x70(.###.), R2=0xB8(#.###. pupil), R3=0x70, R4+ = head/body
unsigned char teen_tile_tl[] = { 0x00,0x70,0xB8,0x70,0xFF,0xFF,0xFF,0xFF };
unsigned char teen_tile_tc[] = { 0x00,0x00,0x00,0xFF,0xC3,0xFF,0xFF,0xFF };
unsigned char teen_tile_tr[] = { 0x00,0x0E,0x1D,0x0E,0xFF,0xFF,0xFF,0xFF };
unsigned char teen_tile_ml[] = { 0xFF,0xFF,0xF8,0xC0,0xE0,0xF8,0xFF,0xFF };
unsigned char teen_tile_mc[] = { 0xFF,0xFF,0xFF,0xFF,0x00,0x00,0x00,0x00 };
unsigned char teen_tile_mr[] = { 0xFF,0xFF,0x1F,0x03,0x07,0x1F,0xFF,0xFF };
unsigned char teen_tile_bl[] = { 0xFF,0x7C,0x2C,0x14,0x00,0x00,0x00,0x00 };
unsigned char teen_tile_bc[] = { 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00 };
unsigned char teen_tile_br[] = { 0xFF,0x3E,0x34,0x28,0x00,0x00,0x00,0x00 };
// Frame 2: pupil shifts right + mouth closed
unsigned char teen_tile_tl_f2[] = { 0x00,0x70,0xD8,0x70,0xFF,0xFF,0xFF,0xFF };
unsigned char teen_tile_tc_f2[] = { 0x00,0x00,0x00,0xFF,0xFF,0xFF,0xFF,0xFF };
unsigned char teen_tile_tr_f2[] = { 0x00,0x0E,0x1B,0x0E,0xFF,0xFF,0xFF,0xFF };
unsigned char teen_tile_ml_f2[] = { 0xFF,0xFF,0xF8,0xC0,0xE0,0xF8,0xFF,0xFF };
unsigned char teen_tile_mc_f2[] = { 0xFF,0xFF,0xFF,0xFF,0x00,0x00,0x00,0x00 };
unsigned char teen_tile_mr_f2[] = { 0xFF,0xFF,0x1F,0x03,0x07,0x1F,0xFF,0xFF };
unsigned char teen_tile_bl_f2[] = { 0xFF,0x7C,0x2C,0x14,0x00,0x00,0x00,0x00 };
unsigned char teen_tile_bc_f2[] = { 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00 };
unsigned char teen_tile_br_f2[] = { 0xFF,0x3E,0x34,0x28,0x00,0x00,0x00,0x00 };

// === ADULT FROG — full 5-px eye circles R0-R4, wide mouth, big legs ===
// tl rows: .###. ##### #.###(pupil) ##### .###.  body
// tc rows: gap gap gap ..####.. fullhead ##....##(mouth) body body
// tr rows: mirror of tl
unsigned char adult_tile_tl[] = { 0x70,0xF8,0xB8,0xF8,0x70,0xFF,0xFF,0xFF };
unsigned char adult_tile_tc[] = { 0x00,0x00,0x00,0x3C,0xFF,0xC3,0xFF,0xFF };
unsigned char adult_tile_tr[] = { 0x0E,0x1F,0x1D,0x1F,0x0E,0xFF,0xFF,0xFF };
unsigned char adult_tile_ml[] = { 0xFF,0xFF,0xFC,0xF0,0xE0,0xFC,0xFF,0xFF };
unsigned char adult_tile_mc[] = { 0xFF,0xFF,0xFF,0xFF,0x00,0x00,0x00,0x00 };
unsigned char adult_tile_mr[] = { 0xFF,0xFF,0x3F,0x0F,0x07,0x3F,0xFF,0xFF };
unsigned char adult_tile_bl[] = { 0xFF,0x7E,0x36,0x22,0x00,0x00,0x00,0x00 };
unsigned char adult_tile_bc[] = { 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00 };
unsigned char adult_tile_br[] = { 0xFF,0x7E,0x6C,0x44,0x00,0x00,0x00,0x00 };
// Frame 2: pupil shifts + mouth closes
unsigned char adult_tile_tl_f2[] = { 0x70,0xF8,0xD8,0xF8,0x70,0xFF,0xFF,0xFF };
unsigned char adult_tile_tc_f2[] = { 0x00,0x00,0x00,0x3C,0xFF,0xFF,0xFF,0xFF };
unsigned char adult_tile_tr_f2[] = { 0x0E,0x1F,0x1B,0x1F,0x0E,0xFF,0xFF,0xFF };
unsigned char adult_tile_ml_f2[] = { 0xFF,0xFF,0xFC,0xF0,0xE0,0xFC,0xFF,0xFF };
unsigned char adult_tile_mc_f2[] = { 0xFF,0xFF,0xFF,0xFF,0x00,0x00,0x00,0x00 };
unsigned char adult_tile_mr_f2[] = { 0xFF,0xFF,0x3F,0x0F,0x07,0x3F,0xFF,0xFF };
unsigned char adult_tile_bl_f2[] = { 0xFF,0x7E,0x36,0x22,0x00,0x00,0x00,0x00 };
unsigned char adult_tile_bc_f2[] = { 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00 };
unsigned char adult_tile_br_f2[] = { 0xFF,0x7E,0x6C,0x44,0x00,0x00,0x00,0x00 };

// === DEAD FROG — adult body with X eyes in tc rows 3-4 (0xA5/0x5A pattern) ===
unsigned char dead_tile_tl[] = { 0x70,0xF8,0xB8,0xF8,0x70,0xFF,0xFF,0xFF };
unsigned char dead_tile_tc[] = { 0x00,0x00,0x00,0xA5,0x5A,0xC3,0xFF,0xFF };
unsigned char dead_tile_tr[] = { 0x0E,0x1F,0x1D,0x1F,0x0E,0xFF,0xFF,0xFF };
unsigned char dead_tile_ml[] = { 0xFF,0xFF,0xFC,0xF0,0xE0,0xFC,0xFF,0xFF };
unsigned char dead_tile_mc[] = { 0xFF,0xFF,0xFF,0xFF,0x00,0x00,0x00,0x00 };
unsigned char dead_tile_mr[] = { 0xFF,0xFF,0x3F,0x0F,0x07,0x3F,0xFF,0xFF };
unsigned char dead_tile_bl[] = { 0xFF,0x7E,0x36,0x22,0x00,0x00,0x00,0x00 };
unsigned char dead_tile_bc[] = { 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00 };
unsigned char dead_tile_br[] = { 0xFF,0x7E,0x6C,0x44,0x00,0x00,0x00,0x00 };
// Frame 2: X rows swapped for blinking X effect
unsigned char dead_tile_tl_f2[] = { 0x70,0xF8,0xB8,0xF8,0x70,0xFF,0xFF,0xFF };
unsigned char dead_tile_tc_f2[] = { 0x00,0x00,0x00,0x5A,0xA5,0xC3,0xFF,0xFF };
unsigned char dead_tile_tr_f2[] = { 0x0E,0x1F,0x1D,0x1F,0x0E,0xFF,0xFF,0xFF };
unsigned char dead_tile_ml_f2[] = { 0xFF,0xFF,0xFC,0xF0,0xE0,0xFC,0xFF,0xFF };
unsigned char dead_tile_mc_f2[] = { 0xFF,0xFF,0xFF,0xFF,0x00,0x00,0x00,0x00 };
unsigned char dead_tile_mr_f2[] = { 0xFF,0xFF,0x3F,0x0F,0x07,0x3F,0xFF,0xFF };
unsigned char dead_tile_bl_f2[] = { 0xFF,0x7E,0x36,0x22,0x00,0x00,0x00,0x00 };
unsigned char dead_tile_bc_f2[] = { 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00 };
unsigned char dead_tile_br_f2[] = { 0xFF,0x7E,0x6C,0x44,0x00,0x00,0x00,0x00 };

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

// Cache: skip the DMA-heavy POKE work if stage and animation frame haven't changed.
static unsigned char last_charset_stage = 0xFF;
static unsigned char last_charset_frame = 0xFF;

void load_custom_charset(PetStage stage) {
    const unsigned char (*tile_pointers[9])[8] = {NULL};
    unsigned char i, j;
    unsigned int charset_base;
    unsigned char original_sdmctl_poke_loop = 0;
    unsigned char use_frame2;

    if ((unsigned char)stage == last_charset_stage && current_animation_frame == last_charset_frame) {
        return;
    }

    ensure_ram_charset_is_initialized();

    use_frame2 = (current_animation_frame != 0);

    switch (stage) {
        case PET_STAGE_EGG:
            if (use_frame2) {
                tile_pointers[0] = &egg_tile_tl_f2; tile_pointers[1] = &egg_tile_tc_f2; tile_pointers[2] = &egg_tile_tr_f2;
                tile_pointers[3] = &egg_tile_ml_f2; tile_pointers[4] = &egg_tile_mc_f2; tile_pointers[5] = &egg_tile_mr_f2;
                tile_pointers[6] = &egg_tile_bl_f2; tile_pointers[7] = &egg_tile_bc_f2; tile_pointers[8] = &egg_tile_br_f2;
            } else {
                tile_pointers[0] = &egg_tile_tl; tile_pointers[1] = &egg_tile_tc; tile_pointers[2] = &egg_tile_tr;
                tile_pointers[3] = &egg_tile_ml; tile_pointers[4] = &egg_tile_mc; tile_pointers[5] = &egg_tile_mr;
                tile_pointers[6] = &egg_tile_bl; tile_pointers[7] = &egg_tile_bc; tile_pointers[8] = &egg_tile_br;
            }
            break;
        case PET_STAGE_BABY:
            if (use_frame2) {
                tile_pointers[0] = &baby_tile_tl_f2; tile_pointers[1] = &baby_tile_tc_f2; tile_pointers[2] = &baby_tile_tr_f2;
                tile_pointers[3] = &baby_tile_ml_f2; tile_pointers[4] = &baby_tile_mc_f2; tile_pointers[5] = &baby_tile_mr_f2;
                tile_pointers[6] = &baby_tile_bl_f2; tile_pointers[7] = &baby_tile_bc_f2; tile_pointers[8] = &baby_tile_br_f2;
            } else {
                tile_pointers[0] = &baby_tile_tl; tile_pointers[1] = &baby_tile_tc; tile_pointers[2] = &baby_tile_tr;
                tile_pointers[3] = &baby_tile_ml; tile_pointers[4] = &baby_tile_mc; tile_pointers[5] = &baby_tile_mr;
                tile_pointers[6] = &baby_tile_bl; tile_pointers[7] = &baby_tile_bc; tile_pointers[8] = &baby_tile_br;
            }
            break;
        case PET_STAGE_CHILD:
            if (use_frame2) {
                tile_pointers[0] = &child_tile_tl_f2; tile_pointers[1] = &child_tile_tc_f2; tile_pointers[2] = &child_tile_tr_f2;
                tile_pointers[3] = &child_tile_ml_f2; tile_pointers[4] = &child_tile_mc_f2; tile_pointers[5] = &child_tile_mr_f2;
                tile_pointers[6] = &child_tile_bl_f2; tile_pointers[7] = &child_tile_bc_f2; tile_pointers[8] = &child_tile_br_f2;
            } else {
                tile_pointers[0] = &child_tile_tl; tile_pointers[1] = &child_tile_tc; tile_pointers[2] = &child_tile_tr;
                tile_pointers[3] = &child_tile_ml; tile_pointers[4] = &child_tile_mc; tile_pointers[5] = &child_tile_mr;
                tile_pointers[6] = &child_tile_bl; tile_pointers[7] = &child_tile_bc; tile_pointers[8] = &child_tile_br;
            }
            break;
        case PET_STAGE_TEENAGER:
            if (use_frame2) {
                tile_pointers[0] = &teen_tile_tl_f2; tile_pointers[1] = &teen_tile_tc_f2; tile_pointers[2] = &teen_tile_tr_f2;
                tile_pointers[3] = &teen_tile_ml_f2; tile_pointers[4] = &teen_tile_mc_f2; tile_pointers[5] = &teen_tile_mr_f2;
                tile_pointers[6] = &teen_tile_bl_f2; tile_pointers[7] = &teen_tile_bc_f2; tile_pointers[8] = &teen_tile_br_f2;
            } else {
                tile_pointers[0] = &teen_tile_tl; tile_pointers[1] = &teen_tile_tc; tile_pointers[2] = &teen_tile_tr;
                tile_pointers[3] = &teen_tile_ml; tile_pointers[4] = &teen_tile_mc; tile_pointers[5] = &teen_tile_mr;
                tile_pointers[6] = &teen_tile_bl; tile_pointers[7] = &teen_tile_bc; tile_pointers[8] = &teen_tile_br;
            }
            break;
        case PET_STAGE_ADULT:
            if (use_frame2) {
                tile_pointers[0] = &adult_tile_tl_f2; tile_pointers[1] = &adult_tile_tc_f2; tile_pointers[2] = &adult_tile_tr_f2;
                tile_pointers[3] = &adult_tile_ml_f2; tile_pointers[4] = &adult_tile_mc_f2; tile_pointers[5] = &adult_tile_mr_f2;
                tile_pointers[6] = &adult_tile_bl_f2; tile_pointers[7] = &adult_tile_bc_f2; tile_pointers[8] = &adult_tile_br_f2;
            } else {
                tile_pointers[0] = &adult_tile_tl; tile_pointers[1] = &adult_tile_tc; tile_pointers[2] = &adult_tile_tr;
                tile_pointers[3] = &adult_tile_ml; tile_pointers[4] = &adult_tile_mc; tile_pointers[5] = &adult_tile_mr;
                tile_pointers[6] = &adult_tile_bl; tile_pointers[7] = &adult_tile_bc; tile_pointers[8] = &adult_tile_br;
            }
            break;
        case PET_STAGE_DEAD:
            if (use_frame2) {
                tile_pointers[0] = &dead_tile_tl_f2; tile_pointers[1] = &dead_tile_tc_f2; tile_pointers[2] = &dead_tile_tr_f2;
                tile_pointers[3] = &dead_tile_ml_f2; tile_pointers[4] = &dead_tile_mc_f2; tile_pointers[5] = &dead_tile_mr_f2;
                tile_pointers[6] = &dead_tile_bl_f2; tile_pointers[7] = &dead_tile_bc_f2; tile_pointers[8] = &dead_tile_br_f2;
            } else {
                tile_pointers[0] = &dead_tile_tl; tile_pointers[1] = &dead_tile_tc; tile_pointers[2] = &dead_tile_tr;
                tile_pointers[3] = &dead_tile_ml; tile_pointers[4] = &dead_tile_mc; tile_pointers[5] = &dead_tile_mr;
                tile_pointers[6] = &dead_tile_bl; tile_pointers[7] = &dead_tile_bc; tile_pointers[8] = &dead_tile_br;
            }
            break;
        default:
            for(i=0; i<9; ++i) tile_pointers[i] = &blank_tile;
            break;
    }

    // Debug message generation removed

    // Save original OS CHBAS if this is the first time activating custom charset
    // Save original OS CHBAS if this is the first time activating custom charset this session
    if (!g_custom_charset_active) {
        original_os_chbas = OS.chbas;
    }

    // Ensure OS.chbas and hardware CHBAS_HW_PTR point to our custom character set memory.
    // CHARSET_BUFFER_PAGE is (CHARSET_MEM_ADDR >> 8).
    // If CHBAS_REG is not already set to our page, we set it.
    // The ensure_ram_charset_is_initialized() function, called earlier,
    // now handles the one-time copy of the ROM charset to our RAM buffer.
    // So, CHARSET_MEM_ADDR now contains a full copy of the standard charset
    // before we overwrite parts of it with custom tiles below.
    // For CHARSET_MEM_ADDR 0xB000, direct PORTB manipulation is not required
    // as this memory area is not shadowed by OS ROM.

    // Ensure OS.chbas and hardware CHBAS_HW_PTR point to our custom character set memory.
    // This block handles DMA if CHBAS needs to change FROM A DIFFERENT PAGE.
    if (OS.chbas != CHARSET_BUFFER_PAGE || *CHBAS_HW_PTR != CHARSET_BUFFER_PAGE) {
        unsigned char original_sdmctl_load_custom; 
        
        original_sdmctl_load_custom = PEEK(0xD400);         // Save current SDMCTL ($D400)
        POKE(0xD400, original_sdmctl_load_custom & ~0x20);  // Disable ANTIC DMA (clear bit 5)

        // Point OS CHBAS and hardware CHBAS to our custom charset page
        OS.chbas = CHARSET_BUFFER_PAGE;
        *CHBAS_HW_PTR = CHARSET_BUFFER_PAGE;

        // Restore ANTIC DMA
        POKE(0xD400, original_sdmctl_load_custom);         // Restore SDMCTL

        // Wait for vertical blank AFTER DMA is restored and CHBAS is set
        local_wait_for_vblank(); 
    }
    
    // Calculate the absolute base address for POKEing character data.
    // This must be done *after* OS.chbas is confirmed to be pointing to our desired page.
    charset_base = ((unsigned int)OS.chbas << 8);

    // Debug message generation removed

    // Disable ANTIC DMA while POKEing into active character set RAM
    original_sdmctl_poke_loop = PEEK(0xD400);
    POKE(0xD400, original_sdmctl_poke_loop & ~0x20);

    // POKE the 9 tile definitions into character memory at CUSTOM_CHAR_START (96).
    if (tile_pointers[0] != NULL) {
        for (i = 0; i < 9; ++i) { // For each of the 9 tiles
            if (tile_pointers[i] != NULL) { // Check individual tile pointer
                for (j = 0; j < 8; ++j) { // For each of the 8 bytes defining the character tile
                    // POKE character data into: charset_base + (char_code * 8) + byte_offset
                    // Since CUSTOM_CHAR_START is 0, char_code is simply 'i'.
                    POKE(charset_base + (CUSTOM_CHAR_START + i) * 8 + j, (*tile_pointers[i])[j]);
                }
            }
        }
    }

    // Restore ANTIC DMA and wait for VBLANK
    POKE(0xD400, original_sdmctl_poke_loop);
    local_wait_for_vblank();

    // Record what was loaded so we can skip identical future calls.
    last_charset_stage = (unsigned char)stage;
    last_charset_frame = current_animation_frame;
    g_custom_charset_active = 1;

#ifdef DEBUG_PET_TILES
    // This will read from charset_base (derived from CHBAS_REG) and print char data 0-12
    debug_print_custom_charset(); 
#endif
}

void restore_original_charset(void) {
    local_wait_for_vblank(); // Use local implementation
    OS.chbas = original_os_chbas;
    *CHBAS_HW_PTR = original_os_chbas;
    g_custom_charset_active = 0; // Mark custom charset as no longer active
}

// Debug functions removed for clean runtime display

// Function to load a specific animation frame into character RAM
