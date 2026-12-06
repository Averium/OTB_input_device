#include "potmeter.h"
#include "constant.h"

#include "Arduino.h"


Potmeter* potmeter_create(uint8_t gpio, uint32_t lo, uint32_t hi) {

  Potmeter* potmeter = new Potmeter;

  potmeter->gpio = gpio;
  potmeter->hi = hi;
  potmeter->lo = lo;

  pinMode(gpio, INPUT);

  return potmeter;
}


void potmeter_update(Potmeter* potmeter) {

  uint32_t raw_value;
  uint32_t limited_value;
  uint32_t mapped_value;

  raw_value = analogRead(potmeter->gpio);

  if      (raw_value < potmeter->lo) { limited_value = potmeter->lo; }
  else if (raw_value > potmeter->hi) { limited_value = potmeter->hi; }
  else                               { limited_value = raw_value;    }

  mapped_value = map(limited_value, potmeter->lo, potmeter->hi, ANALOG_MIN, ANALOG_MAX);

  potmeter->value = mapped_value;
}
