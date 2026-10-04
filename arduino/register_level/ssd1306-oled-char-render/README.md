# SSD1306 OLED Character Rendering

## Overview

Draws a character on an SSD1306 I2C OLED from a 5×7 font stored in flash, using register-level I2C and UART drivers on the ATmega328P. No Arduino framework.

---

## Features

* Bare-metal I2C (TWI) driver with status-code checking
* SSD1306 init, screen clear, and column/page addressing
* 5×7 font stored in flash with `PROGMEM`, read with `pgm_read_byte()`
* Numbered error code for each step of the I2C transaction, reported over UART
* Makefile build with `avr-gcc` and `avrdude`

---

## Hardware Used

* ATmega328P board (Arduino Uno or Nano, 16 MHz)
* SSD1306 I2C OLED module (SDA → A4, SCL → A5)
* Jumper wires

---

## How It Works

1. `ssd1306_init()` sends the display's init sequence and `ssd1306_fill(0x00)` clears the screen.
2. The column range 0–127 and page 0 set the drawing window to the top row.
3. `ssd1306WriteChar()` sends START, the display address, control byte `0x40` (data mode), the character's 5 font columns, and one blank column for spacing, then STOP.
4. Every step checks the TWI status code. On failure the bus is stopped and an error code is returned, which `main()` prints over UART as text.

---

## Building and Flashing

Requires `avr-gcc`, `avr-libc`, and `avrdude`. Set `PORT` in the Makefile to your board's serial port.

```bash
make          # build main.hex
make flash    # upload with avrdude
```

---

## Current State

The font table holds two entries: space and a test glyph at code 33. Writing `'!'` draws the test glyph (a `0` shape) in the top-left corner, confirming the I2C data path end to end. Other characters are not in the table yet.

---

## Project Structure

```
ssd1306-oled-char-render/
├── src/
│   └── main.c        # character rendering and error reporting
├── lib/
│   ├── i2c.c         # TWI driver
│   ├── i2c.h
│   ├── ssd1306.c     # display init, fill, addressing
│   ├── ssd1306.h
│   ├── uart.c        # UART driver
│   └── uart.h
└── Makefile
```

---

## Future Improvements

* Full printable ASCII font
* Bounds check on the character index
* String drawing with automatic column advance
* Consistent function naming across drivers
