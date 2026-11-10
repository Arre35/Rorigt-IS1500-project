/* main.c

   Arvid Björne & Theodor Poli

 */

#include "hardware/vga.h"

void handle_interrupt(unsigned cause) 
{}

void handle_exception(unsigned cause) 
{}


int main() {
// 1. Rensa och fyll hela skärmen med vit färg
    vga_clear();
    // 2. Fastna i en evighetsloop så skärmen förblir vit
    while (1) {
        vga_clear();
        vga_hello_world();
    }

}

