#include "potmeter.h"
#include "constant.h"

#include "Arduino.h"


static void potmeter_calibrate_limits(Potmeter* potmeter, uint16_t raw_value) {
  
  if      (raw_value < potmeter->low_limit ) { potmeter->low_limit = raw_value;  }
  else if (raw_value > potmeter->high_limit) { potmeter->high_limit = raw_value; }
  
}


Potmeter* potmeter_create(uint8_t gpio, uint16_t initial_low_limit, uint16_t initial_high_limit) {

  Potmeter* potmeter = new Potmeter;

  potmeter->gpio = gpio;
  potmeter->low_limit = initial_low_limit;
  potmeter->high_limit = initial_high_limit;

  pinMode(gpio, INPUT);

  return potmeter;
}


void potmeter_update(Potmeter* potmeter) {

  uint16_t raw_value;
  uint16_t mapped_value;

  raw_value = analogRead(potmeter->gpio);
  potmeter_calibrate_limits(potmeter, raw_value);

  mapped_value = map(raw_value, potmeter->low_limit, potmeter->high_limit, ANALOG_MIN, ANALOG_MAX);
  potmeter->value = mapped_value;
}
