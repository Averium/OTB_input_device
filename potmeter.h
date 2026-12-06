#ifndef POTMETER_H
#define POTMETER_H


#include "Arduino.h"


typedef struct {
  uint8_t gpio;
  uint32_t value;
  
  uint32_t hi;
  uint32_t lo;
} Potmeter;


Potmeter* potmeter_create(uint8_t pin_number, uint32_t lo, uint32_t hi);
void potmeter_update(Potmeter* potmeter);


#endif
