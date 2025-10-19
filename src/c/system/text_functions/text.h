#ifndef TEXT_H
#define TEXT_H

#define FRAMEBUFFER ((char *)0xb8000)
#define SCREEN_SIZE (80 * 25 * 2)
#define SCREEN_WIDTH 80

int get_text_color_with_background(int textColor, int backgroundColor);
void print_text(const char *text, int textColor, int backgroundColor, int position);
void print_text_preserve_cursor(const char *text, int textColor, int backgroundColor, int position, int preserve_cursor);
int get_text_length(const char *text);
int get_text_position(int line, int column);
void print_text_no_cursor(const char *text, int textColor, int backgroundColor, int position);
void print_text_with_next_line(const char *text, int textColor, int backgroundColor, int *current_line);
void print_space(int textColor, int backgroundColor, int position);

#endif