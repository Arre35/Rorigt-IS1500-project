/*

*/


void set_displays(int display_number, int value) {

  if(display_number < 0 || display_number > 5) {
    return;
  }

  int display_adress = (display_number * 0x10) + 0x04000050;

  volatile int *display_pointer = (volatile int*) display_adress;

  switch (value){
    case (0):
      *display_pointer = 0x40;
      break;
    case (1):
      *display_pointer = 0x79;
      break;
    case (2):
      *display_pointer = 0x24;
      break;
    case (3):
      *display_pointer = 0x30;
      break;
    case (4):
      *display_pointer = 0x19;
      break;
    case (5):
      *display_pointer = 0x12;
      break;
    case (6):
      *display_pointer = 0x02;
      break;
    case (7):
      *display_pointer = 0x78;
      break;
    case (8):
      *display_pointer = 0x00;
      break;
    case (9):
      *display_pointer = 0x10;
      break;
    default:
      *display_pointer = 0xff;
      break;
  }

}