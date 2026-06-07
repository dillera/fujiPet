#include <conio.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>
#include "main.h"
#include "atari/fujipet.h"
#include "atari/pet_needs.h"
#include "atari/pet_tiles.h"
#include "atari/pet_effects.h"

// Global string for LCS debug messages (defined here)
char g_lcs_debug_message[30] = "";

// Global string for TP0 debug messages (defined here)
char g_tp0_debug_message[30] = "";

// Global string for CHBAS/charset_base debug messages (defined here)
char g_chbas_debug_message[40] = "";

Pet g_pet;
unsigned int g_tick_count = 0;

// Display settings
unsigned char use_expanded_display = 1; // Toggle between standard and expanded display - default to expanded

// Animation variables
unsigned char current_animation_frame = 0;
// Animation definitions now in fujipet.c

// Function to copy the ROM character set to our RAM buffer byte-by-byte
// This is done once at startup to avoid memcpy issues with DMA.
void initialize_ram_charset(void) {
    unsigned char *rom_charset_src = (unsigned char *)0xE000;
    unsigned char *ram_charset_dest = (unsigned char *)CHARSET_MEM_ADDR;
    unsigned short i;
    unsigned char original_sdmctl; // For saving SDMCTL state

    // Disable ANTIC DMA before memory copy
    original_sdmctl = PEEK(0xD400);         // Save current SDMCTL ($D400)
    POKE(0xD400, original_sdmctl & ~0x20);  // Disable ANTIC DMA (clear bit 5)

    for (i = 0; i < 1024; ++i) {
        ram_charset_dest[i] = rom_charset_src[i];
    }

    // Restore ANTIC DMA
    POKE(0xD400, original_sdmctl);         // Restore SDMCTL
}

void init_game(void) {
    int i;
    
    // Initialize random seed using the OS.rtclok as a source of randomness
    // This ensures different sequences of needs each time the game runs
    srand(OS.rtclok[2] + OS.rtclok[1] * 256 + OS.rtclok[0] * 65536);
    
    g_pet.stage = PET_STAGE_EGG;
    for (i = 0; i < MAX_NEEDS; ++i) g_pet.needs[i] = 10;
    g_pet.age = 0;
    g_pet.is_sick = 0;
    g_pet.has_messed = 0;
    g_pet.is_misbehaving = 0;
    init_pet_effects();
    init_graphics();
}

// update_pet_animation is now implemented in fujipet.c

void update_pet_needs(void)
{
    // Placeholder for hunger/happiness/health decay logic.
    // Animation is advanced once per frame in render_game() — do NOT call it here.
}

void update_game(void) {
    // Life cycle progression logic - 10 ticks per stage
    switch(g_pet.stage) {
        case PET_STAGE_EGG:
            // Set background color for egg stage when the game starts
            if (g_tick_count == 0) {
                set_background_for_stage(PET_STAGE_EGG);
            }
            
            if (g_tick_count >= 10) {
                g_pet.stage = PET_STAGE_BABY;
                g_tick_count = 0;
                play_hatch_sound();
                set_background_for_stage(PET_STAGE_BABY);
                load_custom_charset(g_pet.stage);
                draw_full_screen();
            }
            break;

        case PET_STAGE_BABY:
            if (g_tick_count >= 10) {
                g_pet.stage = PET_STAGE_CHILD;
                g_tick_count = 0;
                play_baby_to_child_sound();
                set_background_for_stage(PET_STAGE_CHILD);
                load_custom_charset(g_pet.stage);
                draw_full_screen();
            }
            break;

        case PET_STAGE_CHILD:
            if (g_tick_count >= 10) {
                g_pet.stage = PET_STAGE_TEENAGER;
                g_tick_count = 0;
                play_child_to_teen_sound();
                set_background_for_stage(PET_STAGE_TEENAGER);
                load_custom_charset(g_pet.stage);
                draw_full_screen();
            }
            break;

        case PET_STAGE_TEENAGER:
            if (g_tick_count >= 10) {
                g_pet.stage = PET_STAGE_ADULT;
                g_tick_count = 0;
                play_teen_to_adult_sound();
                set_background_for_stage(PET_STAGE_ADULT);
                load_custom_charset(g_pet.stage);
                draw_full_screen();
            }
            break;

        case PET_STAGE_ADULT:
            if (g_tick_count >= 10) {
                g_pet.stage = PET_STAGE_DEAD;
                g_tick_count = 0;
                play_death_sound();
                set_background_for_stage(PET_STAGE_DEAD);
                draw_full_screen();
            }
            break;

        case PET_STAGE_DEAD:
            if (g_tick_count >= 10) {
                g_pet.stage = PET_STAGE_EGG;
                g_tick_count = 0;
                init_game();
                set_background_for_stage(PET_STAGE_EGG);
                draw_full_screen();
            }
            break;
    }
    
        // Update pet needs (hunger, happiness, etc.)
    update_pet_needs();
    
    // Update current need randomly
    update_current_need();
}

