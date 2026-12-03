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
    
    print_hex32(~(*gpio_pointer) & 0x000AA800);
    print("\n");
    for (volatile int i = 0; i < 300000; i++) { }   /* slow the printing down */


    



    return 0;
}

