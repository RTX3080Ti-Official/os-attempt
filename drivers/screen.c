#include "screen.h"
#include "io.h"

int cursor_pos = 0; 

void update_hardware_cursor() {
    uint16_t position = cursor_pos;
    port_byte_out(0x3D4, 0x0E);
    port_byte_out(0x3D5, (uint8_t)((position >> 8) & 0xFF));
    port_byte_out(0x3D4, 0x0F);
    port_byte_out(0x3D5, (uint8_t)(position & 0xFF));
}

void clear_screen() {
    char* video_memory = (char*) 0xb8000;
    for (int i = 0; i < 80 * 25 * 2; i += 2) {
        video_memory[i] = ' ';      
        video_memory[i+1] = 0x0f;   
    }
    cursor_pos = 0;
    update_hardware_cursor();
}

void print(char* message) {
    handle_scrolling();
    char* video_memory = (char*) 0xb8000;
    int i = 0;
    while (message[i] != 0) {
        if (message[i] == '\n') {
            cursor_pos += 80 - (cursor_pos % 80);
        } else {
            video_memory[cursor_pos * 2] = message[i];
            video_memory[cursor_pos * 2 + 1] = 0x0f;
            cursor_pos++;
        }
        i++;
    }
    update_hardware_cursor();
}

void print_backspace() {
    if (cursor_pos > 0) {
        cursor_pos--;
        char* video_memory = (char*) 0xb8000;
        video_memory[cursor_pos * 2] = ' ';      
        video_memory[cursor_pos * 2 + 1] = 0x0f; 
        update_hardware_cursor();
    }
}

void handle_scrolling() {
    if (cursor_pos >= 80 * 25) {
        char* video_memory = (char*) 0xb8000;
        
        for (int i = 0; i < 80 * 24 * 2; i++) {
            video_memory[i] = video_memory[i + 80 * 2];
        }

        for (int i = 80 * 24 * 2; i < 80 * 25 * 2; i += 2) {
            video_memory[i] = ' ';
            video_memory[i+1] = 0x0f;
        }

        cursor_pos = 80 * 24;
    }
}