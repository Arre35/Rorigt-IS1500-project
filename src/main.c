/* main.c

   Arvid Björne & Theodor Poli

 */

#include "hardware/vga.h"

void handle_interrupt(unsigned cause) 
{}



int main() {
// 1. Rensa och fyll hela skärmen med vit färg
    vga_clear_screen(COLOR_WHITE);

    // 2. Fastna i en evighetsloop så skärmen förblir vit
    while (1) {
    }

    return 0;

}


