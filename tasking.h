#ifndef TASKING_H
#define TASKING_H


#include <TimerOne.h>

#include "constant.h"


static volatile bool tasking_main_interupt = false;


inline void tasking_main_isr(void) { tasking_main_interupt = true; }


inline void tasking_init(void) { 
  
  Timer1.initialize(REFRESH_PERIOD_US);
  Timer1.attachInterrupt(tasking_main_isr); 
   
}


inline bool tasking_main(void) {
  
  if (tasking_main_interupt) {
    tasking_main_interupt = false;
    return true;
  }

  return false;
}

#endif