void render_game(void) {
    // Sync to vertical blank once per frame — no screen clear (no flash).
    // Border and icons are persistent; only pet tiles + status change each frame.
    wait_for_vblank();
    draw_pet_expanded(g_pet.stage);
    draw_status_bar();
    update_pet_animation();
    update_effects();
    g_tick_count++;
}

void handle_input(void) {
    // Check for keypresses
    unsigned char key;
    
    if (kbhit()) {
        key = cgetc();
        
        switch (key) {
            case 'e': // Toggle expanded display
            case 'E':
                use_expanded_display = !use_expanded_display;
                clrscr(); // Clear screen for the display change
                break;
                
            // Add more key handlers as needed
            default:
                break;
        }
    }
}

int main(void) {
    // Initialize the game
    init_game();
    
    // Draw initial screen
    cputsxy(0, 0, "Fujinet Pet Initializing...");
    cputsxy(0, 1, "Press any key to start.");
    // Debug messages can be displayed here if needed, or after clrscr in wait_for_key_and_clear
    // cputsxy(0, 2, g_lcs_debug_message);
    // cputsxy(0, 3, g_tp0_debug_message);
    // cputsxy(0, 4, g_chbas_debug_message);

    wait_for_key_and_clear();
    initialize_ram_charset();
    load_custom_charset(g_pet.stage);
    set_background_for_stage(g_pet.stage);
    draw_full_screen();  // draw border + icons once; never cleared in the render loop

    // Main game loop
    {
        volatile int i;  // For frame rate limiting
        while (1) {
            update_game();
            render_game();
            handle_input();
            
            // Simple frame rate limiting
            // (This is just for testing, you might want to use a better method)
            for (i = 0; i < 10000; i++);
        }
    }
    
    return 0;
}

// Pet action implementations
void hatch_egg(void)
{
    // Special hatching effect
    start_visual_effect(EFFECT_FEED);
    // Stage change handled elsewhere
    g_pet.stage = PET_STAGE_BABY;
    play_hatch_sound();
}

void feed_pet(void) {
    // Show feeding visual effect
    start_visual_effect(EFFECT_FEED);
    // Increase hunger satisfaction
    if (g_pet.needs[NEED_HUNGER] < 200) {
        // Safe addition: Cap at 255 if addition would overflow
        if (g_pet.needs[NEED_HUNGER] <= 205) {
            g_pet.needs[NEED_HUNGER] += 50;
        } else {
            g_pet.needs[NEED_HUNGER] = 255;
        }
    }
}

void play_with_pet(void) {
    // Show playing visual effect
    start_visual_effect(EFFECT_PLAY);
    // Increase happiness
    if (g_pet.needs[NEED_HAPPINESS] < 200) {
        // Safe addition: Cap at 255 if addition would overflow
        if (g_pet.needs[NEED_HAPPINESS] <= 205) {
            g_pet.needs[NEED_HAPPINESS] += 50;
        } else {
            g_pet.needs[NEED_HAPPINESS] = 255;
        }
    }
}

void clean_pet(void) {
    // Show cleaning visual effect
    start_visual_effect(EFFECT_CLEAN);
    // Pet is now clean
    g_pet.has_messed = 0;
}

void give_medicine(void) {
    // Show medicine visual effect
    start_visual_effect(EFFECT_MEDICINE);
    // Heal pet
    g_pet.is_sick = 0;
    // Improve health
    if (g_pet.needs[NEED_HEALTH] < 200) {
        // Safe addition: Cap at 255 if addition would overflow
        if (g_pet.needs[NEED_HEALTH] <= 205) {
            g_pet.needs[NEED_HEALTH] += 50;
        } else {
            g_pet.needs[NEED_HEALTH] = 255;
        }
    }
}

void discipline_pet(void) {
    // Show discipline visual effect
    start_visual_effect(EFFECT_DISCIPLINE);
    // Fix misbehavior
    g_pet.is_misbehaving = 0;
    // Improve discipline
    if (g_pet.needs[NEED_DISCIPLINE] < 200) {
        // Safe addition: Cap at 255 if addition would overflow
        if (g_pet.needs[NEED_DISCIPLINE] <= 205) {
            g_pet.needs[NEED_DISCIPLINE] += 50;
        } else {
            g_pet.needs[NEED_DISCIPLINE] = 255;
        }
    }
}

void show_status(void) {
    // Just update the status display, no effect needed
    draw_status_bar();
}