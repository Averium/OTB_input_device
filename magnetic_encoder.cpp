#include "magnetic_encoder.h"


static EncoderData encoder;


static void encoder_calibrate_transition(void) {

  uint16_t hysteresis_threshold;

  if (encoder.magnitude_low  > encoder.magnitude) {
    encoder.magnitude_low  = encoder.magnitude;
  }
  if (encoder.magnitude_high < encoder.magnitude) {
    encoder.magnitude_high = encoder.magnitude;
  }

  hysteresis_threshold = (encoder.magnitude_high - encoder.magnitude_low) / 3;

  encoder.transition_limit_low = ENCODER_MAGNITUDE_LOW + hysteresis_threshold;
  encoder.transition_limit_high = ENCODER_MAGNITUDE_HIGH - hysteresis_threshold;
}


void encoder_calibrate_angle(void) {

  int16_t delta;
  int16_t delta_abs;

  if (encoder.state != ABSOLUTE) { return; }
  if (!timer_query(encoder.reset_timer)) { return; }

  delta = (int16_t)(encoder.measurement - encoder.absolute_center);
  if (delta >  (int16_t)(ENCODER_ANGLE_MAX / 2)) { delta -= ENCODER_ANGLE_MAX; }
  if (delta < -(int16_t)(ENCODER_ANGLE_MAX / 2)) { delta += ENCODER_ANGLE_MAX; }

  delta_abs = (delta < 0) ? -delta : delta;

  if (delta_abs > encoder.absolute_max_angle) {
    encoder.absolute_max_angle = delta_abs;
  }

}


static void encoder_update_state(void) {

  EncoderState previous_state = encoder.state;

  if (encoder.scheduled_reset && timer_query(encoder.reset_timer)) {
    encoder.absolute_center = encoder.measurement;
    encoder.scheduled_reset = false;
  }

  if (encoder.magnitude < encoder.transition_limit_low ) { encoder.state = INCREMENTAL; }
  if (encoder.magnitude > encoder.transition_limit_high) { encoder.state = ABSOLUTE;    }
  if (encoder.state == previous_state) { return; }
  
  if (encoder.state == INCREMENTAL) {
    encoder.previous_measurement = encoder.measurement;
    encoder.incremental_value = 0.5f;
  }
  else {
    encoder.scheduled_reset = true;
    timer_reset(encoder.reset_timer);
  }
  
}


static void encoder_process_angle(void) {

  int16_t delta;
  float normalized;

  if (encoder.state == INCREMENTAL) {

    // Compute signed angular delta, handling the 4095 -> 0 wrap.
    delta = (int16_t)(encoder.measurement - encoder.previous_measurement);
    if (delta >  (int16_t)(ENCODER_ANGLE_MAX / 2)) { delta -= ENCODER_ANGLE_MAX; }
    if (delta < -(int16_t)(ENCODER_ANGLE_MAX / 2)) { delta += ENCODER_ANGLE_MAX; }
    
    encoder.previous_measurement = encoder.measurement;

    // Scale delta by gain and accumulate.
    encoder.incremental_value += ((float)(delta) / (float)(ENCODER_ANGLE_MAX)) * encoder.incremental_gain;

    // Clamp incremental value to [0.0, 1.0].
    if (encoder.incremental_value < 0.0f) { encoder.incremental_value = 0.0f; }
    if (encoder.incremental_value > 1.0f) { encoder.incremental_value = 1.0f; }

  }
  else {

    if (!timer_query(encoder.reset_timer)) {
      encoder.absolute_value = 0.5f;
    }

    // Signed distance from the center, handling the 4095 -> 0 wrap.
    delta = (int16_t)(encoder.measurement - encoder.absolute_center);

    // Wrap into [-2048, 2047] so the shortest path is used.
    if (delta >  (int16_t)(ENCODER_ANGLE_MAX / 2)) { delta -= ENCODER_ANGLE_MAX; }
    if (delta < -(int16_t)(ENCODER_ANGLE_MAX / 2)) { delta += ENCODER_ANGLE_MAX; }

    normalized = (float)delta / (float)(encoder.absolute_max_angle);
    encoder.absolute_value = (normalized * 0.5f) + 0.5f;

    if (encoder.absolute_value < 0.0f) { encoder.absolute_value = 0.0f; }
    if (encoder.absolute_value > 1.0f) { encoder.absolute_value = 1.0f; }
  }
}


void encoder_init(void) {

  encoder.sensor.begin();
  encoder.reset_timer = timer_create(ECNDOER_RESET_TIMER_SAMPLE);
  encoder.scheduled_reset = true;
  timer_reset(encoder.reset_timer);
  
  encoder.state = ABSOLUTE;

  encoder.measurement = 0u;
  encoder.previous_measurement = 0u;
  encoder.offset = 0u;

  encoder.absolute_value = 0.5f;
  encoder.incremental_value = 0.5f;
  encoder.incremental_gain = 0.5f;

  encoder.absolute_center = 0u;
  encoder.absolute_max_angle = ENCODER_ABSOLUTE_MAX;

  encoder.magnitude_low = ENCODER_MAGNITUDE_LOW;
  encoder.magnitude_high = ENCODER_MAGNITUDE_HIGH;
  encoder.magnitude = (ENCODER_MAGNITUDE_LOW + ENCODER_MAGNITUDE_HIGH) / 2;

  encoder_calibrate_transition();
  encoder_update_state();
}


void encoder_update(void) {

  encoder.measurement = encoder.sensor.getAngle();
  encoder.magnitude = encoder.sensor.getMagnitude();

  encoder_calibrate_transition();
  //encoder_calibrate_angle();
  
  encoder_update_state();
  encoder_process_angle();
}


uint16_t encoder_get_value(void) {

  float value = encoder.absolute_value;
  if (encoder.state == INCREMENTAL) { value = encoder.incremental_value; }

  return ((uint16_t)(ANALOG_MAX * value));
}


EncoderState encoder_get_state(void) {
  return encoder.state;
}


void encoder_set_gain(uint16_t analog_gain) {

  if (analog_gain > ANALOG_MAX) {
    analog_gain = ANALOG_MAX;
  }
  encoder.incremental_gain = ((float)(analog_gain) / (float)(ANALOG_MAX)) * ENCODER_GAIN_RANGE + ENCODER_GAIN_MIN;
}


void encoder_reset(void) {
    encoder.incremental_value = 0.5f;
    // encoder.absolute_center = encoder.measurement;
}
