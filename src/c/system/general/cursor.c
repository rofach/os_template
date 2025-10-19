#include "cursor.h"
#include "../text_functions/text.h"
#include "../../kernel/kernel.h"


void cursor_init(cursor_context_t* ctx, int left_boundary, int right_boundary, 
                 int screen_line, int screen_column,
                 void (*render_func)(const char* text, int start_pos, int length),
                 void (*cursor_update_func)(int screen_position)) {
    ctx->buffer[0] = '\0';
    ctx->buffer_length = 0;
    ctx->cursor_position = left_boundary;
    ctx->left_boundary = left_boundary;
    ctx->right_boundary = right_boundary;
    ctx->screen_line = screen_line;
    ctx->screen_column = screen_column;
    ctx->render_func = render_func;
    ctx->cursor_update_func = cursor_update_func;
}

void put_cursor(int position) {
    out(0x3D4, 0x0F);
    out(0x3D5, (u8)(position & 0xFF));
    out(0x3D4, 0x0E);
    out(0x3D5, (u8)((position >> 8) & 0xFF));
}

int cursor_move_left(cursor_context_t* ctx) {
    if (ctx->cursor_position > ctx->left_boundary) {
        ctx->cursor_position--;
        cursor_update_screen_position(ctx);
        return 1;
    }
    return 0;
}

int cursor_move_right(cursor_context_t* ctx) {
    if (ctx->cursor_position < ctx->buffer_length && ctx->cursor_position < ctx->right_boundary) {
        ctx->cursor_position++;
        cursor_update_screen_position(ctx);
        return 1;
    }
    return 0;
}

int cursor_move_up(cursor_context_t* ctx) {
    const char* text = ctx->buffer;
    int current_pos = ctx->cursor_position;
    
    if (current_pos <= ctx->left_boundary) {
        return 0;
    }
    
    int line_start = current_pos;
    int line_col = 0;
    
    while (line_start > ctx->left_boundary && text[line_start - 1] != '\n') {
        line_start--;
        line_col++;
    }
    
    if (line_start <= ctx->left_boundary) {
        return 0;
    }
    
    int prev_line_start = line_start - 1;
    while (prev_line_start > ctx->left_boundary && text[prev_line_start - 1] != '\n') {
        prev_line_start--;
    }
    
    int prev_line_col = 0;
    int pos = prev_line_start;
    while (pos < line_start - 1 && prev_line_col < line_col) {
        prev_line_col++;
        pos++;
    }
    
    ctx->cursor_position = prev_line_start + prev_line_col;
    cursor_update_screen_position(ctx);
    return 1;
}

int cursor_move_down(cursor_context_t* ctx) {
    const char* text = ctx->buffer;
    int current_pos = ctx->cursor_position;
    
    if (current_pos >= ctx->buffer_length) {
        return 0;
    }
    
    int line_start = current_pos;
    int line_col = 0;
    
    while (line_start > ctx->left_boundary && text[line_start - 1] != '\n') {
        line_start--;
        line_col++;
    }
    
    int next_line_start = current_pos;
    while (next_line_start < ctx->buffer_length && text[next_line_start] != '\n') {
        next_line_start++;
    }
    
    if (next_line_start >= ctx->buffer_length) {
        return 0;
    }
    
    next_line_start++;
    
    int next_line_col = 0;
    int pos = next_line_start;
    while (pos < ctx->buffer_length && text[pos] != '\n' && next_line_col < line_col) {
        next_line_col++;
        pos++;
    }
    
    ctx->cursor_position = next_line_start + next_line_col;
    cursor_update_screen_position(ctx);
    return 1;
}

int cursor_insert_char(cursor_context_t* cursor, char ch) {
    if (cursor->buffer_length >= MAX_TEXT_BUFFER - 1) {
        return 0;
    }

    if (cursor->right_boundary < MAX_TEXT_BUFFER - 1 && cursor->cursor_position >= cursor->right_boundary) {
        return 0;
    }

    if (ch != '\n') {
        int line_start = cursor->cursor_position;
        while (line_start > 0 && cursor->buffer[line_start - 1] != '\n') {
            line_start--;
        }

        int line_end = cursor->cursor_position;
        while (line_end < cursor->buffer_length && cursor->buffer[line_end] != '\n') {
            line_end++;
        }

        int line_length = line_end - line_start;

        if (line_length >= 80) {
            return 0;
        }
    }

    for (int i = cursor->buffer_length; i > cursor->cursor_position; i--) {
        cursor->buffer[i] = cursor->buffer[i - 1];
    }

    cursor->buffer[cursor->cursor_position] = ch;
    cursor->buffer_length++;
    cursor->cursor_position++;

    cursor->buffer[cursor->buffer_length] = '\0';

    cursor_update_screen_position(cursor);
    cursor_render(cursor);

    return 1;
}

