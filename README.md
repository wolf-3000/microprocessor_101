# Microprocessor 101

Small embedded projects, organized by platform. Library-based projects live under `projects/`; bare-metal / direct register manipulation work lives under `register_level/`.

## Arduino

**Projects (library-based)**
- [arduino/projects/pwm-led-control](arduino/projects/pwm-led-control) — PWM LED brightness control using a potentiometer
- [arduino/projects/soil-moisture-monitor](arduino/projects/soil-moisture-monitor) — Soil moisture monitor
- [arduino/projects/button-toggle-led](arduino/projects/button-toggle-led) — Button-triggered LED toggle
- [arduino/projects/smart-lighting-obstacle-detection](arduino/projects/smart-lighting-obstacle-detection) — Smart lighting + obstacle detection system
- [arduino/projects/dc-motor-speed-controller](arduino/projects/dc-motor-speed-controller) — DC motor speed controller with smooth ramping
- [arduino/projects/dc-motor-speed-direction-controller](arduino/projects/dc-motor-speed-direction-controller) — DC motor speed + direction controller with smooth ramping

**Register-level (bare-metal)**
- [arduino/register_level/L01-gpio-timers](arduino/register_level/L01-gpio-timers) — GPIO/timer phases: Timer2 blink, Timer1 CTC blink, INT0 debounce, 3-channel PWM
- [arduino/register_level/button-debounce-toggle-led](arduino/register_level/button-debounce-toggle-led) — Button debounce + LED toggle with internal pull-up
- [arduino/register_level/timer1-ctc-blink-pd2](arduino/register_level/timer1-ctc-blink-pd2) — Timer1 CTC 1 Hz square wave on PD2
- [arduino/register_level/adc-polling-driver](https://github.com/wolf-3000/microprocessor_101/blob/main/arduino/register_level/adc-polling-driver) — Polled ADC read on A1 with AVCC reference, hex output over UART
- [arduino/register_level/ssd1306-oled-char-render](https://github.com/wolf-3000/microprocessor_101/blob/main/arduino/register_level/ssd1306-oled-char-render) — SSD1306 OLED character drawing from a PROGMEM font over bare-metal I2C
- [arduino/register_level/mpu6050-whoami-i2c-read](https://github.com/wolf-3000/microprocessor_101/blob/main/arduino/register_level/mpu6050-whoami-i2c-read) — MPU-6050 WHO_AM_I register read with repeated START

*(ESP32 / STM32 sections will be added here as that work starts.)*
