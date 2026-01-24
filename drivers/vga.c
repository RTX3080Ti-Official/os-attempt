#include "vga.h"
#include "font.h"

#define VIDEO_ADDRESS 0xA0000
#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 200

void put_pixel(int x, int y, unsigned char color) {
    if (x < 0 || x >= SCREEN_WIDTH || y < 0 || y >= SCREEN_HEIGHT) return;
    
    unsigned char* screen = (unsigned char*) VIDEO_ADDRESS;
    screen[y * SCREEN_WIDTH + x] = color;
}

void clear_screen_vga(unsigned char color) {
    unsigned char* screen = (unsigned char*) VIDEO_ADDRESS;
    for (int i = 0; i < SCREEN_WIDTH * SCREEN_HEIGHT; i++) {
        screen[i] = color;
    }
}

void draw_rect(int x, int y, int width, int height, unsigned char color) {
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            put_pixel(x + i, y + j, color);
        }
    }
}

void draw_char(int x, int y, char character, unsigned char color) {
    unsigned char *bitmap = font[(unsigned char)character];

    if (character == 'A' && font[0] == 0x00) {
        put_pixel(x, y, 4);
    }

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            int set = bitmap[i] & (1 << j);
            
            if (set) {
                put_pixel(x + j, y + i, color);
            }
        }
    }
}

void draw_string(int x, int y, char* str, unsigned char color) {
    int i = 0;
    while (str[i] != '\0') {
        draw_char(x + (i * 8), y, str[i], color);
        i++;
    }
}