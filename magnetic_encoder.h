#ifndef MAGNETIC_ENCODER_H
#define MAGNETIC_ENCODER_H

#include <Arduino.h>
#include <Adafruit_AS5600.h>

#include "constant.h"
#include "timer.h"


#define ENCODER_ANGLE_MAX 4096u
#define ENCODER_ABSOLUTE_MAX 600u
#define ECNDOER_RESET_TIMER_SAMPLE 20u


typedef enum {
  ABSOLUTE,
  INCREMENTAL,
  CALIBRATION,
} EncoderState;

typedef struct {

  bool scheduled_reset;
  
  EncoderState state;

  uint16_t measurement;
  uint16_t offset;

  uint16_t magnitude;
  uint16_t magnitude_low;
  uint16_t magnitude_high;
  uint16_t transition_limit_low;
  uint16_t transition_limit_high;

  float absolute_value;
  float incremental_value;
  float incremental_gain;

  uint16_t previous_measurement;
  uint16_t absolute_center;
  uint16_t absolute_max_angle;

  Tmr* reset_timer;
  Adafruit_AS5600 sensor;

} EncoderData;

void encoder_init(void);
void encoder_update(void);

uint16_t encoder_get_value(void);
EncoderState encoder_get_state(void);

void encoder_set_gain(uint16_t gain);
void encoder_reset(void);

#endif
