#ifndef PET_TILES_H
#define PET_TILES_H

#include <stdint.h>
#include <conio.h>
#include "main.h" // For PetStage enum

extern unsigned char original_chbas;

// Custom tile data for 3x3 pet display
// === EGG STAGE ===
extern unsigned char egg_tile_tl[8];
extern unsigned char egg_tile_tc[8];
extern unsigned char egg_tile_tr[8];
extern unsigned char egg_tile_ml[8];
extern unsigned char egg_tile_mc[8];
extern unsigned char egg_tile_mr[8];
extern unsigned char egg_tile_bl[8];
extern unsigned char egg_tile_bc[8];
extern unsigned char egg_tile_br[8];
extern unsigned char egg_tile_tl_f2[8];
extern unsigned char egg_tile_tc_f2[8];
extern unsigned char egg_tile_tr_f2[8];
extern unsigned char egg_tile_ml_f2[8];
extern unsigned char egg_tile_mc_f2[8];
extern unsigned char egg_tile_mr_f2[8];
extern unsigned char egg_tile_bl_f2[8];
extern unsigned char egg_tile_bc_f2[8];
extern unsigned char egg_tile_br_f2[8];

// === BABY STAGE ===
extern unsigned char baby_tile_tl[8];
extern unsigned char baby_tile_tc[8];
extern unsigned char baby_tile_tr[8];
extern unsigned char baby_tile_ml[8];
extern unsigned char baby_tile_mc[8];
extern unsigned char baby_tile_mr[8];
extern unsigned char baby_tile_bl[8];
extern unsigned char baby_tile_bc[8];
extern unsigned char baby_tile_br[8];
extern unsigned char baby_tile_tl_f2[8];
extern unsigned char baby_tile_tc_f2[8];
extern unsigned char baby_tile_tr_f2[8];
extern unsigned char baby_tile_ml_f2[8];
extern unsigned char baby_tile_mc_f2[8];
extern unsigned char baby_tile_mr_f2[8];
extern unsigned char baby_tile_bl_f2[8];
extern unsigned char baby_tile_bc_f2[8];
extern unsigned char baby_tile_br_f2[8];
// === CHILD STAGE ===
extern unsigned char child_tile_tl[8];
extern unsigned char child_tile_tc[8];
extern unsigned char child_tile_tr[8];
extern unsigned char child_tile_ml[8];
extern unsigned char child_tile_mc[8];
extern unsigned char child_tile_mr[8];
extern unsigned char child_tile_bl[8];
extern unsigned char child_tile_bc[8];
extern unsigned char child_tile_br[8];
extern unsigned char child_tile_tl_f2[8];
extern unsigned char child_tile_tc_f2[8];
extern unsigned char child_tile_tr_f2[8];
extern unsigned char child_tile_ml_f2[8];
extern unsigned char child_tile_mc_f2[8];
extern unsigned char child_tile_mr_f2[8];
extern unsigned char child_tile_bl_f2[8];
extern unsigned char child_tile_bc_f2[8];
extern unsigned char child_tile_br_f2[8];

// === TEENAGER STAGE ===
extern unsigned char teen_tile_tl[8];
extern unsigned char teen_tile_tc[8];
extern unsigned char teen_tile_tr[8];
extern unsigned char teen_tile_ml[8];
extern unsigned char teen_tile_mc[8];
extern unsigned char teen_tile_mr[8];
extern unsigned char teen_tile_bl[8];
extern unsigned char teen_tile_bc[8];
extern unsigned char teen_tile_br[8];
extern unsigned char teen_tile_tl_f2[8];
extern unsigned char teen_tile_tc_f2[8];
extern unsigned char teen_tile_tr_f2[8];
extern unsigned char teen_tile_ml_f2[8];
extern unsigned char teen_tile_mc_f2[8];
extern unsigned char teen_tile_mr_f2[8];
extern unsigned char teen_tile_bl_f2[8];
extern unsigned char teen_tile_bc_f2[8];
extern unsigned char teen_tile_br_f2[8];

