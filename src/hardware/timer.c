/* 


*/

#include "timer.h"
#include "dtekv-lib.h"
#include "../game/game.h"



volatile int* timer_pointer = (volatile int*) 0x04000020;
int timeout_counter = 0;

/* Below is the function that will be called when an interrupt is triggered. */
void handle_interrupt(unsigned cause) {

    //1 second
  if(timeout_counter > 49) {
    print("1 second has passed\n");

    timeout_counter = 0;
  }

  timeout_counter++;

  *timer_pointer = *timer_pointer & 0xfffffff0;

  game_tick();
  
}

/* code for initializing interrupts. */
void timerinit(void) {  
  //20 ms interval and 30MHz gives us 600000 cycles
  //600000 in hex: 0x927C0

  //periodl register
  *(timer_pointer + 2) = 0x27C0;

  //periodh register
  *(timer_pointer + 3) = 0x9;

  //control register, set to start and cont and ito
  *(timer_pointer + 1) = 0x7;

  enable_interrupt();

}

//Used to get a random seed when the game starts
unsigned int  get_timer_snapshot(void) {
    *(timer_pointer + 4) = 0;    
    unsigned int lo = *(timer_pointer + 4) & 0xFFFF;    
    unsigned int hi = *(timer_pointer + 5) & 0xFFFF;    
    return (hi << 16) | lo;
}






