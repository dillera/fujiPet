#include "pet_effects.h"
#include <conio.h>
#include "../main.h"

// Define visual effect display timers and state
static unsigned char effect_timer = 0;
static unsigned char effect_active = 0;
static unsigned char effect_type = EFFECT_NONE;
static unsigned char effect_frame = 0;

// Characters for various effects
static const unsigned char food_chars[] = {0x1C, 0x1F, 0x1B, 0x5, 0x0}; // Food symbols
static const unsigned char play_chars[] = {'O', '*', '+', 'o', '.'}; // Play animation
static const unsigned char clean_chars[] = {0x7A, 0x7C, 0x7E, 0x11, 0x5}; // Clean effect
static const unsigned char med_chars[] = {'+', 'x', '+', 'X', '+'}; // Medicine symbols

// Initialize effect system
void init_pet_effects(void) {
    effect_active = 0;
    effect_timer = 0;
    effect_type = EFFECT_NONE;
    effect_frame = 0;
}

// Start a visual effect
void start_visual_effect(unsigned char effect) {
    effect_active = 1;
    effect_timer = 0;
    effect_type = effect;
    effect_frame = 0;
}

// Update and render active effects
void update_effects(void) {
    unsigned char x, y;
    unsigned char display_char;
    
    // If no effect is active, return
    if (!effect_active) {
        return;
    }
    
    // Update effect timer
    effect_timer++;
    
    // Advance effect frame every 5 ticks
    if (effect_timer % 5 == 0) {
        effect_frame++;
        
        // Effect times out after 5 frames
        if (effect_frame >= 5) {
            effect_active = 0;
            return;
        }
    }
    
    // Display the effect based on type
    switch (effect_type) {
        case EFFECT_FEED:
            // Food effect appears above the pet
            x = 16;
            y = 6;
            display_char = food_chars[effect_frame];
            break;
            
        case EFFECT_PLAY:
            // Play effect appears to the side of pet
            x = 21;
            y = 10;
            display_char = play_chars[effect_frame];
            break;
            
        case EFFECT_CLEAN:
            // Clean effect appears all around pet (different positions per frame)
            switch (effect_frame) {
                case 0: x = 17; y = 7; break;
                case 1: x = 19; y = 8; break;
                case 2: x = 15; y = 9; break;
                case 3: x = 18; y = 10; break;
                default: x = 16; y = 8;
            }
            display_char = clean_chars[effect_frame];
            break;
            
        case EFFECT_MEDICINE:
            // Medicine effect appears by pet's mouth
            x = 18;
            y = 9;
            display_char = med_chars[effect_frame];
            break;
            
        case EFFECT_DISCIPLINE:
            // Discipline effect (exclamation point)
            x = 17;
            y = 6;
            display_char = '!';
            break;
            
        default:
            // No effect or unknown effect
            return;
    }
    
    // Display the effect character
    cputcxy(x, y, display_char);
}

// Check if an effect is currently active
unsigned char is_effect_active(void) {
    return effect_active;
}
