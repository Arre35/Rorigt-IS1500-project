#ifndef GAME_H
#define GAME_H

#define FLUID_FLOW_TIME 3260 //Time it takes for fluid to flow through pipe. In ms. 
// Can be changed to ajust the speed of the fluid flow. and increase the difficulty of the game.
//Easy diff: 3260 ms, ...

typedef enum {
        EXIT,
        MAIN_MENU,
        IN_GAME,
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
    int flow_phase; //From 0-19
} Fluid;

typedef struct {
    int holes; //Number of holes in the grid
    int flow_period; //Time it takes for fluid to flow through pipe. In ms
} Level;

extern Fluid fluid;
extern Position position;
extern GameState game_state;
extern int point_counter; // Counter to keep track of the number of points the player scores
extern int current_level; //The current level being played

extern int flow_period; // Can be changed to adjust the speed of the fluid flow. and increase the difficulty of the game. 1 = 20ms, 2 = 40ms, 3 = 60ms, etc.
extern int flow_counter; // Counter to keep track of the number of ticks for fluid flow
extern int grace_period_counter; // The number of seconds for the grace period.
extern int grace_counter; // Counter to keep track of the number of ticks for the grace period.

void game_tick();
void start_level();
void move_up();
void move_down();
void move_left();
void move_right();
void flow_to_next_square();

#endif