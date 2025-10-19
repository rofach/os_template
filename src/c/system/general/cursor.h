#ifndef CURSOR_H
#define CURSOR_H

#include "../../drivers/keyboard/keyboard.h"

#define MAX_TEXT_BUFFER 2048

typedef struct {
    char buffer[MAX_TEXT_BUFFER];
    int buffer_length;
    int cursor_position;
    int left_boundary;  
    int right_boundary;
    int screen_line;
    int screen_column;
    void (*render_func)(const char* text, int start_pos, int length);
    void (*cursor_update_func)(int screen_position);
} cursor_context_t;

void put_cursor(int position);

void cursor_init(cursor_context_t* ctx, int left_boundary, int right_boundary, 
                 int screen_line, int screen_column,
                 void (*render_func)(const char* text, int start_pos, int length),
                 void (*cursor_update_func)(int screen_position));

int cursor_move_left(cursor_context_t* ctx);

int cursor_move_right(cursor_context_t* ctx);

int cursor_move_up(cursor_context_t* ctx);

int cursor_move_down(cursor_context_t* ctx);

int cursor_insert_char(cursor_context_t* ctx, char ch);

int cursor_delete_left(cursor_context_t* ctx);

int cursor_delete_right(cursor_context_t* ctx);

int cursor_set_position(cursor_context_t* ctx, int position);

int cursor_get_position(cursor_context_t* ctx);

const char* cursor_get_buffer(cursor_context_t* ctx);

int cursor_get_length(cursor_context_t* ctx);

void cursor_clear(cursor_context_t* ctx);

void cursor_set_buffer(cursor_context_t* ctx, const char* text);

void cursor_update_screen_position(cursor_context_t* ctx);

void cursor_handle_keyboard_event(cursor_context_t* ctx, struct keyboard_event event);

void cursor_render(cursor_context_t* ctx);

#endif