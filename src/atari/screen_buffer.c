// Ultra simple double buffering implementation for Atari
// We'll use a technique where we just wait for vertical blank before drawing
// to avoid screen tearing without requiring extra memory

#include "fujipet.h"
#include <atari.h>
#include <conio.h>
#include <peekpoke.h>

// Initialize the double buffer system
// In this simplified version, we don't actually need any initialization
void init_double_buffer(void) {
    // Nothing to do, we're just using the standard screen memory
}

// Clear the screen and wait for vertical blank to avoid tearing
void clear_back_buffer(void) {
    // Wait for vertical blank before updating screen
    wait_for_vblank();
    
    // Clear the screen
    clrscr();
}

// In this simplified version, we just wait for vertical blank
// No actual buffer swapping happens
void swap_screen_buffers(void) {
    // Wait for vertical blank to avoid tearing
    wait_for_vblank();
    
    // No actual buffer swap because we're drawing directly to the screen
    // Just making sure all operations are complete during vertical blank
}
