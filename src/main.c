/* main.c

   Arvid Björne & Theodor Poli
    Both have wrote code here
 */

#include "dtekv-lib.h"
#include "hardware/displays.h"
#include "hardware/timer.h"
#include "hardware/vga.h"
#include "game/game.h"



int main(void) {
    //Start timer in background, will regulate game ticks
    timerinit();
    clear_displays();
    vga_draw_main_menu();
    current_level = 1; // Start with the first level
    game_state = MAIN_MENU; // Start in the main menu state

    return 0;
}

