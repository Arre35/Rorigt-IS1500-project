/* 


*/

#include "timer.h"
#include "dtekv-lib.h"
#include "../game/game.h"



volatile int* timer_pointer = (volatile int*) 0x04000020;
int flow_period = 1; // Can be changed to ajust the speed of the fluid flow. and increase the difficulty of the game. 1 = 20ms, 2 = 40ms, 3 = 60ms, etc.
int flow_counter = 0; // Counter to keep track of the number of ticks for fluid flow
int grace_period_counter = 5; // The number of seconds for the grace period.
int timeout_counter = 0;

/* Below is the function that will be called when an interrupt is triggered. */
void handle_interrupt(unsigned cause) {

  // 1 second
  if(timeout_counter > 49){
    print("1 second has passed\n");
    if (game_state == GRACE_PERIOD) {
        grace_period_counter--;
        if (grace_period_counter <= 0) {
            game_state = IN_GAME; // Transition to IN_GAME state after grace period
        }
    }
    timeout_counter = 0;
  }

  //1 flow_period
  if(flow_counter > 49*flow_period) {
    print("1 flow period has passed\n");
    if game_state == IN_GAME {
        flow_to_next_square(); //Call the function to flow the fluid to the next square
    }
  
    flow_counter = 0;
  }

  timeout_counter++;
  flow_counter++;
  *timer_pointer = *timer_pointer & 0xfffffff0;

  game_tick(); //Call the game_tick function to update the game every 20ms
  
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






