# STM32L4 Bare-Metal Peripheral CLI (Kameleon)

A bare-metal C firmware project for the **Kameleon** educational board (**STM32L4**) providing a two-level serial CLI menu over **LPUART1** to control onboard LEDs, an RGB LED, a 4-digit 7-segment display, and a 5-way joystick.

## Features

* **Register-level peripheral access:** direct manipulation of `GPIO`, `RCC`, `PWR`, `TIM6`, and `LPUART1` registers without HAL/LL libraries (`GPIO_helpers.c`, `LPUART_helpers.c`)

* **Serial CLI menu (`LPUART1`):** interactive two-level command interface with character echo, automatic uppercase conversion, and newline-terminated parsing (`\r` or `\n`)

* **LED & RGB control:** set, clear, toggle, blink (5 cycles), and query status for 8 single-color LEDs (`0–7`) and an RGB LED (`R`, `G`, `B`)

* **4-digit 7-segment display:** time-multiplexed counter display (`0–9999`) with CLI read/write commands

* **5-way joystick:** read individual directions (`L`, `R`, `U`, `D`, `C`) or `ALL` at once (active-low inputs with internal pull-ups)

* **LPUART diagnostics:** query the current `LPUART1` baud rate, word length, and parity settings straight from peripheral registers

## How it works

After startup, `GPIO_init_all()` enables `VddIO2` power for `GPIOG` (`PWR_CR2_IOSV`), initializes GPIO pins for LEDs, RGB, 7-segment display, and joystick, configures `TIM6` in One-Pulse Mode (`OPM`), and sets up `LPUART1` at `115200` bps (`8N1`).

* **Superloop (`main.c`):** waits for `TIM6` update flag (`delay_OPM()`), polls `LPUART1` for incoming bytes (`read_input()`), updates non-blocking LED blink timers (`blinking_menager()`), and switches the active 7-segment digit (`display_counter()`).

* **Two-level CLI (`process_command()`):** starts at `level == 0`, where you select a subsystem (`LED`, `7LED`, `JOY`, or `LPUART`). Inside a subsystem (`level == 1`), you issue commands or enter `POWROT` to return to the top level.

* **LPUART1 (`LPUART_helpers.c`):** maps `PC0` and `PC1` to alternate function `AF8`, calculates `BRR` using `(256ULL * FCK) / bps` with `FCK = 4000000ULL`, and polls `TXE`/`RXNE` flags.

## CLI Usage

Connect to the board's serial port at **115200 bps, 8 data bits, no parity, 1 stop bit (8N1)**. Enter a section name first, then send commands inside it:

| Section | Command | Description | 
| ----- | ----- | ----- | 
| `LED` | `SET <0-7\|R\|G\|B>` | Turn the selected LED on | 
| `LED` | `CLEAR <0-7\|R\|G\|B>` | Turn the selected LED off | 
| `LED` | `TOGGLE <0-7\|R\|G\|B>` | Toggle the selected LED | 
| `LED` | `BLINK <0-7\|R\|G\|B>` | Blink the selected LED 5 times | 
| `LED` | `STATUS <0-7\|R\|G\|B>` | Print `On` or `Off` | 
| `7LED` | `DISPLAY <value>` | Set the displayed value (`0–9999`) | 
| `7LED` | `READ` | Print the current counter value | 
| `JOY` | `READ <L\|R\|U\|D\|C\|ALL>` | Print joystick button state (`On` / `Off`) | 
| `LPUART` | `STATUS` | Print speed, data bits, and parity settings | 
| *(any)* | `POWROT` | Return to the main menu level | 

## Requirements

* STM32L4 target microcontroller (Kameleon board, 4 MHz clock assumed by `SYSTEM_CLOCK_RATE` and `FCK`)

* ARM GCC toolchain (`arm-none-eabi-gcc`) or STM32CubeIDE

* Board startup file and linker script (not included in this repository)

* Serial terminal (e.g., PuTTY, Tera Term, `minicom`, or `screen`)

## Build and run

Add `main.c`, `GPIO_helpers.c`, `GPIO_helpers.h`, `LPUART_helpers.c`, and `LPUART_helpers.h` to your STM32L4 project (e.g., in STM32CubeIDE or a CMake/Makefile setup with your startup and linker files), build the firmware, flash it to the board, and open a serial terminal at `115200` baud.

On reset, the board sends:

```
Menu, Crist0f

```

## Known limitations

* `7LED DISPLAY` checks only the first character of the value (`'0'`–`'9'`).

* `LPUART1` RX/TX uses blocking/polling flags rather than interrupts or DMA.

* Minor identifier typos exist in the current source (`blinking_menager`, `cout_led_delay`, `cout_blinks`, `"Upp: "`).