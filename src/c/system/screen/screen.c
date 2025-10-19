#include "screen.h"

void scroll_screen_up() {
    for (int line = 0; line < 24; line++) {
        for (int col = 0; col < SCREEN_WIDTH; col++) {
            int next_line_pos = (line + 1) * SCREEN_WIDTH + col;
            int prev_line_pos = line * SCREEN_WIDTH + col;
            
            FRAMEBUFFER[prev_line_pos * 2] = FRAMEBUFFER[next_line_pos * 2];
            FRAMEBUFFER[prev_line_pos * 2 + 1] = FRAMEBUFFER[next_line_pos * 2 + 1];
        }
    }
    
    for (int col = 0; col < SCREEN_WIDTH; col++) {
        int pos = 24 * SCREEN_WIDTH + col;
        FRAMEBUFFER[pos * 2] = ' ';
        FRAMEBUFFER[pos * 2 + 1] = get_text_color_with_background(0x0, 0x0);
    }
}

void scroll_screen_down() {
    for (int line = 24; line > 0; line--) {
        for (int col = 0; col < SCREEN_WIDTH; col++) {
            int prev_line_pos = (line - 1) * SCREEN_WIDTH + col;
            int next_line_pos = line * SCREEN_WIDTH + col;
            
            FRAMEBUFFER[next_line_pos * 2] = FRAMEBUFFER[prev_line_pos * 2];
            FRAMEBUFFER[next_line_pos * 2 + 1] = FRAMEBUFFER[prev_line_pos * 2 + 1];
        }
    }
    
    for (int col = 0; col < SCREEN_WIDTH; col++) {
        int pos = 0 * SCREEN_WIDTH + col;
        FRAMEBUFFER[pos * 2] = ' ';
        FRAMEBUFFER[pos * 2 + 1] = get_text_color_with_background(0x0, 0x0);
    }
}

void clear_screen() {
    for (int i = 0; i < SCREEN_SIZE; i += 2) {
        FRAMEBUFFER[i] = ' ';
        FRAMEBUFFER[i + 2] = get_text_color_with_background(0x0, 0x0);
    }
}