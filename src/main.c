/* main.c

   Arvid Björne & Theodor Poli

 */

#include "hardware/vga.h"

void handle_interrupt(unsigned cause) 
{}

void handle_exception(unsigned cause) 
{}


int main(void) {
    vga_clear(VGA_BLUE);


    vga_show_text();


    while (1) {
    }

    return 0;
}

