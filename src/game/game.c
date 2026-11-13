/*



*/

#include "game.h"
#include "pipe.h"
#include "../hardware/timer.h"

#define ROWS 10
#define COLS 7

static PipeLine pipe_line; //The pipeline for the coming pipes.
static Pipe grid[ROWS][COLS]; //Game grid where the game is played.


//Initialize game, boot to main menu
void init_game() {

}

//Updates each tick
void game_tick() {
    
}



void initialize_grid(){
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = generate_pipe(PIPE_EMPTY); // PIPE_EMPTY indicates an empty cell
        }
    }
}


//When the player clicks on start game in the menu
void start_level() {

    //Gives the current timer snapshot as a random seed for pipe.c to use
    unsigned int timer_snapshot = get_timer_snapshot();
    set_random_seed(timer_snapshot);

    //Fill the pipeline with 5 random pipes
    init_pipeline(&pipe_line);
}