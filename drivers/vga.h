#ifndef VGA_H
#define VGA_H

void put_pixel(int x, int y, unsigned char color);
void clear_screen_vga(unsigned char color);
void draw_rect(int x, int y, int width, int height, unsigned char color);
void draw_char(int x, int y, char character, unsigned char color);
void draw_string(int x, int y, char* str, unsigned char color);

#endif