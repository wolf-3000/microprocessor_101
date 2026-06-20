# AVR Timer1 CTC Blink — 1 Hz Square Wave on PD2

A minimal bare-metal AVR example that blinks an LED at **1 Hz** using **Timer1** in **CTC (Clear Timer on Compare)** mode with an interrupt. No `delay()` — the timer handles the timing in hardware.

> Target: ATmega328P (Arduino Uno/Nano) @ 16 MHz

---

## What it does

- Toggles **PD2** (Arduino digital pin **2**) at exactly **1 Hz** (500 ms on, 500 ms off).
- The CPU is free to do other work in `loop()` — the blink is fully interrupt-driven.

---

## Wiring

Connect an LED (with a 220 Ω resistor) to **PD2** and **GND**.

```
PD2 (pin 2) ───[220 Ω]───►|─── GND
```
## Picture
<img width="1280" height="1280" alt="WhatsApp Image 2026-06-20 at 04 38 27" src="https://github.com/user-attachments/assets/67326ad3-22da-4552-a852-aba3992f72dd" />

---


## How it works (brief)

| Setting | Value | Result |
|---------|-------|--------|
| Clock | 16 MHz | System crystal |
| Prescaler | 256 | Timer clock = 62.5 kHz |
| `OCR1A` | 31249 | Interrupt fires every 31 250 ticks = 2 Hz |
| ISR action | Toggle PD2 | 2 Hz ÷ 2 = **1 Hz** square wave |

In CTC mode, the timer counts up to `OCR1A`, resets to 0, and fires an interrupt. The ISR toggles the pin, giving a clean 50 % duty cycle.

---

**Arduino IDE:** Open as a `.ino`, select **Arduino Uno**, upload.



## License

MIT
