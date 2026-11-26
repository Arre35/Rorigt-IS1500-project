/* joystick.h */
typedef enum { 
    JOY_NONE, 
    JOY_UP, 
    JOY_DOWN, 
    JOY_LEFT, 
    JOY_RIGHT, 
    JOY_PRESS 
} JoyInput;

JoyInput joystick_read(void); // reads the hardware, nothing else