int cursor_delete_left(cursor_context_t* cursor) {
    if (cursor->cursor_position <= cursor->left_boundary) {
        return 0; 
    }

    if (cursor->buffer_length == 0) {
        return 0;
    }
    
    if (cursor->cursor_position > 0 && cursor->buffer[cursor->cursor_position - 1] == '\n') {
        int current_line_start = cursor->cursor_position;
        
        int current_line_end = cursor->cursor_position;
        while (current_line_end < cursor->buffer_length && cursor->buffer[current_line_end] != '\n') {
            current_line_end++;
        }
        
        int current_line_length = current_line_end - current_line_start;
        
    
        int prev_line_start = cursor->cursor_position - 2;
        while (prev_line_start > 0 && cursor->buffer[prev_line_start - 1] != '\n') {
            prev_line_start--;
        }
        
        int prev_line_length = (cursor->cursor_position - 1) - prev_line_start;
        
       
        if (prev_line_length + current_line_length > 80) {
            return 0; 
        }
    }
    
    for (int i = cursor->cursor_position - 1; i < cursor->buffer_length; i++) {
        cursor->buffer[i] = cursor->buffer[i + 1];
    }

    cursor->buffer_length--;
    cursor->cursor_position--;
    
    cursor->buffer[cursor->buffer_length] = '\0';

    cursor_update_screen_position(cursor);
    cursor_render(cursor);

    return 1;
}

int cursor_delete_right(cursor_context_t* cursor) {
    if (cursor->cursor_position >= cursor->buffer_length) {
        return 0;
    }
    
    for (int i = cursor->cursor_position; i < cursor->buffer_length; i++) {
        cursor->buffer[i] = cursor->buffer[i + 1];
    }

    cursor->buffer_length--;

    cursor->buffer[cursor->buffer_length] = '\0';

    cursor_render(cursor);
    cursor_update_screen_position(cursor);

    return 1;
}

int cursor_set_position(cursor_context_t* cursor, int position) {
    if (position < cursor->left_boundary) {
        return 0;
    }

    if (position > cursor->buffer_length) {
        position = cursor->buffer_length;
    }

    cursor->cursor_position = position;
    cursor_update_screen_position(cursor);
    
    return 1;
}

int cursor_get_position(cursor_context_t* ctx) {
    return ctx->cursor_position;
}

const char* cursor_get_buffer(cursor_context_t* ctx) {
    return ctx->buffer;
}

int cursor_get_length(cursor_context_t* ctx) {
    return ctx->buffer_length;
}

void cursor_clear(cursor_context_t* ctx) {
    ctx->buffer[0] = '\0';
    ctx->buffer_length = 0;
    ctx->cursor_position = ctx->left_boundary;
    cursor_update_screen_position(ctx);
    cursor_render(ctx);
}

void cursor_set_buffer(cursor_context_t* cursor_context, const char* text) {
    int len = 0;
    while (text[len] != '\0' && len < MAX_TEXT_BUFFER - 1) {
        cursor_context->buffer[len] = text[len];
        len++;
    }
    cursor_context->buffer[len] = '\0';
    cursor_context->buffer_length = len;
    
    if (cursor_context->cursor_position > cursor_context->buffer_length) {
        cursor_context->cursor_position = cursor_context->buffer_length;
    }
    
    cursor_update_screen_position(cursor_context);
    cursor_render(cursor_context);
}

void cursor_update_screen_position(cursor_context_t* cursor) {
    if (cursor->cursor_update_func) {
        extern int current_line;
        int screen_position = current_line * SCREEN_WIDTH + cursor->screen_column + cursor->cursor_position;
        cursor->cursor_update_func(screen_position);
    }
}

void cursor_handle_keyboard_event(cursor_context_t* cursor, struct keyboard_event event) {
    if (event.type != EVENT_KEY_PRESSED) {
        return;
    }
    
    switch (event.key) {
        case KEY_LEFT_ARROW:
            cursor_move_left(cursor);
            break;
            
        case KEY_RIGHT_ARROW:
            cursor_move_right(cursor);
            break;
            
        case KEY_BACKSPACE:
            cursor_delete_left(cursor);
            break;
            
        case KEY_DELETE:
            cursor_delete_right(cursor);
            break;
            
        default:
            if (event.key_character >= 32 && event.key_character <= 126) {
                cursor_insert_char(cursor, event.key_character);
            }
            break;
    }
}

void cursor_render(cursor_context_t* cursor) {
        int screen_position = cursor->screen_line * SCREEN_WIDTH + cursor->left_boundary;
        cursor->render_func(cursor->buffer, screen_position, cursor->buffer_length);
}

int cursor_get_screen_position(cursor_context_t* cursor) {
    return cursor->screen_line * SCREEN_WIDTH + cursor->cursor_position;
}
