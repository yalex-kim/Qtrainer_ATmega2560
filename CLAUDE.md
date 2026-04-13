# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

**Qtrainer_YB** is an embedded C project for the **ATmega2560** microcontroller. It monitors 4 push buttons on Port J and reflects their states on a 16x2 LCD display, while sending press events over UART0.

- **CPU:** ATmega2560 @ 11.0592 MHz (defined in `Config/clock_config.h`)
- **Toolchain:** AVR-GCC 5.4.0
- **IDE:** Atmel Studio 7

## Building

This project is built via **Atmel Studio 7** using the `.cproj` file — there is no standalone Makefile you should invoke directly. The IDE auto-generates makefiles in `Debug/` and `Release/`.

If building from the command line (requires Atmel Studio's AVR-GCC in PATH):

```bash
# Debug build
make -C Debug -f Makefile all

# Release build
make -C Release -f Makefile all
```

Output files (`.elf`, `.hex`, `.eep`, `.lss`) are placed in `Debug/` or `Release/`.

Key compiler flags:
- `-mmcu=atmega2560`
- `-funsigned-char -funsigned-bitfields -fpack-struct -fshort-enums`
- `-O1` (Debug) / `-Og` (Release)

## Architecture

### Hardware I/O Map

| Peripheral | Port | Pins | Notes |
|---|---|---|---|
| Buttons (input) | Port J | PJ0–PJ3 | Internal pull-ups enabled; active-low |
| LCD data/control | Port K | PK0–PK7 | 4-bit mode; defined in `lcd_definitions.h` |
| UART0 | Hardware | TX/RX | 115,200 baud, 8N1 |

### Key Source Files

- **`main.c`** — Application entry point. Polls Port J every 10ms, detects button press/release edges via state comparison, updates the LCD, and sends button number (1–4) over UART.
- **`lcd.c` / `lcd.h`** — Peter Fleury's HD44780 LCD library (4-bit mode). Hardware pin mapping is configured in `lcd_definitions.h`, not in the driver itself.
- **`uart.c` / `uart.h`** — Software UART0 driver using polling (not interrupts). `uart_init()`, `uart_puts()`, `uart_getc()`, `uart_available()`.
- **`atmel_start.c`** — Thin wrapper that calls `system_init()`.
- **`src/driver_init.c`** — Auto-generated HAL init (Atmel START).
- **`include/system.h`** — `mcu_init()`: disables unused peripherals, configures Port J direction and pull-ups.

### Execution Flow

```
main()
 └── atmel_start_init()       # mcu_init() + driver_init()
 └── uart_init(115200)
 └── lcd_init()
 └── Display "Ready ff" on LCD line 0
 └── Loop forever (10ms interval)
      ├── Read PINJ & 0x0F
      ├── Compare with prev_state for edge detection
      ├── On change: update LCD line 1 ('X' = pressed, '-' = released)
      └── On press: send button number over UART
```

### Button State Pattern

Buttons are active-low (pull-up resistors enabled). A logical `0` bit on PINJ means the button is **pressed**.

```c
uint8_t current_state = PINJ & 0x0F;
// bit i == 0 → button i pressed
// bit i == 1 → button i released
```

### LCD Layout

```
Line 0: "Ready ff"
Line 1: [btn1] [btn2] [btn3] [btn4]   ('X' pressed, '-' released)
```

## Configuration

- **CPU frequency:** `Config/clock_config.h` → `#define F_CPU 11059200UL`
- **LCD pinout:** `lcd_definitions.h` (change port/pins here if hardware changes)
- **UART baud rate:** set in `main.c` call to `uart_init()`
