#ifndef GAME_H
#define GAME_H

typedef enum {
        MAIN_MENU,
        IN_GAME,
        GAME_OVER
} GameState;

typedef struct {
    int x;
    int y;
    int outflow_direction;
} Fluid;

void init_game();
void game_tick();
void start_level();



#endif