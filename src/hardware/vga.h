/* vga.h
   Arvid Björne & Theodor Poli
*/

#ifndef VGA_H
#define VGA_H

#define VGA_WIDTH             320
#define VGA_HEIGHT            240
#define VGA_FRAMEBUFFER_ADDR  0x08000000
#define VGA_CTRL_ADDR         0x04000100

/* 8-bit färger */
#define VGA_BLACK             0x00
#define VGA_BLUE              0x03
#define VGA_GREEN             0x1C
#define VGA_RED               0xE0
#define VGA_WHITE             0xFF

/* Funktionsdeklarationer */
void vga_clear(unsigned char color);
void vga_set_pixel(int x, int y, unsigned char color);
unsigned char vga_get_pixel(int x, int y);
void vga_fill_rect(int x, int y, int w, int h, unsigned char color);
void vga_draw_char(int x, int y, char c, int scale, unsigned char color);
void vga_draw_string(int x, int y, const char *s, int scale, unsigned char color);
void vga_show_text(void);

#endif /* VGA_H */