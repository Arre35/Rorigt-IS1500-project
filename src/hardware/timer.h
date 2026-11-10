#ifndef TIMER_H
#define TIMER_H


extern void enable_interrupt();
void timerinit(void);
unsigned timer_snapshot(void);

#endif