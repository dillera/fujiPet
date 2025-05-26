#ifndef PET_NEEDS_H
#define PET_NEEDS_H

// Define pet needs as an enum
typedef enum {
    NEED_FOOD,
    NEED_PLAY,
    NEED_CLEAN,
    NEED_MEDICINE,
    NEED_ATTENTION,
    TOTAL_NEEDS
} PetNeed;

// Array of need names matching the enum
extern const char* need_names[TOTAL_NEEDS];

// Current active need
extern PetNeed current_need;

// Function to update the current need randomly
void update_current_need(void);

// Function to get the current need as a string
const char* get_current_need_name(void);

#endif // PET_NEEDS_H
