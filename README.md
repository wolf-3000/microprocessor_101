# Microprocessor 101

Small embedded projects, organized by platform. Each one covers a single concept. Library-based projects (Arduino framework) live under `projects/`; register-level work lives under `register_level/`.

Reusable drivers that come out of these projects are collected in [avr-drivers](https://github.com/wolf-3000/avr-drivers), and the bigger build they feed into, a PID line-follower robot, is in [flagship](https://github.com/wolf-3000/flagship).

## Arduino (ATmega328P)

**Projects (Arduino framework)**
- [arduino/projects/pwm-led-control](arduino/projects/pwm-led-control): PWM LED brightness control with a potentiometer
- [arduino/projects/soil-moisture-monitor](arduino/projects/soil-moisture-monitor): soil moisture monitor with dry / moist / wet LEDs
- [arduino/projects/button-toggle-led](arduino/projects/button-toggle-led): button-triggered LED toggle
- [arduino/projects/smart-lighting-obstacle-detection](arduino/projects/smart-lighting-obstacle-detection): smart lighting + obstacle detection state machine
- [arduino/projects/dc-motor-speed-controller](arduino/projects/dc-motor-speed-controller): DC motor speed controller with smooth ramping
- [arduino/projects/dc-motor-speed-direction-controller](arduino/projects/dc-motor-speed-direction-controller): DC motor speed + direction controller with smooth ramping

**Register-level, inside Arduino sketches** (AVR registers for I/O and timers, Arduino core for `setup()` / `loop()` / `millis()`)
- [arduino/register_level/button-debounce-toggle-led](arduino/register_level/button-debounce-toggle-led): button debounce + LED toggle with internal pull-up
- [arduino/register_level/timer1-ctc-blink-pd2](arduino/register_level/timer1-ctc-blink-pd2): Timer1 CTC 1 Hz square wave on PD2

**Bare-metal C** (no Arduino framework, built with `avr-gcc` / `avrdude`)
- [arduino/register_level/L01-gpio-timers](arduino/register_level/L01-gpio-timers): four phases: Timer1 CTC blink, second blink channel on Timer2, INT0 button with debounce, 3-channel hardware PWM
- [arduino/register_level/adc-polling-driver](arduino/register_level/adc-polling-driver): polled ADC read on A1 with AVCC reference, hex output over UART
- [arduino/register_level/mpu6050-whoami-i2c-read](arduino/register_level/mpu6050-whoami-i2c-read): MPU-6050 WHO_AM_I register read with repeated START
- [arduino/register_level/ssd1306-oled-char-render](arduino/register_level/ssd1306-oled-char-render): SSD1306 OLED character drawing from a PROGMEM font over bare-metal I2C
- [arduino/register_level/motors](arduino/register_level/motors): TB6612FNG dual motor driver with Timer0 hardware PWM, verified on a logic analyzer

*(ESP32 / STM32 sections will be added here as that work starts.)*
