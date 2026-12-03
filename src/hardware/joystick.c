/* 


*/

#include "timer.h"
#include "dtekv-lib.h"
#include "../game/game.h"

volatile int* gpio_pointer = (volatile int*) 0x040000e0;

void read_gpio() {
    if (*gpio_pointer & (1 << 11)){
        move_up();
    }
    if (*gpio_pointer & (1 << 13)){
        move_down();
    }
    if (*gpio_pointer & (1 << 15)){
        move_left();
    }
    if (*gpio_pointer & (1 << 17)){
        move_right();
    }
    if (*gpio_pointer & (1 << 19)){ //Mid press
        handle_mid();
    }
    if (*gpio_pointer & (1 << 21)){ //Set button
        
    }
    if (*gpio_pointer & (1 << 23)){ //RST button
        
    }
}

