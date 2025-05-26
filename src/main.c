#include <conio.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>
#include "main.h"
#include "atari/fujipet.h"
#include "atari/pet_needs.h"

Pet g_pet;
unsigned int g_tick_count = 0;

// Display settings
unsigned char use_expanded_display = 1; // Toggle between standard and expanded display - default to expanded

// Animation variables
unsigned char current_animation_frame = 0;
// Animation definitions now in fujipet.c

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
    init_graphics();
}

// update_pet_animation is now implemented in fujipet.c

void update_pet_needs(void)
{
    // This would update hunger, happiness, health, etc.
    // Placeholder for now
    
    // Update pet animation
    update_pet_animation();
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
                // Reset the screen and update background color
                clrscr();
                set_background_for_stage(PET_STAGE_BABY);
            }
            break;
            
        case PET_STAGE_BABY:
            if (g_tick_count >= 10) {
                g_pet.stage = PET_STAGE_CHILD;
                g_tick_count = 0;
                play_baby_to_child_sound();
                // Reset the screen and update background color
                clrscr();
                set_background_for_stage(PET_STAGE_CHILD);
            }
            break;
            
        case PET_STAGE_CHILD:
            if (g_tick_count >= 10) {
                g_pet.stage = PET_STAGE_TEENAGER;
                g_tick_count = 0;
                play_child_to_teen_sound();
                // Reset the screen and update background color
                clrscr();
                set_background_for_stage(PET_STAGE_TEENAGER);
            }
            break;
            
        case PET_STAGE_TEENAGER:
            if (g_tick_count >= 10) {
                g_pet.stage = PET_STAGE_ADULT;
                g_tick_count = 0;
                play_teen_to_adult_sound();
                // Reset the screen and update background color
                clrscr();
                set_background_for_stage(PET_STAGE_ADULT);
            }
            break;
            
        case PET_STAGE_ADULT:
            if (g_tick_count >= 10) {
                g_pet.stage = PET_STAGE_DEAD;
                g_tick_count = 0;
                play_death_sound();
                // Reset the screen and update background color
                clrscr();
                set_background_for_stage(PET_STAGE_DEAD);
            }
            break;
            
        case PET_STAGE_DEAD:
            // In death state, we could do something special after 10 ticks
            // like restart the game or show a special message
            if (g_tick_count >= 10) {
                // For now, let's just reset to egg after showing the death state
                g_pet.stage = PET_STAGE_EGG;
                g_tick_count = 0;
                init_game();
                // Update background color for egg stage
                set_background_for_stage(PET_STAGE_EGG);
            }
            break;
    }
    
        // Update pet needs (hunger, happiness, etc.)
    update_pet_needs();
    
    // Update current need randomly
    update_current_need();
}

void render_game(void) {
    // Clear the back buffer for the new frame
    clear_back_buffer();
    
    // Draw game elements to the back buffer
    if (use_expanded_display) {
        // Use the expanded 3x3 character display
        draw_pet_expanded(g_pet.stage, current_animation_frame);
    } else {
        // Use standard 2x2 character display
        switch (g_pet.stage) {
            case PET_STAGE_EGG: draw_egg(); break;
            case PET_STAGE_BABY: draw_pet_baby(); break;
            case PET_STAGE_CHILD: draw_pet_child(); break;
            case PET_STAGE_TEENAGER: draw_pet_teenager(); break;
            case PET_STAGE_ADULT: draw_pet_adult(); break;
            case PET_STAGE_DEAD: draw_pet_dead(); break;
            default: break;
        }
    }
    
    draw_status_bar();
    draw_action_icons();
    
    // Swap buffers to show the new frame
    // This will automatically wait for vertical blank to prevent tearing
    swap_screen_buffers();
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
    clrscr();
    cputsxy(5, 5, "FUJINET PET SIMULATOR");
    cputsxy(5, 7, "=====================");
    cputsxy(5, 10, "Game initialized!");
    cputsxy(5, 12, "Press any key to start...");
    
    // Wait for key press
    cgetc();
    
    // Main game loop
    {
        volatile int i;  // For frame rate limiting
        while (1) {
            update_game();
            render_game();
            handle_input();
            g_tick_count++;
            
            // Simple frame rate limiting
            // (This is just for testing, you might want to use a better method)
            for (i = 0; i < 10000; i++);
        }
    }
    
    return 0;
}

// Stub implementations for pet actions
void hatch_egg(void)
{
}
void feed_pet(void) {}
void play_with_pet(void) {}
void clean_pet(void) {}
void give_medicine(void) {}
void discipline_pet(void) {}
void show_status(void) {}