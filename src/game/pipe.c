/*

*/

#include "pipe.h"
#include "hardware/timer.h"

static unsigned int random_int;

static const Pipetype usable_types[] = {
    PIPE_HORIZONTAL,
    PIPE_VERTICAL,
    PIPE_CORNER_UL,
    PIPE_CORNER_UR,
    PIPE_CORNER_DL,
    PIPE_CORNER_DR,
    PIPE_CROSSING
};

//Set our random_int variable to the first seed provided by the timer
void set_random_seed(unsigned int seed) {
    if(seed == 0) {
        random_int = 123345595;
        return;
    }
    random_int = seed;
}

Pipe generate_pipe(Pipetype type) {
    Pipe pipe;
    pipe.type = type;
    pipe.has_fluid = 0;
    return pipe;
}

Pipe get_random_pipe() {

    //Randomizing technique called XOR-shift. Each shift, random_int becomes a new number and there is no repetition
    //until it has cycled between all possbile integers. Since the starting seed is "random", this generates pseudorandom numbers.
    random_int ^= random_int << 13;
    random_int ^= random_int >> 17;
    random_int ^= random_int << 5;

    Pipetype random_pipe_type = usable_types[random_int % 7]; //There are 7 different usable pipe types

    Pipe random_pipe = generate_pipe(random_pipe_type);
    
    return random_pipe;
}

int get_outflow_side(Pipe pipe, int inflow_side) {
    return 0;
}

int get_opposite_dir(int direction) {
    int opposite_direction;

    switch(direction) {
        case OPENING_UP: opposite_direction = OPENING_DOWN;
        case OPENING_DOWN: opposite_direction = OPENING_UP;
        case OPENING_LEFT: opposite_direction = OPENING_RIGHT;
        case OPENING_RIGHT: opposite_direction = OPENING_LEFT;
    }

    return opposite_direction;
}