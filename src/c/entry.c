#include "kernel/kernel.h"
#include "drivers/keyboard/keyboard.h"
#include "drivers/timer/timer.h"
#include "drivers/serial_port/serial_port.h"
#include "system/text_functions/text.h"
#include "system/animations/animation.h"
// #include "system/command_line/command_line.h"
#include "system/command_line/cmd.h"
#include "system/general/cursor.h"
#include "system/memory/memory.h"
#define SCREEN_SIZE (80 * 25 * 2)
#define FRAMEBUFFER ((char *)0xb8000)

unsigned int ticks = 0;
unsigned int last_key_ticks = 0;
static char framebuffer_backup[SCREEN_SIZE];
char system_status = 'n'; // 'n' = normal, 's' = screensaver

void start_screensaver() {
    for (int i = 0; i < SCREEN_SIZE; i++) {
        framebuffer_backup[i] = FRAMEBUFFER[i];
    }

   system_status = 's';
}

void stop_screensaver() {
    for (int i = 0; i < SCREEN_SIZE; i++) {
        FRAMEBUFFER[i] = framebuffer_backup[i];
    }

    system_status = 'n';
    
    extern cursor_context_t* get_command_line_cursor_context();
    extern void print_os();
    extern void cursor_clear(cursor_context_t* ctx);
    extern int current_line;
    
    cursor_context_t* cmd_cursor = get_command_line_cursor_context();
    cmd_cursor->screen_line = current_line;
    
    cursor_clear(cmd_cursor);

    extern int is_editor_mode();
    if (is_editor_mode == 0) {
        print_os();
    }

}

void exception_handler(u32 interrupt, u32 error, char *message) {
    serial_log(LOG_ERROR, message);
}

void init_kernel() {
    init_gdt();
    init_idt();
    init_exception_handlers();
    init_interrupt_handlers();
    register_timer_interrupt_handler();
    register_keyboard_interrupt_handler();
    configure_default_serial_port();
    set_exception_handler(exception_handler);
    enable_interrupts();
}

/**
 * Puts cursors in a given position. For example, position = 20 would place it in
 * the first line 20th column, position = 80 will place in the first column of the second line.
 */

/**
 * In order to avoid execution of arbitrary instructions by CPU we halt it.
 * Halt "pauses" CPU and puts it in low power mode until next interrupt occurs.
 */
_Noreturn void halt_loop() {
    while (1) { halt(); }
}

void key_handler(struct keyboard_event event) {
   if (event.type == EVENT_KEY_PRESSED) {
        if (system_status == 's') {
            stop_screensaver();
        } else {
            handle_command_line_keyboard_event(event);
        }
        last_key_ticks = ticks;
    }
}

void timer_tick_handler() {
    ticks++;

    int ticks_diff = ticks - last_key_ticks;

    if (system_status == 's') 
    {
        screensaver_animate(ticks);
    } 
    else 
    {
        if (ticks_diff > 200) 
        {
            start_screensaver();
        }
    }
}
/**
 * This is where the bootloader transfers control to.
 */
void kernel_entry() {
    init_kernel();
    memory_init();
    keyboard_set_handler(key_handler);
    timer_set_handler(timer_tick_handler);

    init_command_line_cursor();
    
    clear_screen();
    
    print_text("Type 'help' for available commands", 0x7, 0x0, 0);
    current_line = 2;
    print_os();

    halt_loop();
}
