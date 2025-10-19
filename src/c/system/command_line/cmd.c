#include "../text_functions/text.h"
#include "cmd.h"
#include "../general/cursor.h"
#include "../general/string.h"
#include "../general/cursor.h"
#include "../screen/screen.h"
#include "../file_system/file_system.h"
#include "../file_editor/file_editor.h"
#include "../memory/memory.h"

typedef struct {
    const char *name;
    void (*func) ();
} Command;

static cursor_context_t cmd_cursor;
static int cmd_initialized = 0;

void cmd_line_render(const char* text, int start_pos, int length) {
    clear_line_no_cursor();
    
    if (length > 0) {
        print_text_no_cursor(text, 0xF, 0x0, current_line * 80 + 4);
    }
    
    int cursor_screen_pos = current_line * 80 + 4 + cmd_cursor.cursor_position;
    if (cmd_cursor.cursor_position >= length) {
        print_space(0xF, 0x0, cursor_screen_pos);
    }
}

void clear_line_no_cursor() {
    char *framebuffer = FRAMEBUFFER + (current_line * 80 + 4) * 2;
    for (int i = 4; i < 80; i++) {
        *framebuffer = ' ';
        *(framebuffer + 1) = get_text_color_with_background(0x0, 0x0);
        framebuffer += 2;
    }
}

void cmd_cursor_update(int screen_position) {
    put_cursor(screen_position);
}

void screensaver_command() {
    start_screensaver();
}

void help_command() {
    print_text_with_next_line("Available commands:", 0xF, 0x0, &current_line);
    print_text_with_next_line("  help - Show this help message", 0x7, 0x0, &current_line);
    print_text_with_next_line("  clear - Clear the screen", 0x7, 0x0, &current_line);
    print_text_with_next_line("  screensaver - Start the screensaver", 0x7, 0x0, &current_line);
    print_text_with_next_line("  create <name> - Create a new file", 0x7, 0x0, &current_line);
    print_text_with_next_line("  edit <name> - Edit an existing file",  0x7, 0x0, &current_line);
    print_text_with_next_line("  list - List all files in system", 0x7, 0x0, &current_line);
    print_text_with_next_line("  read <name> - Read a file's content", 0x7, 0x0, &current_line);
    print_text_with_next_line("  delete <name> - Delete a file", 0x7, 0x0, &current_line);
}

void clear_screen_command() {
    clear_screen();
    current_line = 0;
}

void create_file_command() {
    const char* input = cursor_get_buffer(&cmd_cursor);
    
    int i = 6;
    while (input[i] == ' ' && input[i] != '\0') {
        i++;
    }
    
    const char* filename = input + i;
    
    if (filename[0] == '\0') {
        print_text_with_next_line("Error: Please specify a filename.", 0xC, 0x0, &current_line);
        return;
    }
    
    char clean_filename[MAX_FILENAME];
    int j = 0;
    while (filename[j] != '\0' && filename[j] != ' ' && j < MAX_FILENAME - 1) {
        clean_filename[j] = filename[j];
        j++;
    }
    clean_filename[j] = '\0';
    
    int result = create_file(clean_filename);
    if (result == 0) {
        print_text_with_next_line("File created successfully.", 0xA, 0x0, &current_line);
    } else if (result == -1) {
        print_text_with_next_line("Error: File already exists.", 0xC, 0x0, &current_line);
    } else if (result == -2) {
        print_text_with_next_line("Error: Too many files in system.", 0xC, 0x0, &current_line);
    } else if (result == -4) {
        print_text_with_next_line("Error: Not enough memory.", 0xC, 0x0, &current_line);
    }
}

void edit_file_command() {
    const char* input = cursor_get_buffer(&cmd_cursor);
    
    int i = 4;
    while (input[i] == ' ' && input[i] != '\0') {
        i++;
    }
    
    const char* filename = input + i;
    
    if (filename[0] == '\0') {
        print_text_with_next_line("Error: Please specify a filename.", 0xC, 0x0, &current_line);
        return;
    }
    
    char clean_filename[MAX_FILENAME];
    int j = 0;
    while (filename[j] != '\0' && filename[j] != ' ' && j < MAX_FILENAME - 1) {
        clean_filename[j] = filename[j];
        j++;
    }
    clean_filename[j] = '\0';
    
    int result = edit_file(clean_filename);
    if (result == -1) {
        print_text_with_next_line("Error: File not found.", 0xC, 0x0, &current_line);
    }
}

void list_files_command() {
    int count = list_files();
    if (count == 0) {
        print_text_with_next_line("No files in system.", 0x7, 0x0, &current_line);
    }
}

void read_file_command() {
    const char* input = cursor_get_buffer(&cmd_cursor);
    
    int i = 4;
    while (input[i] == ' ' && input[i] != '\0') {
        i++;
    }
    
    const char* filename = input + i;
    
    if (filename[0] == '\0') {
        print_text_with_next_line("Error: Please specify a filename.", 0xC, 0x0, &current_line);
        return;
    }
    
    char clean_filename[MAX_FILENAME];
    int j = 0;
    while (filename[j] != '\0' && filename[j] != ' ' && j < MAX_FILENAME - 1) {
        clean_filename[j] = filename[j];
        j++;
    }
    clean_filename[j] = '\0';
    
    int result = read_file(clean_filename);
    if (result == -1) {
        print_text_with_next_line("Error: File not found.", 0xC, 0x0, &current_line);
    } else if (result == -2) {
        print_text_with_next_line("Error: File is empty.", 0xC, 0x0, &current_line);
    }
}

