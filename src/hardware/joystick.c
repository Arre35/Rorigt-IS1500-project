/* 


*/

#include "timer.h"
#include "../../dtekv-lib.h"
#include "../game/game.h"

volatile int* gpio_pointer = (volatile int*) 0x040000e0;
int wait_ticks = 0;
int last_pressed = 0;
int last_pressed_other = 0;

static void read_nav() { //Reads the navigation buttons
    int raw_input = ~(*gpio_pointer);

    int pressed_nav = raw_input & 0x000AA800; //Mask for the up left down right mid bits

    if(pressed_nav == 0) {
        wait_ticks++;
        last_pressed = 0;
        return;
    } else {
        print_hex32(pressed_nav); print("\n");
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

static void read_other() { //Reads the SET and RST button
    int raw_input = ~(*gpio_pointer);

    int pressed_other = raw_input & 0x00A00000; //Mask for the SET RST bits

    static int hold_ticks = 0;

    if(pressed_other == 0) {
        last_pressed_other = 0; //Resets this when none of the buttons are pressed
        hold_ticks = 0;
        return;
    } else {
        if(pressed_other == last_pressed_other) {
            hold_ticks++;
            if ((pressed_other & (1 << 23)) && hold_ticks > 10){ // RST
                    handle_RST();
                    last_pressed_other = pressed_other | 1; //"Locks" until button is released so it doesnt spam function calls
                }
                else if ((pressed_other & (1 << 21) && hold_ticks > 5)){ //SET
                    handle_SET();
                    last_pressed_other = pressed_other | 1; //"Locks" until button is released so it doesnt spam function calls
                }
        
        } else if ((last_pressed_other & 1) == 0) {
            last_pressed_other = pressed_other;
            hold_ticks = 1;
        } 
    }
}

void read_gpio() {
    read_nav();
    read_other();
}

