/* vga.c

   Arvid Björne & Theodor Poli

 */

#include "vga.h"

/* TODO: verify both addresses against the course memory map */
#define VGA_FRAMEBUFFER_ADDR  0x08000000   /* pixel memory */
#define VGA_CTRL_ADDR        0x04000100   /* buffer controller (unused for now) */

static volatile unsigned char *const framebuffer =
    (volatile unsigned char *) VGA_FRAMEBUFFER_ADDR;

void vga_clear(unsigned char color) {
    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++)
        framebuffer[i] = color;
}

void vga_set_pixel(int x, int y, unsigned char color) {
    if (x < 0 || x >= VGA_WIDTH || y < 0 || y >= VGA_HEIGHT)
        return;
    framebuffer[y * VGA_WIDTH + x] = color;
}

void vga_fill_rect(int x, int y, int w, int h, unsigned char color) {
    for (int j = y; j < y + h; j++)
        for (int i = x; i < x + w; i++)
            vga_set_pixel(i, j, color);
}