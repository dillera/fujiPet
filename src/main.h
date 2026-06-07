#ifndef MAIN_H
#define MAIN_H

// Define screen memory location for Atari (example)
#define SCREEN_MEM ((unsigned char*)0x4000)

// Pet Life Stages
typedef enum {
    PET_STAGE_EGG,
    PET_STAGE_BABY,
    PET_STAGE_CHILD,
    PET_STAGE_TEENAGER,
    PET_STAGE_ADULT,
    PET_STAGE_DEAD
} PetStage;

// Pet Needs (Indices for an array, or individual vars)
#define NEED_HUNGER     0
#define NEED_HAPPINESS  1
#define NEED_HEALTH     2
#define NEED_DISCIPLINE 3
#define MAX_NEEDS       4

// Pet Structure
typedef struct {
    PetStage stage;
    unsigned char needs[MAX_NEEDS]; // Hunger, Happiness, Health, Discipline
    unsigned int age;               // In-game time units
    unsigned char is_sick;
    unsigned char has_messed;
    unsigned char is_misbehaving; // For teenager stage
} Pet;

// Global pet variable
extern Pet g_pet;

// Animation frame counter (0 or 1)
extern unsigned char current_animation_frame;

// Function Prototypes
void init_game(void);
void update_game(void);
void render_game(void);
void handle_input(void);

void hatch_egg(void);
void update_pet_needs(void);
void feed_pet(void);
void play_with_pet(void);
void clean_pet(void);
void give_medicine(void);
void discipline_pet(void);
void show_status(void);

#endif // MAIN_H