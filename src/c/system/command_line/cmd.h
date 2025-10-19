#ifndef CMD_H
#define CMD_H

#include "../../drivers/keyboard/keyboard.h"
#include "../general/cursor.h"

extern int current_line;

void init_command_line_cursor();

void handle_command_line_keyboard_event(struct keyboard_event event);

// void handle_key_input_cursor(char key);

void execute_command(const char* input);

void print_os();

void check_line_and_scroll();

cursor_context_t* get_command_line_cursor_context();

void update_command_line_cursor_line(int new_line);

void move_to_next_line_and_update_cursor();

#endif
