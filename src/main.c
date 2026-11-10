/* main.c

   Arvid Björne & Theodor Poli

 */

#include "dtekv-lib.h"
#include "hardware/vga.h"




int main(void) {
    vga_clear(VGA_BLUE);


    vga_show_text();

    while (1) {
    }

    return 0;
}

