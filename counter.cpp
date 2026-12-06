#include "counter.h"


Counter* counter_create(uint32_t max_value) {
  Counter* counter = new Counter;

  counter->value = 0;
  counter->max_value = max_value;
  
  return counter;
}

bool counter_increment(Counter* counter) {
  if (counter->value == counter->max_value) {
    return true;
  }

  ++counter->value;
  return false;
}

bool counter_decrement(Counter* counter) {
  if (counter->value == 0u) {
    return true;
  }

  --counter->value;
  return false;
}

void counter_set(Counter* counter, uint32_t value) {
  if (value >= counter->max_value) {
    counter->value = counter->max_value;
    return;
  }

  counter->value = value;
}

void counter_reset(Counter* counter) {
  counter->value = 0u;
}
