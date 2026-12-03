/* 


*/

#include "timer.h"
#include "../../dtekv-lib.h"
#include "../game/game.h"

volatile int* gpio_pointer = (volatile int*) 0x040000e0;
int wait_ticks = 0;
int last_pressed = 0;

void read_gpio() {

    int pressed = (~(*gpio_pointer)) & 0x00AAA800;

    if(pressed == 0) {
        wait_ticks++;
        last_pressed = 0;
        return;
    }

    if(wait_ticks >= 3) {
        if(pressed == last_pressed) {
            if (pressed & (1 << 11)){
                move_up();
            }
            else if (pressed & (1 << 13)){
                move_down();
            }
            else if (pressed & (1 << 15)){
                move_left();
            }
            else if (pressed & (1 << 17)){
                move_right();
            }
            else if (pressed & (1 << 19)){ //Mid press
            handle_mid();
            }
            else if (pressed & (1 << 21)){ //Set button
                
            }
            else if (pressed & (1 << 23)){ //RST button
                
            }
            wait_ticks = 0;
        }
    
    } else {
        wait_ticks = 0;
    }
    last_pressed = pressed;

}

