MCU     = atmega328p
F_CPU   = 16000000UL
PORT    = COM3
BAUD    = 115200

CC      = avr-gcc
OBJCOPY = avr-objcopy
CFLAGS  = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -Ilib

SRC = src/main.c lib/uart.c lib/i2c.c lib/ssd1306.c

all: main.hex

main.elf: $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o main.elf

main.hex: main.elf
	$(OBJCOPY) -O ihex -R .eeprom main.elf main.hex

flash: main.hex
	avrdude -c arduino -p $(MCU) -P $(PORT) -b $(BAUD) -U flash:w:main.hex:i
clean:
	del -f main.elf main.hex