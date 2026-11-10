/* 


*/

#include "timer.h"
#include "dtekv-lib.h"




volatile int* timer_pointer = (volatile int*) 0x04000020;
int timeout_counter = 0;

/* Below is the function that will be called when an interrupt is triggered. */
void handle_interrupt(unsigned cause) {

    //1 second
  if(timeout_counter > 9) {
    print("1 second has passed\n");

    timeout_counter = 0;
  }

  timeout_counter++;

  *timer_pointer = *timer_pointer & 0xfffffff0;
  
  
}

/* Add your code here for initializing interrupts. */
void timerinit(void) {  
  //100 ms interval and 30MHz gives us 3000000 cycles
  //3000000 in hex: 0x2DC6C0

  //periodl register
  *(timer_pointer + 2) = 0xC6C0;

  //periodh register
  *(timer_pointer + 3) = 0x2D;

  //control register, set to start and cont and ito
  *(timer_pointer + 1) = 0x7;

  enable_interrupt();

}

/* Returns the timer's current counter value (0 .. 2999999). */
unsigned timer_snapshot(void) {
    *(timer_pointer + 4) = 0;                       /* any write to snapl freezes a copy of the counter */
    unsigned lo = *(timer_pointer + 4) & 0xFFFF;    /* snapl */
    unsigned hi = *(timer_pointer + 5) & 0xFFFF;    /* snaph */
    return (hi << 16) | lo;
}






