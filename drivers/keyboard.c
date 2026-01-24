#include "io.h"
#include "screen.h"
#include "../kernel/util.h"

extern void execute_command(char *input);

const char sc_ascii[] = { '?', '?', '1', '2', '3', '4', '5', '6',     
    '7', '8', '9', '0', '-', '=', '?', '?', 'Q', 'W', 'E', 'R', 'T', 'Y', 
    'U', 'I', 'O', 'P', '[', ']', '?', '?', 'A', 'S', 'D', 'F', 'G', 'H', 
    'J', 'K', 'L', ';', '\'', '`', '?', '\\', 'Z', 'X', 'C', 'V', 'B', 'N', 
    'M', ',', '.', '/', '?', '?', '?', ' '};

char key_buffer[256]; 

void keyboard_handler() {
    uint8_t scancode = port_byte_in(0x60);

    if (scancode == 0x1C) {
        print("\n");
        execute_command(key_buffer);
        key_buffer[0] = '\0';
    } else if (scancode == 0x0E) {
        int len = strlen(key_buffer);
        if (len > 0) {
            key_buffer[len-1] = '\0';
            print_backspace(); 
        }
    } else if (scancode < 58 && scancode > 0) {
        char letter = sc_ascii[(int)scancode];
        append(key_buffer, letter);
        char str[2] = {letter, '\0'};
        print(str);
    }
    port_byte_out(0x20, 0x20);
}