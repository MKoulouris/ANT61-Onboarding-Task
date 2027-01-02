# ANT 61 — Embedded Systems Onboarding Task

Video Demonstration: https://youtu.be/OQgib7h3Hmo

## Overview

This project uses two Arduino microcontrollers to communicate over UART and evaluate mathematical expressions.

- **Arduino A (sender)** transmits a mathematical expression as a newline-terminated string.
- **Arduino B (receiver)** parses and evaluates the expression, then sends a result or error message back over UART.
- An **optional 16×2 LCD** connected to Arduino A displays the expression and the returned response.

The receiver supports addition (`+`), subtraction (`-`), multiplication (`*`), division (`/`), exponentiation (`^`), square roots (`sqrt(...)`), parentheses, decimal numbers, and unary minus. It checks for invalid expressions and mathematical errors such as division by zero.

## Files and configurations

| File | Purpose |
| --- | --- |
| `Receiver.ino` | Firmware for Arduino B; used in both configurations. |
| `Sender.ino` | Firmware for Arduino A **without** an LCD. |
| `Sender_LCD.ino` | Firmware for Arduino A **with** a 16×2 LCD. |

**Why there are different sender files:** The no-LCD version was used to develop and test the UART communication and parser without display hardware. The LCD version adds a user-visible output. **The receiver is the same in both configurations**; the two different sender files are provided so either setup can be reproduced.

## Requirements

**For Tinkercad simulation**
- Autodesk Tinkercad Circuits account
- Two simulated Arduino Uno boards (Tinkercad was used with Unos because it does not provide the Nano model)
- Jumper-wire connections
- Optional breadboard and 16×2 LCD for the LCD configuration

**For physical hardware**
- Two Arduino Nano-compatible ATmega328P boards (5 V)
- Breadboard and jumper wires
- USB cables and a power source for each board
- Arduino IDE, with the appropriate board and port selected
- Optional HD44780-compatible 16×2 LCD
- For the physical LCD contrast circuit: one 10 kΩ resistor and one 1 kΩ resistor or one 10kΩ potentiomater

The LCD sketch uses Arduino's `LiquidCrystal` library.

## UART connections (both configurations)

Connect the two boards as follows:

| Arduino A (sender) | Arduino B (receiver) |
| -- | --|
|     TX (D1)        |       RX (D0)        |
|     RX (D0)        |       TX (D1)        |
|      GND           |        GND           |

The UART connections are **crossed**: TX connects to RX, not TX to TX. Both boards must share a common ground. The sketches use **9600 baud**. Each transmitted expression ends with a newline; the receiver's response also ends with a newline.

**Uploading note:** Because these sketches use the hardware UART pins (D0/D1), disconnect the inter-board TX/RX jumper wires before uploading firmware, then reconnect them after uploading. Make wiring changes with the boards unpowered.

## Option 1: Run in Tinkercad without an LCD

1. Open **Tinkercad → Circuits** and create a new circuit.
2. Add **two Arduino Uno** boards and connect TX → RX, RX → TX, and GND → GND as shown above.
3. Open the code editor for Arduino A, switch to **Text** mode, and paste the contents of `Sender.ino`.
4. Open the code editor for Arduino B and paste `Receiver.ino`.
5. Set the desired expression by changing the `expression` string in the sender code.
6. Start the simulation. Arduino A sends the expression and waits up to two seconds for a response. Arduino B evaluates it and transmits the result or error.

**Important:** The provided no-LCD sender does **not** print the returned response to the Serial Monitor, because printing on `Serial` would also transmit text to Arduino B. To observe the result visually, use the LCD configuration below, or inspect the serial traffic using suitable simulation instrumentation. The no-LCD version is primarily for communication and firmware testing.

## Option 2: Run in Tinkercad with an LCD

1. Start with the same two-board UART setup.
2. Add a **16×2 character LCD** and connect it to Arduino A using the pin table below.
3. Connect the LCD power, ground, contrast, and backlight pins appropriately. In Tinkercad, a potentiometer can be used to adjust LCD contrast.
4. Load `Sender_LCD.ino` on Arduino A and `Receiver.ino` on Arduino B.
5. Start the simulation. The first LCD row shows the expression; the second shows the receiver's response (or `Timeout!` if no complete response arrives within two seconds).

