/* vga.c
   Arvid Björne & Theodor Poli
*/

#include "vga.h"

static volatile unsigned char *const framebuffer =
    (volatile unsigned char *) VGA_FRAMEBUFFER_ADDR;

void vga_clear(unsigned char color) {
    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        framebuffer[i] = color;
    }
}

void vga_set_pixel(int x, int y, unsigned char color) {
    if (x < 0 || x >= VGA_WIDTH || y < 0 || y >= VGA_HEIGHT)
        return;
    framebuffer[y * VGA_WIDTH + x] = color;
}

unsigned char vga_get_pixel(int x, int y) {
    if (x < 0 || x >= VGA_WIDTH || y < 0 || y >= VGA_HEIGHT)
        return VGA_BLACK;
    return framebuffer[y * VGA_WIDTH + x];
}

void vga_fill_rect(int x, int y, int w, int h, unsigned char color) {
    for (int j = y; j < y + h; j++) {
        if (j < 0 || j >= VGA_HEIGHT) continue;
        for (int i = x; i < x + w; i++) {
            if (i < 0 || i >= VGA_WIDTH) continue;
            framebuffer[j * VGA_WIDTH + i] = color;
        }
    }
}

#define FONT_W 5
#define FONT_H 7

static const unsigned char glyph_A[FONT_H] = {0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11};
static const unsigned char glyph_L[FONT_H] = {0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1F};
static const unsigned char glyph_H[FONT_H] = {0x11, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11};
static const unsigned char glyph_M[FONT_H] = {0x11, 0x1B, 0x15, 0x11, 0x11, 0x11, 0x11};
static const unsigned char glyph_D[FONT_H] = {0x1E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x1E};
static const unsigned char glyph_U[FONT_H] = {0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E};
static const unsigned char glyph_I[FONT_H] = {0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x1F};


static const unsigned char *get_glyph(char c) {
    switch (c) {
        case 'A': return glyph_A;
        case 'L': return glyph_L;
        case 'H': return glyph_H;
        case 'M': return glyph_M;
        case 'D': return glyph_D;
        case 'U': return glyph_U;
        case 'I': return glyph_I;
        default:  return 0;
    }
}

void vga_draw_char(int x, int y, char c, int scale, unsigned char color) {
    const unsigned char *glyph = get_glyph(c);
    if (!glyph)
        return;

    for (int row = 0; row < FONT_H; row++) {
        for (int col = 0; col < FONT_W; col++) {
            if (glyph[row] & (1 << (FONT_W - 1 - col))) {
                vga_fill_rect(x + col * scale, y + row * scale, scale, scale, color);
            }
        }
    }
}

void vga_draw_string(int x, int y, const char *s, int scale, unsigned char color) {
    for (; *s; s++) {
        vga_draw_char(x, y, *s, scale, color);
        x += (FONT_W + 1) * scale;
    }
}

void vga_show_text(void) {
    const char *msg = "ALU";
    const int scale = 3;

    int len = 0;
    while (msg[len])
        len++;

    int text_w = len * (FONT_W + 1) * scale - scale;
    int text_h = FONT_H * scale;

    vga_draw_string((VGA_WIDTH - text_w) / 2, (VGA_HEIGHT - text_h) / 2,
                    msg, scale, VGA_WHITE);
}