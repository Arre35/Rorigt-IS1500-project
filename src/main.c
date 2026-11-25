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

    while (1) {

        start_level();
        while(game_state) { //Playing the game, game_state is true
            //Game logic is handled in the timer interrupt handler, which calls game_tick() every tick
            game_tick();
        }
    }

    return 0;
}

