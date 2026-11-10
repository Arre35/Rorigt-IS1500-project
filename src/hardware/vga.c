/* vga.c

   Arvid Björne & Theodor Poli

 */

#include "vga.h"

/* TODO: verify both addresses against the course memory map */
#define VGA_FRAMEBUFFER_ADDR  0x08000000   /* pixel memory */
#define VGA_CTRL_ADDR        0x04000100   /* buffer controller (unused for now) */

static volatile unsigned char *const framebuffer =
    (volatile unsigned char *) VGA_FRAMEBUFFER_ADDR;

void vga_clear() {
    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++)
        framebuffer[i] = 0x03; /* blue */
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

/* ---- Minimal 5x7 font: one byte per row, bit 4 = leftmost pixel ---- */
#define FONT_W 5
#define FONT_H 7

static const unsigned char glyph_H[FONT_H] = {0x11,0x11,0x11,0x1F,0x11,0x11,0x11};
static const unsigned char glyph_E[FONT_H] = {0x1F,0x10,0x10,0x1E,0x10,0x10,0x1F};
static const unsigned char glyph_L[FONT_H] = {0x10,0x10,0x10,0x10,0x10,0x10,0x1F};
static const unsigned char glyph_O[FONT_H] = {0x0E,0x11,0x11,0x11,0x11,0x11,0x0E};
static const unsigned char glyph_W[FONT_H] = {0x11,0x11,0x11,0x15,0x15,0x1B,0x11};
static const unsigned char glyph_R[FONT_H] = {0x1E,0x11,0x11,0x1E,0x14,0x12,0x11};
static const unsigned char glyph_D[FONT_H] = {0x1E,0x11,0x11,0x11,0x11,0x11,0x1E};

static const unsigned char *get_glyph(char c) {
    switch (c) {
        case 'H': return glyph_H;
        case 'E': return glyph_E;
        case 'L': return glyph_L;
        case 'O': return glyph_O;
        case 'W': return glyph_W;
        case 'R': return glyph_R;
        case 'D': return glyph_D;
        default:  return 0;          /* space / unknown: draw nothing */
    }
}

void vga_draw_char(int x, int y, char c, int scale, unsigned char color) {
    const unsigned char *glyph = get_glyph(c);
    if (!glyph)
        return;

    for (int row = 0; row < FONT_H; row++)
        for (int col = 0; col < FONT_W; col++)
            if (glyph[row] & (1 << (FONT_W - 1 - col)))
                vga_fill_rect(x + col * scale, y + row * scale, scale, scale, color);
}

void vga_draw_string(int x, int y, const char *s, int scale, unsigned char color) {
    for (; *s; s++) {
        vga_draw_char(x, y, *s, scale, color);
        x += (FONT_W + 1) * scale;   /* glyph width + 1 column of spacing */
    }
}

void vga_hello_world(void) {
    const char *msg = "HELLO WORLD";
    const int scale = 3;

    int len = 0;
    while (msg[len])
        len++;

    int text_w = len * (FONT_W + 1) * scale - scale;   /* no gap after last char */
    int text_h = FONT_H * scale;

    vga_draw_string((VGA_WIDTH - text_w) / 2, (VGA_HEIGHT - text_h) / 2,
                    msg, scale, VGA_WHITE);
}