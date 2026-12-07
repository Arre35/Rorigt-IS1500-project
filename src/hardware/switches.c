/*
    Same code as the our labs
*/

volatile int *switch_pointer = (volatile int*) 0x04000010;

int get_switch_value() {
    return *switch_pointer & 0x7; //Masks out the first 3 bits since we have only 5 levels
}