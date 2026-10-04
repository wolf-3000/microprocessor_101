# ATmega328P Bare-Metal ADC Driver

## Overview

A register-level ADC driver for the ATmega328P (Arduino Nano), written in C with no Arduino framework. It reads a potentiometer on A1 by polling and prints each result over a custom UART driver as hexadecimal every 500 ms.

---

## Features

* Bare-metal ADC setup through `ADMUX` and `ADCSRA`, no `analogRead()`
* AVCC reference, prescaler 128 (125 kHz ADC clock at 16 MHz)
* Masked channel selection that preserves the reference bits
* Polling on `ADSC` for single conversions
* Custom UART driver for serial output
* Makefile build with `avr-gcc` and `avrdude`

---

## Hardware Used

* Arduino Nano (ATmega328P, 16 MHz)
* Potentiometer (wiper on A1)
* Breadboard and jumper wires

---

## How It Works

1. `adcInit()` selects the AVCC reference, enables the ADC, and sets the prescaler to 128.
2. `adcRead(channel)` writes the channel into the MUX bits, starts a conversion, waits for `ADSC` to clear, and returns the 10-bit result.
3. `main()` reads channel 1 every 500 ms and sends the result over UART as two hex bytes.

---

## Building and Flashing

Requires `avr-gcc`, `avr-libc`, and `avrdude`. Set `PORT` in the Makefile to your board's serial port.

```bash
make          # build main.hex
make flash    # upload with avrdude
```

---

## Example Output

```
the reading is 036F
the reading is 036F
the reading is 0370
the reading is 036F
the reading is 0370
the reading is 0370
the reading is 036F
the reading is 0370
the reading is 0371
```

Readings wobble by ±1 LSB with the knob held still, which is normal ADC noise.

---

## Project Structure

```
adc-polling-driver/
├── src/
│   └── main.c        # ADC driver and main loop
├── lib/
│   ├── uart.c        # UART driver
│   └── uart.h
└── Makefile
```

---

## Future Improvements

* Interrupt-driven conversions instead of polling
* Averaging to reduce noise
* Decimal and voltage output
* Multi-channel scanning

---

## Build Photos

<!-- Edit this README on GitHub and drag your breadboard photos in here -->
