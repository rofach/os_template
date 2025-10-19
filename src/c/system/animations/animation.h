#ifndef ANIMATION_H
#define ANIMATION_H

#define SCREEN_SIZE (80 * 25 * 2)
#define FRAMEBUFFER ((char *)0xb8000)

void reset_objects();

void set_explosion_speed(int speed_divisor);

void screensaver_animate(int ticks);

#endif