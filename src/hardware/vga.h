#ifndef VGA_H
#define VGA_H

#include <stdint.h>

// Skärmens upplösning enligt specifikationen
#define VGA_WIDTH        320
#define VGA_HEIGHT       240

// Minnesadressen för pixelbufferten från dokumentationen
#define VGA_PIXEL_BUF    0x08000000

// Färgdefinitioner (16-bit RGB565)
#define COLOR_WHITE      0xFFFF
#define COLOR_BLACK      0x0000

// Funktionsdeklarationer
void vga_clear_screen(uint16_t color);
void vga_draw_pixel(int x, int y, uint16_t color);

#endif