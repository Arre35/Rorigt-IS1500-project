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

    vga_draw_main_menu();
    flicker_counter = 0;
    flicker_state = 0;
    current_level = 1; // Start with the first level
    game_state = MAIN_MENU; // Start in the main menu state

    return 0;
}

