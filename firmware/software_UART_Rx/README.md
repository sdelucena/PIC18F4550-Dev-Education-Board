# Software UART Reception

**LV62 PIC18F4550 Development and Education Board**

## Description

This application demonstrates asynchronous serial data reception using a software UART implementation on the PIC18F4550.

The Arduino Nano repeatedly transmits the ASCII characters `'0'` through `'9'`. The LV62 receives the data using the external INT1 interrupt and displays the received characters on its ST7920 GLCD.

## Communication Parameters

- Baud rate: 9600 bps
- Data bits: 8
- Parity: None
- Stop bits: 1
- Protocol: 8N1

## Hardware Connections

| LV62 | Arduino Nano |
|---|---|
| RB1 / INT1 (RX) | D1 (TX) |
| GND | GND |

**Note:** The LV62 RS485 transceiver is not used in this example. The Arduino Nano transmits directly to the PIC18F4550 using 5 V logic.

## Firmware Organization

- `software_UART_Rx.c` — software UART reception and application control.
- `glcd.c` — ST7920 GLCD driver implementation.
- `glcd.h` — GLCD driver declarations and pin definitions.

## Reception Features

- INT1 falling-edge start-bit detection.
- Software UART reception, LSB first.
- Stop-bit validation and frame-error rejection.
- Ten-character reception buffer.
- Interrupt-to-main synchronization using a reception-complete flag.
- Display of received characters on the GLCD.

## Development Environment

- MPLAB X IDE v6.20
- XC8 Compiler v3.10
- PIC18F4550
- Arduino Nano
- ST7920 4 × 16 character GLCD

## Important: HID Bootloader

The LV62 board uses a HID bootloader. Before programming the application, configure:

**Project Properties → XC8 Linker → Code Offset = `0x1000`**

## Expected Result

The GLCD displays:

```text
0123456789
```

The Arduino Nano repeatedly transmits the sequence, and the LV62 updates the display after receiving each complete block of ten valid characters.

## Test Documentation

See [`LV62_Software_UART_Rx_Test_v1.0.pdf`](LV62_Software_UART_Rx_Test_v1.0.pdf) for the connection diagram, Arduino transmitter sketch, and experimental results.