## Option 3: Run on two physical Arduino Nanos

1. Open the sketches in the **Arduino IDE**. Select the correct Nano-compatible board, processor/bootloader option if required, and USB port.
2. With the UART jumper wires disconnected, upload `Receiver.ino` to **Arduino B**.
3. Upload either `Sender.ino` (without LCD) or `Sender_LCD.ino` (with LCD) to **Arduino A**.
4. Disconnect power before wiring. Connect the crossed UART TX/RX lines and common GND according to the UART table.
5. If using the LCD version, connect the LCD as described below.
6. Power both boards, then check the LCD for the expression and returned result. The sender repeats its fixed expression after a two-second delay.

### LCD wiring (Arduino A only)

The sketch initializes the display with `LiquidCrystal lcd(2, 3, 4, 5, 6, 7);` and operates in 4-bit mode.

| LCD pin              | Connect to                                                                         |
| -- | -- |
| 1 — VSS              | GND                                                                                |
| 2 — VDD              | 5 V                                                                                |
| 3 — VO (contrast)    | Contrast voltage (see below)                                                       |
| 4 — RS               | Arduino A D2                                                                       |
| 5 — RW               | GND                                                                                |
| 6 — E                | Arduino A D3                                                                       |
| 11 — D4              | Arduino A D4                                                                       |
| 12 — D5              | Arduino A D5                                                                       |
| 13 — D6              | Arduino A D6                                                                       |
| 14 — D7              | Arduino A D7                                                                       |
| 15 — A (backlight +) | 5 V through an appropriate current-limiting resistor if required by the LCD module |
| 16 — K (backlight −) | GND                                                                                |

LCD pins 7–10 (D0–D3) are unused in 4-bit mode.

**Physical contrast solution used in this project:** A 10 kΩ resistor connects **5 V to VO**, and a 1 kΩ resistor connects **VO to GND**, producing approximately 0.45 V at VO. A suitable potentiometer is an alternative. Check the LCD module's own backlight requirements before powering its backlight.

## Running expressions and interpreting results

To change the expression, edit the `String expression = "...";` line in the selected sender sketch, then upload it again. The supplied sender sketches use a **fixed expression** rather than accepting interactive input.

Example expressions:

| Expression        | Expected result                            |
| -- | -- |
| `2*4`             | `8`                                        |
| `12+6*3-8/2`      | `26`                                       |
| `-sqrt(2+4.25*8)` | `-6`                                       |
| `(2+3)*4`         | `20`                                       |
| `2^3^2`           | `512` (subject to floating-point rounding) |
| `10/0`            | Error                                      |
| `2^`              | Error                                      |

The receiver's current error response is **`Error expression`**. The LCD displays at most **16 characters per row**, so longer expressions or responses are truncated visually. If no complete UART response arrives within two seconds, the LCD sender displays **`Timeout!`**.

## Troubleshooting

- **`Timeout!` on the LCD:** Check that both boards are powered, TX/RX are crossed, GND is shared, both sketches use 9600 baud, and Arduino B is running the receiver firmware.
- **Upload/synchronization errors:** Disconnect the TX/RX wires during uploading, verify the correct USB port and board settings, and reconnect the wires afterward.
- **Solid blocks or unreadable LCD:** Check the contrast connection at VO, LCD power and ground, and the RS/E/data wiring.
- **Unexpected decimal digits:** The Nano uses 32-bit floating-point arithmetic; small rounding errors can occur. The receiver rounds near-integer results for display using a tolerance, which may also round some legitimate fractional results.

## Limitations

- Expressions are hardcoded in the sender firmware and require re-uploading to change.
- The sender waits for a response using a blocking loop, with a two-second timeout.
- The protocol has no checksum, acknowledgement, or retransmission mechanism.
- The LCD displays only 16 characters per row.
- Floating-point precision is limited on the ATmega328P.

For design decisions, development iterations, testing, and further improvements, see the accompanying design document.
