#include "switch_handler.h"


Switch* switch_create(uint8_t gpio) {
  Switch* sw = new Switch;

  sw->pressed = false;
  sw->released = false;
  sw->held = false;
  sw->long_pressed = false;
  
  sw->gpio = gpio;
  sw->timer = timer_create((uint16_t)(SW_LONG_PRESS_TIME_MS / REFRESH_PERIOD_MS));
  sw->counter = counter_create(SW_DEBOUNCE_COUNTER);

  pinMode(gpio, INPUT_PULLUP);
  
  return sw;
}


void switch_update(Switch* sw) {

  bool raw_state;
  bool debounced_state;
  bool time_passed;

  raw_state = digitalRead(sw->gpio);

  // raw_state is inverted because of INPUT_PULLUP
  if (!raw_state && counter_increment(sw->counter)) { debounced_state = true;  }
  if ( raw_state && counter_decrement(sw->counter)) { debounced_state = false; }

  if (!debounced_state) {
    
    timer_reset(sw->timer);
    
    sw->pressed = false;
    sw->released = sw->held;
    sw->held = false;
    sw->long_pressed = false;
    sw->long_held = false;
    return;
  }

  sw->pressed = !sw->held;
  sw->released = false;
  sw->held = true;

  time_passed = timer_query(sw->timer);

  sw->long_pressed = time_passed && !sw->long_held;
  sw->long_held = time_passed;
}
