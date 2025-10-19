#include "../text_functions/text.h"
#include "file_editor.h"
#include "../general/cursor.h"
#include "../general/string.h"

#include "../screen/screen.h"
#include "../file_system/file_system.h"

static cursor_context_t file_editor_cursor;
static int editor_line = 0;
int file_editor_mode = 0;

int count_lines_in_text(const char* text, int length) {
    int lines = 1;
    for (int i = 0; i < length; i++) {
        if (text[i] == '\n') {
            lines++;
        }
    }
    return lines;
}

void file_editor_insert_char(char ch) {
    const char* text = cursor_get_buffer(&file_editor_cursor);
    int current_length = cursor_get_length(&file_editor_cursor);
    
    if (current_length >= MAX_TEXT_BUFFER - 1) {
        return;
    }
    
    if (ch == '\n') {
        int current_lines = count_lines_in_text(text, current_length);
        if (current_lines >= 25) {
            return;
        }
    }
    
    int text_pos = 0;
    int col = 0;
    
    while (text_pos < file_editor_cursor.cursor_position && text_pos < current_length) {
        if (text[text_pos] == '\n') {
            col = 0;
        } else {
            col++;
        }
        text_pos++;
    }
    
    if (ch != '\n' && col >= 80) {
        int current_lines = count_lines_in_text(text, current_length);
        if (current_lines >= 25) {
            return;
        }
        cursor_insert_char(&file_editor_cursor, '\n');
    }
    
    cursor_insert_char(&file_editor_cursor, ch);
}


char current_editing_filename[MAX_FILENAME];

static char console_backup[SCREEN_SIZE];
static int console_saved = 0;

void save_console_state() {
    for (int i = 0; i < SCREEN_SIZE; i++) {
        console_backup[i] = FRAMEBUFFER[i];
    }
    console_saved = 1;
}

void restore_console_state() {
    if (console_saved) {
        for (int i = 0; i < SCREEN_SIZE; i++) {
            FRAMEBUFFER[i] = console_backup[i];
        }
        console_saved = 0;
    }
}

void file_editor_render(const char* text, int start_pos, int length) {
    clear_screen();
    if (length > 0) {
        int line = 0;
        int col = 0;
        int pos = 0;
        
        while (pos < length && line < 25) {
            if (text[pos] == '\n') {
                line++;
                col = 0;
                pos++;
            } else {
                if (line < 25 && col < 80) {
                    char *framebuffer = FRAMEBUFFER + (line * 80 + col) * 2;
                    *framebuffer = text[pos];
                    *(framebuffer + 1) = get_text_color_with_background(0xF, 0x0);
                    col++;
                }
                pos++;
            }
        }
        
        editor_line = line;
    }
    
    int text_pos = 0;
    int cursor_line = 0;
    int cursor_col = 0;
    
    while (text_pos < file_editor_cursor.cursor_position && text_pos < length) {
        if (text[text_pos] == '\n') {
            cursor_line++;
            cursor_col = 0;
        } else {
            cursor_col++;
        }
        text_pos++;
    }
    
    // space for cursor
    if (file_editor_cursor.cursor_position >= length && cursor_line < 25 && cursor_col < 80) {
        char *framebuffer = FRAMEBUFFER + (cursor_line * 80 + cursor_col) * 2;
        *framebuffer = ' ';
        *(framebuffer + 1) = get_text_color_with_background(0xF, 0x0);
    }
}

void file_editor_cursor_update(int screen_position) {
    const char* text = cursor_get_buffer(&file_editor_cursor);
    int length = cursor_get_length(&file_editor_cursor);
    
    int text_pos = 0;
    int line = 0;
    int col = 0;
    
    while (text_pos < file_editor_cursor.cursor_position && text_pos < length) {
        if (text[text_pos] == '\n') {
            line++;
            col = 0;
        } else {
            col++;
        }
        text_pos++;
    }
    
    int actual_screen_position = line * 80 + col;
    
    if (line < 25 && col < 80) {
        char *framebuffer = FRAMEBUFFER + (line * 80 + col) * 2;
        if (*framebuffer == '\0' || *framebuffer == ' ') {
            *framebuffer = ' ';
        }
        *(framebuffer + 1) = get_text_color_with_background(0xF, 0x0);
    }
    
    put_cursor(actual_screen_position);
}

void start_file_editor(const char* filename) {
    file_editor_mode = 1;
    
    int i = 0;
    while (filename[i] != '\0' && i < MAX_FILENAME - 1) {
        current_editing_filename[i] = filename[i];
        i++;
    }
    current_editing_filename[i] = '\0';
    
    save_console_state();
    
    clear_screen();
    
    file_t* file = find_file(filename);
    editor_line = 0;
    cursor_init(&file_editor_cursor, 0, MAX_TEXT_BUFFER - 1, editor_line, 0, 
                file_editor_render, file_editor_cursor_update);
    

    cursor_set_buffer(&file_editor_cursor, file->content);

    cursor_set_position(&file_editor_cursor, cursor_get_length(&file_editor_cursor));
    
    cursor_render(&file_editor_cursor);
}

void save_file_editor_content() {
    if (!file_editor_mode) {
        return;
    }
    
    file_t* file = find_file(current_editing_filename);
    if (file != (void*)0 && file->content) {
        const char* content = cursor_get_buffer(&file_editor_cursor);
        int length = cursor_get_length(&file_editor_cursor);
        
        int i = 0;
        while (i < length && i < file->capacity - 1) {
            file->content[i] = content[i];
            i++;
        }
        file->content[i] = '\0';
        file->size = i;
    }
}

void handle_file_editor_keyboard(struct keyboard_event event) {
    if (event.type != EVENT_KEY_PRESSED) {
        return;
    }
    
    switch (event.key) {
        case KEY_ESC:
            {
                save_file_editor_content();
            }
            exit_file_editor();
            break;
            
        case KEY_LEFT_ARROW:
            cursor_move_left(&file_editor_cursor);
            break;
            
        case KEY_RIGHT_ARROW:
            cursor_move_right(&file_editor_cursor);
            break;
            
        case KEY_UP_ARROW:
            cursor_move_up(&file_editor_cursor);
            break;
            
        case KEY_DOWN_ARROW:
            cursor_move_down(&file_editor_cursor);
            break;
            
        case KEY_BACKSPACE:
            cursor_delete_left(&file_editor_cursor);
            break;
            
        case KEY_DELETE:
            cursor_delete_right(&file_editor_cursor);
            break;    
        case KEY_ENTER:
            {
                const char* text = cursor_get_buffer(&file_editor_cursor);
                int length = cursor_get_length(&file_editor_cursor);
                int current_lines = count_lines_in_text(text, length);
                
                if (current_lines < 25) {
                    cursor_insert_char(&file_editor_cursor, '\n');
                }
            }
            break;
            
        default:
            if (event.key_character >= 32 && event.key_character <= 126) {
                file_editor_insert_char(event.key_character);
            }
            break;
    }
}

void exit_file_editor() {
    file_editor_mode = 0;
    current_editing_filename[0] = '\0';
    
    restore_console_state();
    
    extern int current_line;
    current_line++;
    extern void check_line_and_scroll();
    check_line_and_scroll();
    
    extern cursor_context_t* get_command_line_cursor_context();
    cursor_context_t* cmd_cursor = get_command_line_cursor_context();
    cmd_cursor->screen_line = current_line;

    extern void cursor_clear(cursor_context_t* ctx);
    cursor_clear(cmd_cursor);

    extern void print_os();
    print_os();
}

int is_file_editor_mode() {
    return file_editor_mode;
}