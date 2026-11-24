/* main.c

   Arvid Björne & Theodor Poli

 */

#include "dtekv-lib.h"
#include "hardware/vga.h"
#include "hardware/timer.h"
#include "res/sprites.h"
#include "game/game.h"



int main(void) {
    //Start timer in background, will regulate game ticks
    timerinit();

    vga_fill_screen(0x01);

    vga_draw_main_menu();

    
    start_level();




    while (1) {
    }

    return 0;
}

