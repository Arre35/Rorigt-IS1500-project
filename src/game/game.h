#ifndef GAME_H
#define GAME_H

#include "../res/sprites.h"
#include "pipe.h"

#define TICKS_PER_PHASE 8//Amount of ticks per animation phase in fluid flow.
//8 ticks means it takes 3200 ms to pass through 20 animation phases
//A straight pipe takes 20 frames to flow through
//Corner pipe is undecided

#define WAIT_START_TICKS 150 //Amount of ticks to freeze until you can start playing so it doesnt kick off immediately

#define REPLACE_PIPE_DELAY  25 //Amount of ticks until a pipe replacement is complete

//#define FLUID_FLOW_TIME 3260 //Time it takes for fluid to flow through pipe. In ms. 
// Can be changed to ajust the speed of the fluid flow. and increase the difficulty of the game.
//Easy diff: 3260 ms, ...

typedef enum {
        EXIT,
        MAIN_MENU,
        WAITING,
        IN_GAME,
        CLEANUP,
        GAME_OVER,
        GRACE_PERIOD //A short period for the player to lay his first pipes
} GameState;

typedef struct {
    int row; //x
    int col; //y
} Position;

typedef struct {
    Position pos;
    int outflow_direction;
    int flow_phase; //Which phase in the flowing animation it is in.
} Fluid;

typedef struct {
    int holes; //Number of holes in the grid
    int ticks_per_flow_phase; //Ticks it takes for fluid to flow one animation phase
    int grace_period_time; //How many seconds for the grace period before fluid starts flowing
    const Theme *theme;
} Level;

extern Fluid fluid;
extern Pipe grid[10][7];
extern Position current_square;
extern GameState game_state;
extern int point_counter; // Counter to keep track of the number of points the player scores
extern int current_level; //The current level being played

extern int flicker_counter;
extern int flicker_state;

extern int flow_counter_phase; // Counter to keep track of the number of ticks for fluid flow
extern int grace_period_counter; // The number of seconds for the grace period.
extern int grace_counter; // Counter to keep track of the number of ticks for the grace period.
extern int point_counter;

void game_tick();
void start_level();
void move_up();
void move_down();
void move_left();
void move_right();
void game_over();
void flow_to_next_square();
void wait();
void cleanup();
void fluid_spill();
void place_pipe();

void handle_mid();
void handle_RST();
void handle_SET();

#endif