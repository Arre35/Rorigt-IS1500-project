/* vga.h
   Arvid Björne & Theodor Poli
*/

#ifndef VGA_H
#define VGA_H

#include "../res/sprites.h"

#define VGA_WIDTH             320
#define VGA_HEIGHT            240

//Colors in 8-bit rgb format
#define VGA_TRANSPARENT       0x00 //Used as a transparent pixel indicator
#define VGA_BLACK             0x01
#define VGA_BLUE              0x03
#define VGA_GREEN             0x1C
#define VGA_RED               0xE0
#define VGA_WHITE             0xFF


void vga_fill_screen(unsigned char color);
void vga_set_pixel(int x, int y, unsigned char color);
unsigned char vga_get_pixel(int x, int y);
void vga_draw_rect(int x, int y, int u, int v, unsigned char color);
void vga_draw_sprite(int x, int y, Sprite sprite);
void vga_draw_grid(int x, int y, int m, int n);

#endif