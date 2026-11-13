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
            grid[i][j] = generate_pipe(PIPE_NONE); // PIPE_NONE indicates an empty cell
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


static char pipe_to_char(Pipetype type) {
    switch (type) {
        case PIPE_NONE:       return '.';
        case PIPE_HORIZONTAL: return '-';
        case PIPE_VERTICAL:   return '|';
        case PIPE_CORNER_UL:  return 'J';   /* connects up + left    */
        case PIPE_CORNER_UR:  return 'L';   /* connects up + right   */
        case PIPE_CORNER_DL:  return '7';   /* connects down + left  */
        case PIPE_CORNER_DR:  return 'F';   /* connects down + right */
        case PIPE_CROSSING:   return '+';
        default:              return '?';   /* unknown value: something is wrong */
    }
}

void print_grid(void) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printc(pipe_to_char(grid[i][j].type));
            printc(' ');
        }
        printc('\n');
    }
    printc('\n');                           /* blank line between printouts */
}


//When the player clicks on start game in the menu
void start_level() {

    //Gives the current timer snapshot as a random seed for pipe.c to use
    unsigned int timer_snapshot = get_timer_snapshot();
    set_random_seed(timer_snapshot);
    print_dec(timer_snapshot);
    //Fill the pipeline with 5 random pipes
    init_pipeline(&pipe_line);

    generate_start_point();
    print_grid();
}