/* main.c

   Arvid Björne & Theodor Poli

 */

#include "dtekv-lib.h"
#include "hardware/vga.h"
#include "hardware/timer.h"
#include "res/sprites.h"



int main(void) {
    //Start timer in background, will regulate game ticks
    timerinit();

    vga_fill_screen(0x01);

    for(int j = 0; j < 7; j++) {
        for(int i = 0; i < 10; i++) {
            vga_draw_sprite(i*20 + 10, j*20 + 10, 20, 20, sprite_empty_square.pixels_arr);
        }
    }


    while (1) {
    }

    return 0;
}

