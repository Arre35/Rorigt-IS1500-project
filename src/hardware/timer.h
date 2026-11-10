#ifndef TIMER_H
#define TIMER_H


extern void enable_interrupt();
extern void display_string(char*);
extern void time2string(char*,int);
extern void tick(int*);
extern void delay(int);

#endif