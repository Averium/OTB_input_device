#ifndef SWITCH_HANDLER_H
#define SWITCH_HANDLER_H


#include <Arduino.h>

#include "constant.h"
#include "timer.h"
#include "counter.h"


typedef struct {
  bool pressed;
  bool released;
  bool held;
  bool long_pressed;
  bool long_held;

  uint8_t gpio;
  
  Tmr* timer;
  Counter* counter;
  
} Switch;


Switch* switch_create(uint8_t gpio); // creates a new switch
void switch_update(Switch* sw);      // call once per switch in <loop>


#endif
