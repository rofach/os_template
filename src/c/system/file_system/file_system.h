#ifndef FILE_SYSTEM_H
#define FILE_SYSTEM_H

#include "../general/cursor.h"

#define MAX_FILES 16
#define MAX_FILENAME 32
#define MAX_FILE_SIZE 2048

typedef struct {
    char name[MAX_FILENAME];
    char* content;        
    int size;
    int exists;
    int capacity;          
} file_t;

typedef struct {
    file_t* files;
    int file_count;
    int max_files;
} filesystem_t;

void filesystem_init();
void filesystem_cleanup();
int create_file(const char* filename);
int edit_file(const char* filename);
int list_files();
file_t* find_file(const char* filename);
int delete_file(const char* filename);
int read_file_content(const char* filename, char* buffer, int buffer_size);
int read_file(const char* filename);

extern filesystem_t filesystem;

extern int file_editor_mode;
extern char current_editing_filename[MAX_FILENAME];


#endif