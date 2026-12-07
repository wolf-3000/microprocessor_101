# L01: GPIO and Timers (ATmega328P, bare-metal C)

Level 1 of my embedded curriculum: GPIO, timer interrupts, external interrupts and hardware PWM on an ATmega328P (Arduino Nano/Uno, 16 MHz), written at register level with no Arduino framework. Each phase builds on the one before it.

| Phase | What it does | Timers / peripherals |
|---|---|---|
| [1](#phase-1-timer1-ctc-blink) | 1 Hz LED blink, fully interrupt-driven | Timer1 CTC |
| [2](#phase-2-second-blink-channel-on-timer2) | Second LED at 4 Hz alongside the 1 Hz one | Timer1 CTC + Timer2 CTC |
| [3](#phase-3-int0-button-toggle-with-debounce) | Button toggles an LED via external interrupt, with a heartbeat LED | Timer1 1 ms tick + INT0 |
| [4](#phase-4-3-channel-hardware-pwm-controller) | Three hardware PWM / waveform outputs, button steps the brightness | Timer0, Timer1, Timer2 + INT0 |

---

## Phase 1: Timer1 CTC blink

![Phase 1 build](phase-1-%20Timer1-CTC-Blink/src/__picture__.jpeg)

LED on **D4 (PD4)** blinks at 1 Hz. The main loop is empty; all the work happens in the interrupt.

| Register | Setting | Effect |
|---|---|---|
| `TCCR1B` | `WGM12` | CTC mode: counter resets to 0 when it reaches `OCR1A` |
| `TCCR1B` | `CS12` | Prescaler 256 → 16 MHz / 256 = 62.5 kHz timer clock |
| `OCR1A` | 31249 | 62.5 kHz / 31250 = **2 Hz** compare match |
| `TIMSK1` | `OCIE1A` | Interrupt on compare match A |

The ISR toggles PD4 by writing a 1 to `PIND` (on the ATmega328P, writing 1 to a `PINx` bit toggles that pin). Two toggles per period means 2 Hz interrupts give a **1 Hz** blink.

## Phase 2: Second blink channel on Timer2

![Phase 2 build](Phase-2-%20Timer2-Second-Blink-Channel/__picture__.jpeg)

Keeps Phase 1's 1 Hz LED on **D4** and adds a second LED on **D3 (PD3)** driven by Timer2.

| Register | Setting | Effect |
|---|---|---|
| `TCCR2A` | `WGM21` | CTC mode |
| `TCCR2B` | `CS22` | Prescaler 64 → 250 kHz timer clock |
| `OCR2A` | 249 | 250 kHz / 250 = **1 kHz** interrupt (1 ms) |

The Timer2 ISR only counts. Every 125 interrupts (125 ms) it sets a `volatile` flag, and the main loop does the toggle. Toggling every 125 ms gives a **4 Hz** blink. This is the "ISR sets a flag, main loop does the work" pattern, which keeps the ISR short.

## Phase 3: INT0 button toggle with debounce

![Phase 3 build](phase-3-INT0-Button-Toggle-with-50-ms-Debounce/__picture__.jpeg)

| Pin | Role |
|---|---|
| D2 (PD2 / INT0) | Button to GND, internal pull-up on |
| D3 (PD3) | Heartbeat LED, toggles every 500 ms (1 Hz blink) |
| D4 (PD4) | LED toggled by the button |

- **Timer1** runs in CTC with prescaler 64 and `OCR1A = 249`: 16 MHz / 64 / 250 = 1 kHz, so `sys_tick` counts **milliseconds** (a bare-metal `millis()`).
- **INT0** fires on the falling edge (`ISC01`), which is the button press because of the pull-up.
- **Debounce:** the INT0 ISR ignores any edge less than **100 ms** after the last accepted one, then sets a flag for the main loop.
- `get_tick()` reads the 32-bit `sys_tick` inside `ATOMIC_BLOCK`, because the 8-bit CPU needs four reads for it and the ISR could change it in between.

## Phase 4: 3-channel hardware PWM controller

Three timers each drive an output pin in hardware, with no CPU work once they are set up.

| Output | Pin | Timer setup | Result |
|---|---|---|---|
| Variable PWM | D6 (PD6 / OC0A) | Timer0 Fast PWM, prescaler 8 | 16 MHz / 8 / 256 = **7.8 kHz**, duty set by `OCR0A` |
| Fixed PWM | D3 (PD3 / OC2B) | Timer2 Fast PWM, prescaler 8, `OCR2B = 64` | 7.8 kHz at (64 + 1) / 256 ≈ **25%** duty |
| Square wave | D9 (PB1 / OC1A) | Timer1 CTC, prescaler 8, `OCR1A = 2999`, toggle OC1A on match | 2 MHz / 3000 = 666.7 Hz toggles → **333 Hz** square wave |

A button on **D2 (INT0)** steps `OCR0A` through `0, 64, 127, 191, 255` and back down again. Timer1's compare interrupt (every 1.5 ms) doubles as the debounce timer: after a press, further presses are ignored for 34 ticks ≈ **51 ms**.

No demo recorded for this phase yet.

---

## Building and flashing

Each phase has its own `src/main.c`. From inside a phase folder:

```bash
avr-gcc -mmcu=atmega328p -DF_CPU=16000000UL -Os -Wall -o main.elf src/main.c
avr-objcopy -O ihex -R .eeprom main.elf main.hex
avrdude -c arduino -p atmega328p -P COM3 -b 115200 -U flash:w:main.hex:i
```

Set `-P` to your board's serial port.

## Hardware

- Arduino Nano or Uno (ATmega328P, 16 MHz)
- LEDs with 220 Ω resistors
- Pushbutton
- Breadboard and jumper wires
