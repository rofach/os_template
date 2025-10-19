#include "text.h"
#include "../general/cursor.h"

int get_text_color_with_background(int textColor, int backgroundColor) 
{
    return (backgroundColor << 4) | textColor;
}

void print_space(int textColor, int backgroundColor, int position) 
{
    char *framebuffer = FRAMEBUFFER + position * 2;
    *framebuffer = ' ';
    *(framebuffer + 1) = get_text_color_with_background(textColor, backgroundColor);
}

void print_text(const char *text, int textColor, int backgroundColor, int position) 
{
    char *framebuffer = FRAMEBUFFER + position * 2;
    int text_length = get_text_length(text);
    while (*text != '\0') 
    {
        *framebuffer = *text;
        *(framebuffer + 1) = get_text_color_with_background(textColor, backgroundColor);
        framebuffer += 2;
        text++;
    }
    print_space(textColor, backgroundColor, position + text_length);
    int cursor_pos = text_length + position;
    put_cursor(cursor_pos);
}

void print_text_preserve_cursor(const char *text, int textColor, int backgroundColor, int position, int preserve_cursor) 
{
    char *framebuffer = FRAMEBUFFER + position * 2;
    int text_length = get_text_length(text);
    while (*text != '\0') 
    {
        *framebuffer = *text;
        *(framebuffer + 1) = get_text_color_with_background(textColor, backgroundColor);
        framebuffer += 2;
        text++;
    }
    print_space(textColor, backgroundColor, position + text_length);
    
    if (!preserve_cursor) {
        int cursor_pos = text_length + position;
        put_cursor(cursor_pos);
    }
}

void print_text_no_cursor(const char *text, int textColor, int backgroundColor, int position) {
    char *framebuffer = FRAMEBUFFER + position * 2;
    while (*text != '\0') {
        *framebuffer = *text;
        *(framebuffer + 1) = get_text_color_with_background(textColor, backgroundColor);
        framebuffer += 2;
        text++;
    }
}

int get_text_length(const char *text) 
{
    int length = 0;
    while (*text != '\0') 
    {
        length++;
        text++;
    }
    return length;
}   

int get_text_position(int line, int column) 
{
    return line * SCREEN_WIDTH + column;
}

void print_text_with_next_line(const char *text, int textColor, int backgroundColor, int *current_line) {
    extern void check_line_and_scroll();

    (*current_line)++;
    check_line_and_scroll();

    int new_position = (*current_line) * 80;

    print_text_preserve_cursor(text, textColor, backgroundColor, new_position, 1);
}

