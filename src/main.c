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
    game_state = MAIN_MENU; // Start in the main menu state
    vga_draw_main_menu();

    current_level = 1; // Start with the first level

    start_level();




    return 0;
}

