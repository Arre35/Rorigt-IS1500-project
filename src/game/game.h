#ifndef GAME_H
#define GAME_H

typedef enum {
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
} Fluid;

extern Fluid fluid;
extern Position position;
extern GameState game_state;

void game_tick();
void start_level();
void move_up();
void move_down();
void move_left();
void move_right();
void flow_to_next_square();

#endif