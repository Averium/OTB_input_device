#ifndef COUNTER_H
#define COUNTER_H


#include <Arduino.h>


typedef struct {
  uint32_t max_value;
  uint32_t value;  
} Counter;


Counter* counter_create(uint32_t max_value);

inline bool counter_finished(Counter* counter) { return counter->value == counter->max_value; }
inline bool counter_empty   (Counter* counter) { return counter->value == 0u;                 }

bool counter_increment (Counter* counter);
bool counter_decrement (Counter* counter);
bool counter_finished  (Counter* counter);
void counter_set       (Counter* counter, uint32_t value);
void counter_reset     (Counter* counter);


#endif
