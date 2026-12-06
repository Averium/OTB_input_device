# OTB Device - Vehicle Simulator Controller

Custom USB HID game controller for vehicle simulation, built around a SparkFun Pro Micro (ATmega32U4). Features a compact 3D-printed steering wheel with a spring-loaded clutch mechanism and a multi-function analog lever. Enumerates as a standard Windows joystick — no drivers required.

## Features

- Compact steering wheel with absolute magnetic angle sensing (AS5600)
- Dual-mode wheel: spring-loaded clutch allows free-spinning (incremental) or precise ±60° range (absolute)
- Multi-function lever with analog axis and push-down button
- Non-blocking real-time architecture (100 Hz hardware timer)
- Native USB HID joystick, plug-and-play

## Hardware

| Component | Details |
| :--- | :--- |
| MCU | SparkFun Pro Micro (ATmega32U4, 5V/16MHz) |
| Magnetic Encoder | AS5600 (12-bit, I²C @ `0x36`) |
| Potentiometers | 2× 10kΩ linear |
| Buttons | 3× tactile (active low, internal pull-up) |
| LEDs | 3× indicators |
| PCB | Prototype perfboard (2.54 mm pitch) |

### Pinout

| Function | Pin | Notes |
| :--- | :--- | :--- |
| AS5600 SDA / SCL | D2 / D3 | Hardware I²C |
| Potentiometer 1 / 2 | A0 / A1 | Lever and auxiliary axes |
| Buttons 1–3 | D4–D6 | `INPUT_PULLUP` |
| LEDs 1–3 | D7, D8, D16 | Status indicators |
| Timer1 | D9, D10 | Reserved by TimerOne (no PWM) |

## Software Architecture

Modular firmware, one component per peripheral:

- **`timer`** — Loop counter and software timers
- **`tasking`** — Non-blocking main loop scheduler
- **`switch_handler`** — Debouncing with press/release/held/long-press state machine
- **`potmeter`** — Calibrated analog input with dead zones
- **`magnetic_encoder`** — AS5600 wrapper with absolute/incremental modes and clutch detection
- **`counter`** — Steering position accumulator (0–1023)

The main loop runs at 100 Hz via a hardware timer interrupt. The ISR only sets a flag; all I²C and ADC operations happen in the main loop to avoid Wire library deadlocks.

## Clutch Detection

The spring-loaded clutch is detected via the AS5600's magnetic field magnitude. When released, the magnet moves relative to the sensor, changing field strength. Transition thresholds are calibrated dynamically with hysteresis to prevent chatter.

- **ABSOLUTE mode** (clutch engaged): ±60° range centered at engagement angle
- **INCREMENTAL mode** (clutch released): free spin accumulated into 0–1.0 output

## Joystick Output

Standard HID joystick with X (steering), Y (lever), Z (auxiliary) axes and 4 buttons.

## Building

1. Install [Arduino IDE](https://www.arduino.cc/en/software) and the [SparkFun AVR Boards](https://github.com/sparkfun/Arduino_Boards) package.
2. Install libraries: `TimerOne`, `Adafruit AS5600`, `ArduinoJoystickLibrary` (MHeironimus).
3. Select **SparkFun Pro Micro** → **ATmega32U4 (5V, 16MHz)**.
4. Upload. If no serial port appears, hold reset during upload.

## Calibration

Adjust thresholds in `constant.h`:

```cpp
constexpr uint16_t ENCODER_MAGNITUDE_LOW  = ...;
constexpr uint16_t ENCODER_MAGNITUDE_HIGH = ...;
constexpr uint16_t ENCODER_GAIN_MIN       = ...;
constexpr uint16_t ENCODER_GAIN_RANGE     = ...;
