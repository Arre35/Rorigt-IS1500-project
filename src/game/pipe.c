/*

*/

#include "pipe.h"
#include "hardware/timer.h"

Pipe generate_pipe(Pipetype type) {
    Pipe pipe;
    pipe.type = type;
    pipe.has_fluid = 0;
    return pipe;
}

Pipe get_random_pipe() {
    //int r = random;

    static const Pipetype usable_types[] = {
        PIPE_HORIZONTAL,
        PIPE_VERTICAL,
        PIPE_CORNER_UL,
        PIPE_CORNER_UR,
        PIPE_CORNER_DL,
        PIPE_CORNER_DR,
        PIPE_CROSSING
    };


    

}