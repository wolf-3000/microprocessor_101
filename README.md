# Arduino Nano Smart Lighting and Obstacle Detection System

## Overview

This project implements a Finite State Machine (FSM) on an Arduino Nano to control a smart lighting and obstacle detection system. The system operates in three modes: OFF, MANUAL, and AUTO, which can be cycled using a push button.

In MANUAL mode, a potentiometer controls the brightness of a green LED. In AUTO mode, an IR sensor detects obstacles and activates a red warning LED and buzzer when an object is present.

## Features

* Finite State Machine (FSM) implementation
* Three operating modes:

  * OFF
  * MANUAL
  * AUTO
* Push-button state switching
* Potentiometer-controlled LED brightness
* IR obstacle detection
* Audible obstacle warning using a buzzer
* Serial Monitor status dashboard
* Software debouncing for button input

## Hardware Used

* Arduino Nano
* IR Obstacle Sensor
* Potentiometer
* Green LED
* Red LED
* Active Buzzer
* Push Button
* Resistors
* Breadboard
* Jumper Wires

## Operating Modes

### OFF Mode

* Green LED OFF
* Red LED OFF
* Buzzer OFF

### MANUAL Mode

* Green LED brightness controlled by the potentiometer
* Red LED OFF
* Buzzer OFF

### AUTO Mode

* IR sensor continuously monitors for obstacles
* If an obstacle is detected:

  * Green LED OFF
  * Red LED ON
  * Buzzer ON
* If no obstacle is detected:

  * Green LED brightness follows potentiometer input
  * Red LED OFF
  * Buzzer OFF

## How It Works

The Arduino continuously reads inputs from the push button, potentiometer, and IR sensor.

A finite state machine manages the system behavior:

1. Pressing the button cycles through OFF, MANUAL, and AUTO states.
2. In MANUAL mode, the potentiometer controls LED brightness using PWM.
3. In AUTO mode, the IR sensor determines whether an obstacle is present.
4. The system updates LED and buzzer outputs based on the active state.
5. System status information is printed to the Serial Monitor every 500 milliseconds.
   
##Project Structure
<img width="1280" height="1280" alt="WhatsApp Image 2026-06-10 at 05 49 51 (1)" src="https://github.com/user-attachments/assets/2415f144-27de-4593-9ddc-1198bb6e5e0d" />
<img width="1280" height="1280" alt="WhatsApp Image 2026-06-10 at 05 49 51" src="https://github.com/user-attachments/assets/3d412e4b-5f52-4a57-a0f2-22e43fefcf21" />





## Concepts Learned

* Finite State Machines (FSM)
* Enumerations (enum)
* PWM LED brightness control
* Digital input handling
* Analog sensor interfacing
* IR obstacle detection
* Software debouncing
* Non-blocking timing using millis()
* Serial debugging
* Modular embedded software design

## Example Output

State: OFF

State: MANUAL | Brightness: 128

State: AUTO | IR: clear

State: AUTO | IR: obstacle

## Testing

The system was tested by:

* Cycling between all operating modes using the push button
* Adjusting LED brightness with the potentiometer
* Placing objects in front of the IR sensor
* Verifying LED and buzzer responses
* Monitoring state transitions through the Serial Monitor

## Future Improvements

* Replace String usage with enums or constant character arrays
* Implement a more robust debounce algorithm
* Add an LCD or OLED display
* Add obstacle detection distance estimation
* Store configuration settings in EEPROM
* Implement interrupt-based button handling

## Lessons Learned

* Finite State Machines help organize embedded applications with multiple operating modes.
* Button debouncing is necessary for reliable user input.
* Separating hardware control, decision logic, and user interface functions improves code readability.
* Non-blocking timing with millis() allows responsive system behavior.
* Sensor-driven systems require careful testing and debugging to verify state transitions.

## Demo

Photos and videos of the breadboard setup, state transitions, and obstacle detection testing are included in this repository.
