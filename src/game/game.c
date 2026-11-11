/*



*/

#include "game.h"
#include "pipe.h"
#include "../hardware/timer.h"

void start_level() {

    //Gives the current timer snapshot as a random seed for pipe.c to use
    unsigned int timer_snapshot = get_timer_snapshot();
    set_random_seed(timer_snapshot);
}