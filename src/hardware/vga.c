/* vga.c

   Arvid Björne & Theodor Poli

 */

 #include "vga.h"


void vga_clear_screen(uint16_t color) {
    // Slå ihop två 16-bitars pixlar till ett 32-bitars ord
    // Exempel: 0xFFFF blir 0xFFFFFFFF
    uint32_t double_pixel = ((uint32_t)color << 16) | color;

    // Peka direkt mot VGA-minnet
    volatile uint32_t *vga_mem = (volatile uint32_t *)VGA_PIXEL_BUF;

    // 320 * 240 = 76 800 pixlar -> 38 400 st 32-bitars ord
    uint32_t total_words = (VGA_WIDTH * VGA_HEIGHT) / 2;

    for (uint32_t i = 0; i < total_words; i++) {
        vga_mem[i] = double_pixel;
    }
}

void vga_draw_pixel(int x, int y, uint16_t color) {
    if (x < 0 || x >= VGA_WIDTH || y < 0 || y >= VGA_HEIGHT) {
        return; // Rita inte utanför skärmens gränser
    }

    // Adressera som 16-bitars halfwords
    volatile uint16_t *vga_mem = (volatile uint16_t *)VGA_PIXEL_BUF;
    vga_mem[y * VGA_WIDTH + x] = color;
}