// === ADULT STAGE ===
extern unsigned char adult_tile_tl[8];
extern unsigned char adult_tile_tc[8];
extern unsigned char adult_tile_tr[8];
extern unsigned char adult_tile_ml[8];
extern unsigned char adult_tile_mc[8];
extern unsigned char adult_tile_mr[8];
extern unsigned char adult_tile_bl[8];
extern unsigned char adult_tile_bc[8];
extern unsigned char adult_tile_br[8];
extern unsigned char adult_tile_tl_f2[8];
extern unsigned char adult_tile_tc_f2[8];
extern unsigned char adult_tile_tr_f2[8];
extern unsigned char adult_tile_ml_f2[8];
extern unsigned char adult_tile_mc_f2[8];
extern unsigned char adult_tile_mr_f2[8];
extern unsigned char adult_tile_bl_f2[8];
extern unsigned char adult_tile_bc_f2[8];
extern unsigned char adult_tile_br_f2[8];

// === DEAD STAGE ===
extern unsigned char dead_tile_tl[8];
extern unsigned char dead_tile_tc[8];
extern unsigned char dead_tile_tr[8];
extern unsigned char dead_tile_ml[8];
extern unsigned char dead_tile_mc[8];
extern unsigned char dead_tile_mr[8];
extern unsigned char dead_tile_bl[8];
extern unsigned char dead_tile_bc[8];
extern unsigned char dead_tile_br[8];
extern unsigned char dead_tile_tl_f2[8];
extern unsigned char dead_tile_tc_f2[8];
extern unsigned char dead_tile_tr_f2[8];
extern unsigned char dead_tile_ml_f2[8];
extern unsigned char dead_tile_mc_f2[8];
extern unsigned char dead_tile_mr_f2[8];
extern unsigned char dead_tile_bl_f2[8];
extern unsigned char dead_tile_bc_f2[8];
extern unsigned char dead_tile_br_f2[8];

// --- Tile/letter code macros ---
#define FROG_CHILD_TILE_TL_CODE 204
#define FROG_CHILD_TILE_TR_CODE 205
#define FROG_CHILD_TILE_BL_CODE 206
#define FROG_CHILD_TILE_BR_CODE 207

#define LETTER_H_CODE 72
#define LETTER_I_CODE 73
#define LETTER_J_CODE 74
#define LETTER_K_CODE 75
#define LETTER_L_CODE 76
#define LETTER_M_CODE 77
#define LETTER_N_CODE 78
#define LETTER_O_CODE 79
#define LETTER_P_CODE 80
#define LETTER_Q_CODE 81
#define LETTER_R_CODE 82
#define LETTER_S_CODE 83
#define LETTER_T_CODE 84
#define LETTER_U_CODE 85
#define LETTER_V_CODE 86
#define LETTER_W_CODE 87

// Define the memory address for our custom character set RAM buffer
// This should be on a 1K boundary. 0xD000 is a common choice.
#define CHARSET_MEM_ADDR 0xB000

// Define the page for CHBAS_REG, derived from CHARSET_MEM_ADDR
#define CHARSET_BUFFER_PAGE (CHARSET_MEM_ADDR >> 8)

// Hardware pointer for direct CHBAS access
#define CHBAS_HW_PTR ((volatile unsigned char*)0x02F4)

// To store the original OS CHBAS value
extern unsigned char original_os_chbas;

// Charset positions for pet tiles.
// cc65 conio converts: printable ATASCII 32-96 → screen = atascii-32 (range 0-64);
//   control ATASCII 0-31 → screen = atascii+64 (range 64-95);
//   lowercase ATASCII 97+ → screen = atascii (raw, range 97+).
// Our tiles at screen codes 70-78 = ATASCII ctrl 6-14 (ACK..SO).
// None of those are ever output by the UI.  Box-drawing chars (0x11-0x13, etc.)
// land at screen codes 81-83 — safely outside our range.
#define CUSTOM_CHAR_START 70
// Define the offset from CUSTOM_CHAR_START for animation frame characters
// The 9 main pet tiles will be CUSTOM_CHAR_START to CUSTOM_CHAR_START+8
// Animation frames will start after that.
#define PET_ANIM_FRAME_OFFSET 9

// Total number of custom characters needed: 9 for main pet, 4 for animation
#define NUM_CUSTOM_CHARS (9 + 4)

void load_custom_charset(PetStage stage);
void restore_original_charset(void);
// Animation is now handled within load_custom_charset()
// Debug function declarations removed

// Global string for LCS debug messages
extern char g_lcs_debug_message[];

// Global string for TP0 debug messages
extern char g_tp0_debug_message[];

// Global string for CHBAS/charset_base debug messages
extern char g_chbas_debug_message[];

// Global flag to indicate if our custom charset is active
extern unsigned char g_custom_charset_active;

// Declaration for a blank tile (all pixels off)
extern const unsigned char blank_tile[8];

#endif // PET_TILES_H
