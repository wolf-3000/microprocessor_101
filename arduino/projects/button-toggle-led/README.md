# Arduino Nano Button Toggle LED

## Overview

This project uses a push button to toggle an LED ON and OFF with each button press. Instead of requiring the button to be held down, the LED changes state only when a new button press is detected.

The project was built and tested on an Arduino Nano using a breadboard.

---

## Features

* Button-controlled LED toggle
* Internal pull-up resistor using `INPUT_PULLUP`
* Falling-edge button press detection
* LED state memory
* Serial monitor feedback
* Basic software debouncing

---

## Hardware Used

* Arduino Nano
* Push button
* LED
* 220Ω resistor
* Breadboard
* Jumper wires

---

## How It Works

The button is configured using Arduino's internal pull-up resistor.

* Unpressed button = HIGH
* Pressed button = LOW

The program continuously checks the button state and detects a transition from HIGH to LOW.

When a new button press is detected:

1. The LED state is inverted.
2. The LED output is updated.
3. The new state is printed to the Serial Monitor.

A short delay is used to reduce unwanted multiple detections caused by button bouncing.

---

## Concepts Learned

* Digital input reading with `digitalRead()`
* Using `INPUT_PULLUP`
* Edge detection
* State variables
* Software debouncing
* Serial debugging

---

## Serial Monitor Output

Example output:

LED: ON
LED: OFF
LED: ON

---

## Project Structure

<img width="1280" height="1280" alt="picture_2" src="https://github.com/user-attachments/assets/9ee00dfc-8c81-4767-9e88-547d29170041" />
<img width="1280" height="1280" alt="picture_1" src="https://github.com/user-attachments/assets/f5751e35-b5c0-4c63-a578-77c033e67077" />


---

## Future Improvements

* Implement non-blocking debouncing using `millis()`
* Control multiple LEDs
* Add button press counters
* Use interrupts for button detection
* Create a reusable button handling library

---

## Lessons Learned

* Internal pull-up resistors simplify button wiring.
* Edge detection prevents repeated toggling while a button is held.
* State variables make it possible to remember previous output conditions.
* Mechanical buttons can produce multiple transitions, requiring debouncing techniques.

---

## Demo

Images and videos of the breadboard setup and project operation can be found in the repository.