void delete_file_command() {
    const char* input = cursor_get_buffer(&cmd_cursor);
    
    int i = 6;
    while (input[i] == ' ' && input[i] != '\0') {
        i++;
    }
    
    const char* filename = input + i;
    
    if (filename[0] == '\0') {
        print_text_with_next_line("Error: Please specify a filename.", 0xC, 0x0, &current_line);
        return;
    }
    
    char clean_filename[MAX_FILENAME];
    int j = 0;
    while (filename[j] != '\0' && filename[j] != ' ' && j < MAX_FILENAME - 1) {
        clean_filename[j] = filename[j];
        j++;
    }
    clean_filename[j] = '\0';
    
    int result = delete_file(clean_filename);
    if (result == 0) {
        print_text_with_next_line("File deleted successfully.", 0xA, 0x0, &current_line);
    } else if (result == -1) {
        print_text_with_next_line("Error: File not found.", 0xC, 0x0, &current_line);
    }
}

Command commands[] = {
    {"help", help_command},
    {"clear", clear_screen_command},
    {"screensaver", screensaver_command},
    {"create", create_file_command},
    {"edit", edit_file_command},
    {"list", list_files_command},
    {"read", read_file_command},
    {"delete", delete_file_command},
    {(void*)0, (void*)0}
};

int current_line = 0;

void init_command_line_cursor() {
    if (!cmd_initialized) {
        cursor_init(&cmd_cursor, 0, 76, current_line, 4, cmd_line_render, cmd_cursor_update);
        cmd_initialized = 1;
        
        filesystem_init();
    }
    
    current_line = 0;
    cmd_cursor.screen_line = current_line;
    cmd_cursor.screen_column = 4;
    print_os();
}

void print_os() {
    print_text_no_cursor("OS> ", 0xA, 0x0, current_line * 80);
    // put_cursor(current_line * 80 + 4);
    cursor_update_screen_position(&cmd_cursor);
}

void check_line_and_scroll() {
    if (current_line >= 25) {
        scroll_screen_up();
        current_line = 24;
    }
}

void check_enter_and_execute() {
    const char* input = cursor_get_buffer(&cmd_cursor);
    
    if (cursor_get_length(&cmd_cursor) > 0) {
        execute_command(input);
    }
    
    if (file_editor_mode) {
        return;
    }
    
    current_line++;
    cursor_clear(&cmd_cursor);
    check_line_and_scroll();
    
    cursor_update_screen_position(&cmd_cursor);

    cmd_cursor.screen_line = current_line;
    print_os();
}

void handle_command_line_keyboard_event(struct keyboard_event event) {
    if (event.type != EVENT_KEY_PRESSED) {
        return;
    }
    
    if (is_file_editor_mode()) {
        handle_file_editor_keyboard(event);
        return;
    }
    
    switch (event.key) {
        case KEY_ENTER:
            check_enter_and_execute();
            break;
            
        case KEY_LEFT_ARROW:
            cursor_move_left(&cmd_cursor);
            break;
            
        case KEY_RIGHT_ARROW:
            cursor_move_right(&cmd_cursor);
            break;
            
        case KEY_BACKSPACE:
            cursor_delete_left(&cmd_cursor);
            break;
            
        case KEY_DELETE:
            cursor_delete_right(&cmd_cursor);
            break;
            
        default:
            if (event.key_character >= 32 && event.key_character <= 126) {
                cursor_insert_char(&cmd_cursor, event.key_character);
            }
            break;
    }
}

void handle_key_input_cursor(char key) {
    if (key == '\n') {
        check_enter_and_execute();
        return;
    }
    
    if (key == '\b') {
        cursor_delete_left(&cmd_cursor);
        return;
    }
    
    if (key >= 32 && key <= 126) {
        cursor_insert_char(&cmd_cursor, key);
        return;
    }
}

int is_command_match(const char* input, const char* command) {
    int i = 0;
    while (command[i] != '\0') {
        if (input[i] != command[i]) {
            return 0; 
        }
        i++;
    }
    
    return 1;
}

void execute_command(const char* input) {
    for (int i = 0; commands[i].name != (void*)0; i++) {
        if (is_command_match(input, commands[i].name)) {
            ((void (*)())commands[i].func)();
            return;
        }
    }
    
    // current_line++;
    check_line_and_scroll();
    
    const char* error_msg = "Command not found. Type 'help' for available commands.";
    // print_text_preserve_cursor(error_msg, 0xC, 0x0, current_line * 80, 1);
    print_text_with_next_line(error_msg, 0xC, 0x0, &current_line);
}

cursor_context_t* get_command_line_cursor_context() {
    return &cmd_cursor;
}

void update_command_line_cursor_line(int new_line) {
    current_line = new_line;
    cmd_cursor.screen_line = new_line;
    cmd_cursor.screen_column = 4;
    cmd_cursor.cursor_position = 0;
    cursor_update_screen_position(&cmd_cursor);
}

void move_to_next_line_and_update_cursor() {
    current_line++;
    check_line_and_scroll();
    cmd_cursor.screen_line = current_line;
    cmd_cursor.screen_column = 4;
    cmd_cursor.cursor_position = 0;
    cursor_update_screen_position(&cmd_cursor);
}
