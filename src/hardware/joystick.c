/* 


*/

#include "timer.h"
#include "../../dtekv-lib.h"
#include "../game/game.h"

volatile int* gpio_pointer = (volatile int*) 0x040000e0;
int wait_ticks = 0;
int last_pressed = 0;

void read_gpio() {

    int raw_input = ~(*gpio_pointer);

    int pressed_nav = raw_input & 0x000AA800; //Mask for the up left down right mid bits

    if(pressed_nav == 0) {
        wait_ticks++;
        last_pressed = 0;
        return;
    } else {
        if(wait_ticks >= 3) {
            if(pressed_nav == last_pressed) {
                if (pressed_nav & (1 << 11)){
                    move_up();
                }
                else if (pressed_nav & (1 << 13)){
                    move_down();
                }
                else if (pressed_nav & (1 << 15)){
                    move_left();
                }
                else if (pressed_nav & (1 << 17)){
                    move_right();
                }
                else if (pressed_nav & (1 << 19)){ //Mid press
                handle_mid();
                }
                wait_ticks = 0;
            }
        } else {
            wait_ticks = 0;
        }
        last_pressed = pressed_nav;
    } 
    

}

