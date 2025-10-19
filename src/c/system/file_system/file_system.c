#include "file_system.h"
#include "../text_functions/text.h"
#include "../general/cursor.h"
#include "../screen/screen.h"
#include "../file_editor/file_editor.h"
#include "../general/string.h"
#include "../memory/memory.h"

filesystem_t filesystem;

void filesystem_init() {
    filesystem.file_count = 0;
    filesystem.max_files = MAX_FILES;
    
    filesystem.files = malloc(sizeof(file_t) * MAX_FILES);
    
    if (!filesystem.files) {
        filesystem.max_files = 0;
        return;
    }
    
    for (int i = 0; i < MAX_FILES; i++) {
        filesystem.files[i].exists = 0;
        filesystem.files[i].name[0] = '\0';
        filesystem.files[i].content = 0;
        filesystem.files[i].size = 0;
        filesystem.files[i].capacity = 0;
    }
}

int create_file(const char* filename) {
    if (find_file(filename) != (void*)0) {
        return -1;
    }
    
    if (filesystem.file_count >= filesystem.max_files) {
        return -2;
    }
    
    for (int i = 0; i < filesystem.max_files; i++) {
        if (!filesystem.files[i].exists) {
            int j = 0;
            while (filename[j] != '\0' && j < MAX_FILENAME - 1) {
                filesystem.files[i].name[j] = filename[j];
                j++;
            }
            filesystem.files[i].name[j] = '\0';
            
            filesystem.files[i].content = malloc(MAX_FILE_SIZE);
            if (!filesystem.files[i].content) {                
                return -4;
            }
            
            filesystem.files[i].content[0] = '\0';
            filesystem.files[i].size = 0;
            filesystem.files[i].capacity = MAX_FILE_SIZE;
            filesystem.files[i].exists = 1;
            
            filesystem.file_count++;
            return 0; 
        }
    }
    
    return -3; 
}

int edit_file(const char* filename) {
    file_t* file = find_file(filename);
    if (file == (void*)0) {
        return -1;
    }
    
    start_file_editor(filename);
    return 0;
}

int list_files() {
    if (filesystem.file_count == 0) {
        return 0;
    }
    
    extern int current_line;
    
    print_text_with_next_line("Files in system:", 0xF, 0x0, &current_line);
    
    for (int i = 0; i < filesystem.max_files; i++) {
        if (filesystem.files[i].exists) {
            const char* name = filesystem.files[i].name;
            print_text_with_next_line(name, 0x7, 0x0, &current_line);
        }
    }
    
    return filesystem.file_count;
}

file_t* find_file(const char* filename) {
    for (int i = 0; i < filesystem.max_files; i++) {
        if (filesystem.files[i].exists) {
            if(string_compare(filesystem.files[i].name, filename)) {
                return &filesystem.files[i];
            }
        }
    }
    return (void*)0;
}

int delete_file(const char* filename) {
    file_t* file = find_file(filename);
    if (file == (void*)0) {
        return -1;
    }

    if (file->content) {
        free(file->content);
        file->content = 0;
    }
    
    file->exists = 0;
    file->name[0] = '\0';
    file->size = 0;
    file->capacity = 0;
    
    filesystem.file_count--;
    return 0; 
}


int read_file_content(const char* filename, char* buffer, int buffer_size) {
    file_t* file = find_file(filename);
    if (file == (void*)0 || !file->content) {
        return -1;
    }
    
    int to_copy = (file->size < buffer_size - 1) ? file->size : buffer_size - 1;
    for (int i = 0; i < to_copy; i++) {
        buffer[i] = file->content[i];
    }
    buffer[to_copy] = '\0';
    
    return to_copy; 
}

int read_file(const char* filename) {
    file_t* file = find_file(filename);
    if (file == (void*)0 || !file->content) {
        return -1;
    }
    
    if (file->size == 0) {
        return -2; 
    }
    
    extern int current_line;
    print_text_with_next_line("File Content:", 0xF, 0x0, &current_line);
    
    char line_buffer[80];
    int line_pos = 0;
    int content_pos = 0;
    
    while (content_pos < file->size && file->content[content_pos] != '\0') {
        char current_char = file->content[content_pos];
        
        if (current_char == '\n') {
            line_buffer[line_pos] = '\0';
            if (line_pos > 0) {
                print_text_with_next_line(line_buffer, 0x7, 0x0, &current_line);
            } else {
                print_text_with_next_line("", 0x7, 0x0, &current_line);
            }
            line_pos = 0;
        } else {
            if (line_pos < 80) {
                line_buffer[line_pos] = current_char;
                line_pos++;
            }
        }
        
        content_pos++;
    }
    
    if (line_pos > 0) {
        line_buffer[line_pos] = '\0';
        print_text_with_next_line(line_buffer, 0x7, 0x0, &current_line);
    }
    
    return 0; 
}

void filesystem_cleanup() {
    if (filesystem.files) {
        for (int i = 0; i < filesystem.max_files; i++) {
            if (filesystem.files[i].content) {
                free(filesystem.files[i].content);
                filesystem.files[i].content = 0;
            }
        }
        
        free(filesystem.files);
        filesystem.files = 0;
        filesystem.file_count = 0;
        filesystem.max_files = 0;
    }
}