#ifndef PIPE_H
#define PIPE_H

//Bitmask for which pipe ends are open, 1 for open
#define OPENING_UP      0b0001
#define OPENING_RIGHT   0b0010
#define OPENING_DOWN    0b0100
#define OPENING_LEFT    0b1000

#define ANIM_PHASES_CORNER        14; //Example for now
#define ANIM_PHASES_STRAIGHT      20;
#define ANIM_PHASES_START_POINT   10; //Example for now


typedef enum {
   PIPE_NONE = 0, 
   PIPE_HORIZONTAL = 0xa,
   PIPE_VERTICAL = 0x5,
   PIPE_CORNER_UL = 0x9,
   PIPE_CORNER_UR = 0x3,
   PIPE_CORNER_DL = 0xc,
   PIPE_CORNER_DR = 0x6,
   PIPE_CROSSING = 0xf
    //Should have only the value of its outflow direction

} Pipetype;

typedef struct {
    Pipetype type;
    int has_fluid;
    int anim_phases; //How many phases/frames in filling animation
    int replace_ticks; //If in a replace animation, how many ticks are left. If not this is = 0
    Pipetype new_pipe; //If in a replace animation, this is the new/next pipe
} Pipe;

//Queue for incoming pipes
typedef struct {
    Pipe items[5];
    int front;
} PipeLine;


void set_random_seed(unsigned int seed);
Pipe generate_pipe(Pipetype type);
Pipe get_random_pipe();
int get_outflow_side(Pipe pipe, int inflow_side);
int get_opposite_dir(int direction);
void init_pipeline(PipeLine *q);
Pipe get_next_pipe(PipeLine *q);
unsigned int get_random_int();
int can_flow_to(Pipe pipe, int inflow_direction);
int get_anim_phases(int pipetype);


#endif