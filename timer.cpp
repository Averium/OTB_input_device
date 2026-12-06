#include "timer.h"


static uint32_t loop_counter;


void timer_init(void) {
  loop_counter = 0UL;
}


void timer_update(void) {
  ++loop_counter;  
}


Tmr* timer_create(uint32_t period_cycle) {
  
  Tmr* timer = new Tmr;
  
  timer->period_cycle = period_cycle;
  timer->state_cycle = (uint32_t)(0UL);

  return timer;
}


bool timer_query(Tmr* timer) {
  if (timer == NULL) return false;
  return (loop_counter - timer->state_cycle > timer->period_cycle);
}


void timer_reset(Tmr* timer) {
  if (timer == NULL) return;
  timer->state_cycle = loop_counter;
}
