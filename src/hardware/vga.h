#ifndef VGA_H
#define VGA_H

#define VGA_WIDTH   320
#define VGA_HEIGHT  240

/* 8-bit colour: RRRGGGBB */
#define VGA_RGB(r, g, b) ((unsigned char)((((r) & 7) << 5) | (((g) & 7) << 2) | ((b) & 3)))
#define VGA_BLACK  0x00
#define VGA_BLUE   0x03
#define VGA_GREEN  0x1C
#define VGA_RED    0xE0
#define VGA_WHITE  0xFF

void vga_clear();
void vga_set_pixel(int x, int y, unsigned char color);
void vga_fill_rect(int x, int y, int w, int h, unsigned char color);
void vga_draw_char(int x, int y, char c, int scale, unsigned char color);
void vga_draw_string(int x, int y, const char *s, int scale, unsigned char color);
void vga_hello_world(void);

#endif