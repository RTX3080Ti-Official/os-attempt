#include "../cpu/idt.h"
#include "../drivers/screen.h"
#include "../drivers/vga.h"
#include "util.h"

void main() {
    clear_screen_vga(0);

    
    draw_string(10, 10, "unanme OS", 15);
    
    draw_rect(10, 30, 60, 20, 7);
    draw_string(15, 35, "CLICK", 0);
    
    while(1);
}

void execute_command(char *input) {
    if (strcmp(input, "HELP") == 0) {
        print("Available: HELP, CLEAR, PING");
    } else if (strcmp(input, "PING") == 0) {
        print("PONG!");
    } else if (strcmp(input, "CLEAR") == 0) {
        clear_screen();
    } else {
        print("Bad command: ");
        print(input);
    }
    print("\n> ");
}