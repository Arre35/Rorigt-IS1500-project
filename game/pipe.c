/*

*/

#include "pipe.h"
#include <stdlib.h>

Pipe generate_pipe(Pipetype type) {
    Pipe pipe;
    pipe.type = type;
    pipe.has_fluid = 0;
    return pipe;
}

Pipe get_random_pipe() {
    int r = rand();
    
}