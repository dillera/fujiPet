#ifndef PET_EFFECTS_H
#define PET_EFFECTS_H

// Effect types
#define EFFECT_NONE      0
#define EFFECT_FEED      1
#define EFFECT_PLAY      2
#define EFFECT_CLEAN     3
#define EFFECT_MEDICINE  4
#define EFFECT_DISCIPLINE 5

// Initialize effect system
void init_pet_effects(void);

// Start a visual effect
void start_visual_effect(unsigned char effect);

// Update and render active effects
void update_effects(void);

// Check if an effect is currently active
unsigned char is_effect_active(void);

#endif // PET_EFFECTS_H
