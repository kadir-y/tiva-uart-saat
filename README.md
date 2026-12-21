# tiva-uart-clock – Digital Clock Set over UART (TM4C123)

Adds **UART0** serial communication to the timer-interrupt clock from [tiva-timer-clock](https://github.com/kadir-y/tiva-timer-clock). The time can be set and text can be sent to the LCD from the PC serial port application (or any serial terminal).

![Tiva C LaunchPad showing text and time received over UART on a 16x2 LCD](docs/hardware.jpg)

*Running on the board: line 1 shows `From PC` (sent with `*From PC=`), line 2 shows the clock set from the PC.*

## What it does

- Timer0A fires an interrupt every second; the time is shown on line 2 of the LCD.
- UART0 (PA0 = RX, PA1 = TX, the LaunchPad's USB virtual COM port) listens at **9600 baud, 8N1**; every received character is echoed back.

## Serial command protocol

| Command | Example | Effect |
|---------|---------|--------|
| `!HH:MM:SS=` | `!12:34:56=` | Sets the time (timer is reloaded) |
| `*text=` | `*Hello=` | Writes the text to line 1 of the LCD |

PC-side application: [tiva-serial-port-gui](https://github.com/kadir-y/tiva-serial-port-gui) (SharpDevelop / C# WinForms).

## LCD wiring (16x2, 4-bit mode)

| LCD | TM4C123 |
|-----|---------|
| RS  | PB0 |
| E   | PB1 |
| D4  | PB4 |
| D5  | PB5 |
| D6  | PB6 |
| D7  | PB7 |
| RW  | GND |

## Files

| File | Description |
|------|-------------|
| `main.c` | Main program |
| `lcd.c` / `lcd.h` | 4-bit HD44780 LCD driver (`LCD_Init`, `LCD_Print`, `LCD_GoTo`, `LCD_Clear`, scrolling text) |
| `lib.c` / `lib.h` | Delay helpers (`delay_ms`, `delay_us`) |
| `tm4c123gh6pm_startup_ccs.c` | Startup code and interrupt vector table |
| `tm4c123gh6pm.cmd` | Linker command file |
| `targetConfigs/` | Target / debug connection settings |

## Requirements

- **Board:** Texas Instruments Tiva C LaunchPad (EK-TM4C123GXL, TM4C123GH6PM)
- **IDE:** Code Composer Studio 12.8 (TI ARM compiler 20.2.7.LTS)
- **Library:** TivaWare C Series 2.2.0.295 (`C:\ti\TivaWare_C_Series-2.2.0.295`)

## Build and run

1. Clone the repository: `git clone <repo-url>`
2. In CCS, import the folder with **File → Import → Code Composer Studio → CCS Projects**.
3. If TivaWare is installed somewhere else, update the *Include Options* and *File Search Path* entries in the project properties.
4. Build with **Build** (Ctrl+B), then flash the board with **Debug** (F11).
