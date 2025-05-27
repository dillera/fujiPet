#ifndef PET_TILES_H
#define PET_TILES_H

#include <stdint.h>
#include <conio.h>

extern unsigned char original_chbas;

// Custom tile data for 3x3 pet display
// --- Child stage ---
extern unsigned char frog_child_tile_tl[8];
extern unsigned char frog_child_tile_tc[8];
extern unsigned char frog_child_tile_tr[8];
extern unsigned char frog_child_tile_ml[8];
extern unsigned char frog_child_tile_mc[8];
extern unsigned char frog_child_tile_mr[8];
extern unsigned char frog_child_tile_bl[8];
extern unsigned char frog_child_tile_bc[8];
extern unsigned char frog_child_tile_br[8];
extern unsigned char frog_child_tile_tl_f2[8];
extern unsigned char frog_child_tile_tr_f2[8];
extern unsigned char frog_child_tile_bl_f2[8];
extern unsigned char frog_child_tile_br_f2[8];

// --- Teenager stage ---
extern unsigned char frog_teen_tile_tl[8];
extern unsigned char frog_teen_tile_tr[8];
extern unsigned char frog_teen_tile_bl[8];
extern unsigned char frog_teen_tile_br[8];
extern unsigned char frog_teen_tile_tl_f2[8];
extern unsigned char frog_teen_tile_tr_f2[8];

// --- Adult stage ---
extern unsigned char frog_adult_tile_tl[8];
extern unsigned char frog_adult_tile_tr[8];
extern unsigned char frog_adult_tile_bl[8];
extern unsigned char frog_adult_tile_br[8];
extern unsigned char frog_adult_tile_tl_f2[8];
extern unsigned char frog_adult_tile_tr_f2[8];

// --- Dead pet stage ---
extern unsigned char dead_pet_tile_tl[8];
extern unsigned char dead_pet_tile_tr[8];
extern unsigned char dead_pet_tile_bl[8];
extern unsigned char dead_pet_tile_br[8];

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

void load_custom_charset(void);
void restore_original_charset(void);
void load_animation_frame(unsigned char frame_number);
void debug_print_custom_charset(void);

#endif // PET_TILES_H
