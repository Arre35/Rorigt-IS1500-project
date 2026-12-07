/*
    Authors: Arvid Björne, Theodor Poli
    Arvid worked on random seeding, pipe generation
    Theodor worked on flow logic, sides & directions
*/

#include "pipe.h"
#include "hardware/timer.h"
#include "../../dtekv-lib.h"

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

unsigned int get_random_int() {
    //Randomizing technique called XOR-shift. Each shift, random_int becomes a new number and there is no repetition
    //until it has cycled between all possbile integers. Since the starting seed is "random", this generates pseudorandom numbers.
    random_int ^= random_int << 13;
    random_int ^= random_int >> 17;
    random_int ^= random_int << 5;

    return random_int;
}

//Return how many phases/frames of a filling animation there is for each pipe
int get_anim_phases(int pipetype) {

    switch(pipetype) {
        case PIPE_CORNER_UL:
            return ANIM_PHASES_CORNER;
            break;
        case PIPE_CORNER_UR:
            return ANIM_PHASES_CORNER;
            break;
        case PIPE_CORNER_DL:
            return ANIM_PHASES_CORNER;
            break;
        case PIPE_CORNER_DR:
            return ANIM_PHASES_CORNER;
            break;
//OPENING only has one bit on which here represents a starting pipe and its only outflow direction    
        case OPENING_UP:
            return ANIM_PHASES_START_POINT;
            break; 
        case OPENING_RIGHT:
            return ANIM_PHASES_START_POINT;
            break; 
        case OPENING_DOWN:
            return ANIM_PHASES_START_POINT;
            break; 
        case OPENING_LEFT:
            return ANIM_PHASES_START_POINT;
            break; 
        default:
            return ANIM_PHASES_STRAIGHT;
    }
}

Pipe generate_pipe(Pipetype type) {
    Pipe pipe;
    pipe.type = type;
    pipe.has_fluid = 0;
    pipe.anim_phases = get_anim_phases(type);
    pipe.replace_ticks = 0;
    pipe.new_pipe = PIPE_NONE;
    return pipe;
}

Pipe get_random_pipe() {

    Pipetype random_pipe_type = usable_types[get_random_int() % 7]; //There are 7 different usable pipe types

    Pipe random_pipe = generate_pipe(random_pipe_type);
    
    return random_pipe;
}

int get_outflow_side(Pipe pipe, int inflow_side) {
    int outflow_side;

    if(pipe.type == PIPE_CROSSING) {
        outflow_side = get_opposite_dir(inflow_side);
    } else {
        outflow_side = pipe.type & (~inflow_side);
    }
    return outflow_side;
}

int get_opposite_dir(int direction) {
    int opposite_direction;

    //Down or left
    if(direction > 2) {
        opposite_direction  = (direction >> 2);
    //Up or right
    } else {
        opposite_direction = (direction << 2);
    }

    return opposite_direction;
}

int can_flow_to(Pipe pipe, int inflow_direction) {

    print("Can flow to check:\n");
    print("Pipe type: ");
    print_dec(pipe.type);
    print("\n");
    print("Inflow direction: ");
    print_dec(inflow_direction);
    print("\n");
    if(pipe.type == PIPE_CROSSING) {
        print("yes\n");
        return 1;

    }
    if((pipe.type & inflow_direction) == PIPE_NONE){
        print("no\n");
        return 0;
    }
    print("yes\n");
    return 1;
}

//Below is adapted boilerplate code for a Queue datatype, borrowed from: https://www.geeksforgeeks.org/c/queue-in-c/

void init_pipeline(PipeLine *q)
{
    q->front = 0;
    for(int i = 0; i < 5; i++) {
        q->items[i] = get_random_pipe();
    }
   
}


// Function to remove an element from the queue and return that element (Dequeue
// operation)
Pipe get_next_pipe(PipeLine *q)
{
    Pipe current = q->items[q->front];
    q->items[q->front] = get_random_pipe();
    q->front = (q->front + 1) % 5; 

    return current;
}
