/* main.c

   Arvid Björne & Theodor Poli

 */

#include "dtekv-lib.h"
#include "hardware/displays.h"
#include "hardware/timer.h"
#include "hardware/vga.h"
#include "game/game.h"
#include "performance.h"



int main(void) {
    //Start timer in background, will regulate game ticks
    timerinit();
    clear_displays();
    current_level = 1; // Start with the first level

    reset_perf_regs();

    vga_draw_main_menu();

    PerformanceData data = read_perf_regs();
    print_performance_data(&data);

    game_state = MAIN_MENU; // Start in the main menu state

    return 0;
}

