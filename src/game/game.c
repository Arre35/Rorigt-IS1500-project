/*



*/

#include "game.h"
#include "pipe.h"
#include "../hardware/timer.h"

#define ROWS 10
#define COLS 7
£define LINE 5

Pipe grid[ROWS][COLS]; //Game grid where the game is played.
Pipe pipe_line[LINE]; //The line of pipes that the player can place on the grid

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
}