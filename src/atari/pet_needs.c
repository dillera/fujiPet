#include "pet_needs.h"
#include <stdlib.h>

// Define the array of need names (max ~10 chars so "NEED: <name>" fits in status bar)
const char* need_names[TOTAL_NEEDS] = {
    "Hungry!",
    "Play now",
    "Need bath",
    "Get meds",
    "Attention"
};

// Initialize the current need
PetNeed current_need = NEED_FOOD;

// Counter for updating needs
static unsigned char need_update_counter = 0;

// Update the current need randomly
void update_current_need(void) {
    // Update need every other tick
    need_update_counter++;
    if (need_update_counter >= 2) {
        // Reset counter
        need_update_counter = 0;
        
        // Randomly select a new need
        current_need = (PetNeed)(rand() % TOTAL_NEEDS);
    }
}

// Get the current need as a string
const char* get_current_need_name(void) {
    return need_names[current_need];
}
