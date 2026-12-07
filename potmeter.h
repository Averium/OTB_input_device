#ifndef POTMETER_H
#define POTMETER_H


#include "Arduino.h"


typedef struct {
  uint8_t gpio;

  uint16_t value;
  
  uint16_t low_limit;
  uint16_t high_limit;
} Potmeter;


Potmeter* potmeter_create(uint8_t pin_number, uint16_t initial_low_limit, uint16_t initial_high_limit);
void potmeter_update(Potmeter* potmeter);


#endif
