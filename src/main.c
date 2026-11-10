/* main.c

   Arvid Björne & Theodor Poli

 */

#include "hardware/vga.h"

void handle_interrupt(unsigned cause) 
{}

void handle_exception(unsigned cause) 
{}


int main(void) {
    /* 1. Rensa hela skärmen med blå färg */
    vga_clear(VGA_BLUE);

    /* 2. Rita centrerat "ALHAMDULILLAH" i vitt */
    vga_show_text();

    /* 3. Fastna här så bilden ligger kvar */
    while (1) {
    }

    return 0;
}

