#include "memory.h"

static memory_block_t* mem_start = (memory_block_t*)HEAP_START;
static unsigned char initialized = 0;

void memory_init() {
    if (initialized) {
        return;
    }
    
    mem_start->size = HEAP_SIZE - sizeof(memory_block_t);
    mem_start->is_free = 1;
    mem_start->next = 0;
    mem_start->prev = 0;
    
    initialized = 1;
}

void* malloc(unsigned int size) {
    if (!initialized) {
        memory_init();
    }
    
    if (size == 0) {
        return 0;
    }
    
    memory_block_t* current = mem_start;
    
    while (current) {
        if (current->is_free && current->size >= size) {
            if (current->size >= size + sizeof(memory_block_t) + 8) {
                memory_block_t* new_block = (memory_block_t*)((unsigned char*)current + sizeof(memory_block_t) + size);
                new_block->size = current->size - size - sizeof(memory_block_t);
                new_block->is_free = 1;
                new_block->next = current->next;
                new_block->prev = current;
                if (current->next) {
                    current->next->prev = new_block;
                }
                current->size = size;
                current->next = new_block;
            }
            
            current->is_free = 0;

            return (void*)((unsigned char*)current + sizeof(memory_block_t));
        }
        
        current = current->next;
    }
    
    return 0;
}

void free(void* ptr) {
    if (!ptr || !initialized) {
        return;
    }
    
    memory_block_t* block_to_free = (memory_block_t*)((u8*)ptr - sizeof(memory_block_t));
    block_to_free->is_free = 1;

    // memory_free_all();

    if (block_to_free->next && block_to_free->next->is_free) {
        block_to_free->size += sizeof(memory_block_t) + block_to_free->next->size;

        block_to_free->next = block_to_free->next->next;

        if (block_to_free->next) {
            block_to_free->next->prev = block_to_free;
        }
    }
    
    if (block_to_free->prev && block_to_free->prev->is_free) {
        memory_block_t * prev_block = block_to_free->prev;

        prev_block->size += sizeof(memory_block_t) + block_to_free->size;
        
        prev_block->next = block_to_free->next;
        
        if (block_to_free->next) {
            block_to_free->next->prev = prev_block;
        }

    }
}

void memory_free_all() {
    if (!initialized) {
        return;
    }

    memory_block_t* current = mem_start;

    while (current && current->next) {
        if (current->is_free && current->next->is_free) {
            current->size += sizeof(memory_block_t) + current->next->size;
            current->next = current->next->next;
            if (current->next) {
                current->next->prev = current;
            }
        } else {
            current = current->next;
        }
    }
}