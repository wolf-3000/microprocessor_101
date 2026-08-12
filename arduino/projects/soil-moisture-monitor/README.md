# Arduino Nano Soil Moisture Monitor

## Overview

This project monitors soil moisture levels using a soil moisture sensor connected to an Arduino Nano. Based on the measured moisture level, the system indicates whether the soil is dry, moist, or wet using three LEDs.

The project was tested using dry soil, moist soil, wet soil, and water to observe how sensor readings change under different conditions.

---

## Features

* Real-time soil moisture monitoring
* Analog sensor data acquisition
* Three moisture states:

  * Dry
  * Moist
  * Wet
* Visual LED indication
* Serial Monitor output for debugging and calibration

---

## Hardware Used

* Arduino Nano
* Soil Moisture Sensor
* Green LED
* Yellow LED
* Red LED
* Resistors
* Breadboard
* Jumper wires

---

## Moisture States

| Sensor Reading | State | Indicator  |
| -------------- | ----- | ---------- |
| > 700          | Dry   | Green LED  |
| 400 - 700      | Moist | Yellow LED |
| < 400          | Wet   | Red LED    |

Note: Threshold values were chosen based on testing and may require recalibration for different sensors or soil types.

---

## How It Works

The Arduino continuously reads the analog output of the soil moisture sensor using `analogRead()`.

The measured value is compared against predefined thresholds:

* Dry soil activates the green LED.
* Moderately moist soil activates the yellow LED.
* Wet soil activates the red LED.

The current moisture value and state are printed to the Serial Monitor every 500 milliseconds.

---

## Concepts Learned

* Analog sensor interfacing
* Analog-to-Digital Conversion (ADC)
* Threshold-based decision making
* Sensor calibration
* Serial debugging
* Environmental monitoring systems

---

## Testing

The sensor was tested using:

* Dry soil
* Moist soil
* Wet soil
* Water

Serial Monitor readings were observed and used to determine suitable threshold values for each moisture state.

---

## Example Output

Moisture: 812
State: Dry

Moisture: 563
State: Moist

Moisture: 245
State: Wet

---

## Project Structure

<img width="1496" height="1496" alt="picture_1" src="https://github.com/user-attachments/assets/1590b3fd-32d0-411c-8fb0-1cdc3543d2d8" />
<img width="1496" height="1496" alt="picture_2" src="https://github.com/user-attachments/assets/406aeeed-8723-485b-a666-beca27894199" />


---

## Future Improvements

* Add an OLED display
* Display moisture percentage
* Activate a water pump automatically
* Send readings over Wi-Fi using ESP32
* Log data to an SD card
* Implement averaging to reduce sensor noise

---

## Lessons Learned

* Soil moisture sensors require calibration.
* Analog sensor values vary significantly depending on environmental conditions.
* Threshold values should be determined through testing rather than guessing.
* Serial monitoring is useful for understanding sensor behavior and selecting appropriate ranges.
* Real-world sensors often produce noisy readings that may need filtering.

---

## Demo

Photos and videos of the breadboard setup and testing process are included in this repository.
