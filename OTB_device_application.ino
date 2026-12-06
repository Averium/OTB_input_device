#include <Joystick.h>


#include "constant.h"
#include "tasking.h"
#include "timer.h"
#include "counter.h"
#include "potmeter.h"
#include "switch_handler.h"
#include "magnetic_encoder.h"

/*
 * 
// const bool initAutoSendState = true;
Joystick_ Joystick(
  0x15,                     // ID 
  JOYSTICK_TYPE_JOYSTICK,   // type
  4,                        // number of buttons
  0,                        // number of hat switches
  true ,                    // X axis             
  true ,                    // Y axis
  true ,                    // Z axis
  false,                    // Rx axis
  false,                    // Ry axis
  false,                    // Rz axis
  false,                    // Rudder axis
  false,                    // Throttle axis
  false,                    // Accelerator axis
  false,                    // Brake axis
  false                     // Steering axis
);
*/

static Potmeter* potmeter_1;
static Potmeter* potmeter_2;

static Switch* switch_1;
static Switch* switch_2;


void setup() {
  
  tasking_init();
  timer_init();
  encoder_init();

  potmeter_1 = potmeter_create(POT1_PIN, 312u, 670u);
  potmeter_2 = potmeter_create(POT2_PIN, ANALOG_MIN, ANALOG_MAX);

  switch_1 = switch_create(SWITCH_1_PIN);
  switch_2 = switch_create(SWITCH_2_PIN);

  //Joystick.begin();

  Serial.begin(SERIAL_BAUD);
}


void loop() {
  
  bool overflow_flag = false;
  bool next_axis_flag = false;
  
  if (!tasking_main()) { return; }
  
  timer_update();
  
  potmeter_update(potmeter_1);
  potmeter_update(potmeter_2);

  switch_update(switch_1);
  switch_update(switch_2);

  encoder_update();
  
  //Joystick.setXAxis(value_counter->value);
  //Joystick.setYAxis(0u);
  //Joystick.setZAxis(0u);

  if (encoder_get_state() == INCREMENTAL)
    Serial.print("INCREMENTAL :: ");
  else
    Serial.print("   ABSOLUTE :: ");

  Serial.print(encoder_get_value());
  Serial.print(" :: ");
  Serial.println(potmeter_1->value);
}

// TODO: reset késleltetése ABSOLUTE-ba lépéskor, incremental mód unwrap bug, joystick visszakapcsolás
