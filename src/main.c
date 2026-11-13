/* main.c

   Arvid Björne & Theodor Poli

 */

#include "dtekv-lib.h"
#include "hardware/vga.h"
#include "hardware/timer.h"
#include "game/game.h"


int main(void) {
    timerinit();
    vga_clear(VGA_BLUE);
    vga_show_text();

    while (1) {
    }

    return 0;
}

