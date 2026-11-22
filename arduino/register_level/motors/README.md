# ATmega328P Bare-Metal TB6612FNG Motor Driver

![Both motors running](images/both-motors-running.gif)

## Overview

A register-level driver for the TB6612FNG dual H-bridge on an ATmega328P (Arduino Nano), written in C with no Arduino framework. Timer0 generates two hardware PWM channels for speed. GPIO pins set each motor's direction, and the demo runs motor A through forward, brake and reverse in a loop.

---

## Features

* Timer0 in Fast PWM mode on both channels (OC0A → motor A, OC0B → motor B) at 62.5 kHz, above hearing range
* Signed speed API: `motorSetA(speed)` / `motorSetB(speed)`, where the sign sets the direction and 0 brakes
* Short brake (both direction pins HIGH) at speed 0
* Software duty cap (`MOTOR_MAX`) so a 2S LiPo can't over-drive 6 V motors
* Verified on a logic analyzer: PWM frequency, duty cycle and direction-pin states
* Makefile build with `avr-gcc` and `avrdude`

---

## Hardware Used

* Arduino Nano (ATmega328P, 16 MHz), powered over USB
* TB6612FNG dual motor driver module
* 2 × yellow 6 V DC gear motors
* 2S LiPo (7.4 V nominal, 8.4 V full) for the motor supply
* 8-channel logic analyzer (for verification)

### Wiring

| Nano pin | AVR pin | TB6612FNG | Purpose |
|---|---|---|---|
| D6 | PD6 / OC0A | PWMA | Motor A speed (PWM) |
| D5 | PD5 / OC0B | PWMB | Motor B speed (PWM) |
| D2 | PD2 | AIN1 | Motor A direction |
| D4 | PD4 | AIN2 | Motor A direction |
| D7 | PD7 | BIN1 | Motor B direction |
| D8 | PB0 | BIN2 | Motor B direction |
| D9 | PB1 | STBY | Driver enable (held HIGH) |
| 5V | | VCC | Driver logic supply |
| GND | | GND | Common ground |
| | | VM | LiPo + (motor supply only) |
| | | AO1 / AO2 | Motor A |
| | | BO1 / BO2 | Motor B |

The LiPo connects only to VM and powers the motors, not the Nano. All grounds (Nano, driver, LiPo −) are tied together.

![Wiring overview](images/wiring-overhead.jpg)

---

## How It Works

### Timer0 setup (`motorInit`)

| Register | Bits set | Effect |
|---|---|---|
| `TCCR0A` | `WGM01`, `WGM00` | Fast PWM, 8-bit (counts 0 to 255) |
| `TCCR0A` | `COM0A1`, `COM0B1` | Non-inverting output on OC0A and OC0B: pin HIGH at BOTTOM, LOW on compare match |
| `TCCR0B` | `CS00` | No prescaler, so f = 16 MHz / 256 = **62.5 kHz** |

The duty cycle is set by the compare register: `duty = (OCR0x + 1) / 256`.

### Direction (`motorSetA` / `motorSetB`)

| `speed` | AIN1 | AIN2 | Motor |
|---|---|---|---|
| > 0 | 1 | 0 | Forward |
| 0 | 1 | 1 | Short brake |
| < 0 | 0 | 1 | Reverse |

The magnitude of `speed` is clamped to `MOTOR_MAX` and written to `OCR0A` (motor A) or `OCR0B` (motor B).

### Why `MOTOR_MAX = 181`

The motors are rated 6 V, but a fully charged 2S LiPo gives 8.4 V. Capping the duty at (181 + 1) / 256 ≈ 71% gives an average of about 0.71 × 8.4 V ≈ **6.0 V** at the motor.

### Demo loop (`main`)

Motor A runs forward for 1 s, brakes for 1 s, then reverses for 1 s, repeating. Both directions use `speed = 100`, a duty of (100 + 1) / 256 ≈ 39.5%.

---

## Verification

### Direction pins

Logic-analyzer capture of AIN1 and AIN2 over one full demo cycle:

![AIN1 and AIN2 over the forward, brake and reverse cycle](images/capture-direction-clean.png)

| State | AIN1 | AIN2 | Duration |
|---|---|---|---|
| Forward | 1 | 0 | 1 s |
| Brake | 1 | 1 | 1 s |
| Reverse | 0 | 1 | 1 s |

### PWM frequency and duty

PWMA zoomed in, captured at 12 MS/s:

![PWMA at 62.5 kHz, 39.6% duty](images/capture-pwma-duty-clean.png)

* **Period:** 16 µs, so **62.5 kHz** (16 MHz / 256)
* **Duty:** measured **39.58%** against the expected (100 + 1) / 256 = 39.45%. The difference is one sample (83 ns at 12 MS/s).

During brake (`OCR0A = 0`), PWMA is not completely flat. In Fast PWM, a compare value of 0 still produces a narrow spike, one timer clock wide (62.5 ns), once per period. This is documented ATmega328P behaviour, and the driver ignores it because both direction pins are HIGH.

---

## Building and Flashing

Requires `avr-gcc`, `avr-libc` and `avrdude`. Set `PORT` in the Makefile to your board's serial port.

```bash
make          # build main.hex
make flash    # upload with avrdude
```

---

## Project Structure

```
motors/
├── src/
│   └── main.c        # Timer0 PWM setup, motor driver functions, demo loop
├── images/           # GIF, wiring photo, logic-analyzer captures
└── Makefile
```

---

## Future Improvements

* Coast mode (AIN1 = AIN2 = 0) as a second way to stop, alongside short brake
* Move the driver into `motor.c` / `motor.h` in [avr-drivers](https://github.com/wolf-3000/avr-drivers) for the line-follower robot
* Speed ramping, so the motors don't jump straight to a new speed
* Encoder feedback for closed-loop speed control
