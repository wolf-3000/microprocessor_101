# MPU-6050 WHO_AM_I Read

## Overview

Reads the MPU-6050's WHO_AM_I register (`0x75`) over register-level I2C on the ATmega328P and prints the result over UART. A first test of the I2C read path. No Arduino framework.

---

## Features

* Bare-metal I2C (TWI) driver
* Single-register read using a repeated START and a master NACK on the last byte
* Hex output over a custom UART driver
* Makefile build with `avr-gcc` and `avrdude`

---

## Hardware Used

* ATmega328P board (Arduino Uno or Nano, 16 MHz)
* MPU-6050 module (SDA → A4, SCL → A5)
* Jumper wires

---

## How It Works

1. `mpuReadRegister(0x75)` sends START, the device address in write mode, and the register address.
2. A repeated START follows, with the device address in read mode.
3. One byte is read, the master replies NACK to end the read, and STOP is sent.
4. `main()` prints the byte over UART as `WHO_AM_I: 0x..`.

---

## Building and Flashing

Requires `avr-gcc`, `avr-libc`, and `avrdude`. Set `PORT` in the Makefile to your board's serial port.

```bash
make          # build main.hex
make flash    # upload with avrdude
```

---

## Expected Output

A genuine MPU-6050 returns `0x68` (datasheet default). Clone modules may return a different ID.

---

## Project Structure

```
mpu6050-whoami-i2c-read/
├── src/
│   └── main.c        # WHO_AM_I read and UART output
├── lib/
│   ├── i2c.c         # TWI driver
│   ├── i2c.h
│   ├── uart.c        # UART driver
│   └── uart.h
└── Makefile
```

---

## Future Improvements

* Read accelerometer and gyroscope registers
* Multi-byte burst reads
* Convert raw readings to physical units
* Error codes for each step of the I2C transaction
