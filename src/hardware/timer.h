#ifndef TIMER_H
#define TIMER_H


extern void enable_interrupt();
void timerinit(void);
unsigned int get_timer_snapshot(void);

extern int flow_period; // Can be changed to adjust the speed of the fluid flow. and increase the difficulty of the game. 1 = 20ms, 2 = 40ms, 3 = 60ms, etc.
extern int flow_counter; // Counter to keep track of the number of ticks for fluid flow
extern int grace_period_counter; // The number of seconds for the grace period.


#endif