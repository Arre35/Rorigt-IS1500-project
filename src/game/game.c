/*



*/

#include "game.h"
#include "pipe.h"
#include "../hardware/timer.h"

//Initialize game, boot to main menu
void init_game() {

}

//Updates each tick
void game_tick() {
    
}

//When the player clicks on start game in the menu
void start_level() {

    //Gives the current timer snapshot as a random seed for pipe.c to use
    unsigned int timer_snapshot = get_timer_snapshot();
    set_random_seed(timer_snapshot);
}