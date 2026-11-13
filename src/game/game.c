/*



*/

#include "dtekv-lib.h"
#include "game.h"
#include "pipe.h"
#include "../hardware/timer.h"

#define ROWS 10
#define COLS 7

static PipeLine pipe_line; //The pipeline for the coming pipes.
static Pipe grid[ROWS][COLS]; //Game grid where the game is played.
static Fluid fluid;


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

void generate_start_point() {
    int x = (get_random_int() % (ROWS - 2)) + 1;
    int y = (get_random_int() % (COLS -2)) + 1;
    int outflow_direction = 1 << (get_random_int() % 4);
    fluid.x = x;
    fluid.y = y;
    fluid.outflow_direction = outflow_direction;
    grid[x][y] = generate_pipe(outflow_direction);
    grid[x][y].has_fluid = 1;
    //Graphically place the starting point
}


//When the player clicks on start game in the menu
void start_level() {

    //Gives the current timer snapshot as a random seed for pipe.c to use
    unsigned int timer_snapshot = get_timer_snapshot();
    set_random_seed(timer_snapshot);

    //Fill the pipeline with 5 random pipes
    init_pipeline(&pipe_line);

    generate_start_point();
}