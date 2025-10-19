#ifndef MEMORY_H
#define MEMORY_H

#include "../../kernel/kernel.h"

#define HEAP_START 0x200000
#define HEAP_SIZE 0x100000

typedef struct memory_block {
    unsigned int size;
    unsigned char is_free;
    struct memory_block* next;
    struct memory_block* prev;
} memory_block_t;

void memory_init();

void* malloc(unsigned int size);

void free(void* ptr);

#endif
