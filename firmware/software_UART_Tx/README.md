# Software UART Transmission

**LV62 PIC18F4550 Development and Education Board**

## Description

This application demonstrates asynchronous serial data transmission using a software UART implementation on the PIC18F4550.

The LV62 transmits the ASCII characters `'0'` through `'9'`, followed by carriage return (`'\r'`) and line feed (`'\n'`), repeatedly.

An Arduino Nano receives the transmitted data and displays it in the Arduino IDE Serial Monitor.

## Communication Parameters

- Baud rate: 9600 bps
- Data bits: 8
- Parity: None
- Stop bits: 1
- Protocol: 8N1

## Hardware Connections

| LV62 | Arduino Nano |
|---|---|
| RA5 (TX) | D0 (RX) |
| GND | GND |

**Note:** The LV62 RS485 transceiver is not used in this example. The PIC transmits directly to the Arduino Nano using 5 V logic.

## Development Environment

- MPLAB X IDE v6.20
- XC8 Compiler v3.10
- PIC18F4550
- Arduino Nano

## Important: HID Bootloader

The LV62 board uses a HID bootloader. Before programming the application, configure:

**Project Properties → XC8 Linker → Code Offset = `0x1000`**

## Expected Result

The Arduino Nano Serial Monitor repeatedly displays:

```text
0123456789
0123456789
0123456789
```

## Test Documentation

See [`documentation/LV62_Software_UART_Tx_Test_v1.0.pdf`](documentation/LV62_Software_UART_Tx_Test_v1.0.pdf) for the connection diagram, Arduino receiver sketch, and experimental results.
