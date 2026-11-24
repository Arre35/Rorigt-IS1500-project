#ifndef GAME_H
#define GAME_H

typedef enum {
        MAIN_MENU,
        IN_GAME,
        GAME_OVER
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

void init_game();
void game_tick();
void start_level();
void move_up();
void move_down();
void move_left();
void move_right();

#endif