# AVR-Timer1-CTC-1Hz-Blink

## Overview

This Arduino sketch generates a precise **1 Hz square wave** on `PD2` using **Timer1** in **CTC (Clear Timer on Compare)** mode with an interrupt-driven toggle. No `delay()` — the timer runs entirely in hardware, leaving the CPU free. Timer1 and the pin are set up through the AVR registers directly; only the `setup()` / `loop()` structure comes from the Arduino core.

- 16 MHz ATmega328P clock with a /256 prescaler
- CTC mode with `OCR1A = 31249` → 2 Hz interrupt, 1 Hz pin toggle
- 50 % duty cycle square wave on `PD2`

## Hardware

| Component | Notes |
|-----------|-------|
| Arduino Nano / Uno | ATmega328P @ 16 MHz |
| LED | Any standard LED |
| 220 Ω resistor | Current limiter for LED |

## Pinout / Wiring

| Arduino Pin | Connected To | Purpose |
|-------------|--------------|---------|
| 2 (PD2) | LED anode → 220 Ω → GND | 1 Hz output |

## Build Photos

<img width="1280" height="1280" alt="picture_!" src="https://github.com/user-attachments/assets/b1880848-1113-4478-8b47-6297f8552ab9" />


## How It Works

- `DDRD |= (1 << PD2)` sets `PD2` as a digital output.
- `TCCR1B |= (1 << WGM12)` puts Timer1 in **CTC mode** — the counter resets to 0 when it matches `OCR1A`.
- `OCR1A = 31249` sets the compare value: `16 MHz / 256 / 31250 = 2 Hz` interrupt rate.
- `TIMSK1 |= (1 << OCIE1A)` enables the **Timer1 Compare A interrupt**.
- `TCCR1B |= (1 << CS12)` starts the timer with a **/256 prescaler**.
- `sei()` enables global interrupts.
- The `ISR(TIMER1_COMPA_vect)` toggles `PD2` on every compare match, producing a **1 Hz** blink (2 Hz interrupt ÷ 2 = 1 Hz toggle).
