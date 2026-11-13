/* main.c

   Arvid Björne & Theodor Poli

 */

#include "dtekv-lib.h"
#include "hardware/vga.h"
#include "hardware/timer.h"
#include "game/game.h"

int exitGame = 0;

int main(void) {
    timerinit();

    vga_clear(VGA_BLUE);
    vga_show_text();

    start_level();


    while(!exitGame) {
        game_tick();
    }


    return 0;
}

