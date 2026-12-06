#ifndef TIMER_H
#define TIMER_H


#include <Arduino.h>


typedef struct {
  uint32_t period_cycle;  // stores the period in software cycles
  uint32_t state_cycle;   // stores the last reset time in software cycles
} Tmr;


void timer_init(void);    // call once in <setup>
void timer_update(void);  // call once in <loop>

// creates a new timer
Tmr* timer_create(uint32_t period_cycle);

bool timer_query(Tmr* timer);
void timer_reset(Tmr* timer);


#endif
