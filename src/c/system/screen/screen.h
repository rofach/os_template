#ifndef SCREEN_H
#define SCREEN_H

#define FRAMEBUFFER ((char *)0xb8000)
#define SCREEN_SIZE (80 * 25 * 2)
#define SCREEN_WIDTH 80

void scroll_screen_up();
void scroll_screen_down();
void clear_screen();

#endif