#ifndef FILE_EDITOR_H
#define FILE_EDITOR_H

#include "../../drivers/keyboard/keyboard.h"
#include "../general/cursor.h"

void start_file_editor(const char* filename);
void handle_file_editor_keyboard(struct keyboard_event event);
void exit_file_editor();
int is_file_editor_mode();


#endif