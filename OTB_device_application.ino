#include <Joystick.h>


#include "constant.h"
#include "tasking.h"
#include "timer.h"
#include "counter.h"
#include "potmeter.h"
#include "switch_handler.h"
#include "magnetic_encoder.h"


Joystick_ Joystick(
  0x15,                     // ID 
  JOYSTICK_TYPE_JOYSTICK,   // type
  2,                        // number of buttons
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


const bool initAutoSendState = true;


static Potmeter* potmeter_1;
static Potmeter* potmeter_2;

static Switch* switch_1;
static Switch* switch_2;


void setup() {
  
  tasking_init();
  timer_init();
  encoder_init();

  potmeter_1 = potmeter_create(POT1_PIN, 500u, 650u);
  potmeter_2 = potmeter_create(POT2_PIN, ANALOG_MIN, ANALOG_MAX);

  switch_1 = switch_create(SWITCH_1_PIN);
  switch_2 = switch_create(SWITCH_2_PIN);

  Joystick.begin();
  pinMode(LED_3_PIN, OUTPUT);
}


void loop() {

  if (!tasking_main()) { return; }
  
  uint16_t gain;
  bool encoder_led;
  bool lever_led;

  uint16_t throttle;
  uint16_t brake;
  uint16_t steering;
  
  timer_update();
  
  potmeter_update(potmeter_1);
  potmeter_update(potmeter_2);

  switch_update(switch_1);
  switch_update(switch_2);

  encoder_update();

  encoder_led = encoder_get_value() < (ANALOG_MID - ANALOG_NONZERO) ||
                encoder_get_value() > (ANALOG_MID + ANALOG_NONZERO);

  lever_led = potmeter_1->value < (ANALOG_MID - ANALOG_NONZERO) ||
              potmeter_1->value > (ANALOG_MID + ANALOG_NONZERO);
  
  digitalWrite(LED_3_PIN, encoder_led);
  
  if (switch_2->pressed) { encoder_reset(); }
  encoder_set_gain(ANALOG_MAX - potmeter_2->value);

  if (potmeter_1->value < ANALOG_MID) {
    throttle = 0;
    brake = (ANALOG_MID - potmeter_1->value) * 2;
  }

  if (potmeter_1->value > ANALOG_MID) {
    throttle = (potmeter_1->value - ANALOG_MID) * 2;
    brake = 0;
  }

  steering = encoder_get_value();

  Joystick.setXAxis(steering);
  Joystick.setYAxis(throttle);
  Joystick.setZAxis(brake);
}
