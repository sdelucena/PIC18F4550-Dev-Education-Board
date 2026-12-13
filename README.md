# PIC18F4550 Dev-Education Board

![LV62 PIC18F4550 Dev-Education Board](hardware/board_photos/LV62_Overview_Multiple_Boards.jpg)

This project is a development and education board based on the Microchip PIC18F4550,
designed for both teaching and real firmware development using MPLAB X and the XC8 compiler.

The board provides access to the main peripherals of the PIC18 architecture and is intended
for hands-on learning at register level, without hiding details behind high-level libraries.


## Main Features

- Microcontroller: PIC18F4550
- USB interface (CDC / HID capable)
- Analog-to-Digital Converter (ADC)
- Timers and interrupts
- PWM outputs
- Digital I/O
- On-board clock circuitry
- Regulated power supply
- ICSP programming/debug support


## Firmware

All firmware examples are written in:
- MPLAB X IDE
- XC8 compiler

Each peripheral has a dedicated test project, focused on clarity and didactic value.


### Firmware Examples

The following examples demonstrate the LV62 board's peripherals and user interface:

- [Buzzer](firmware/buzzer/README.md) — simple active-low buzzer control.
- [Relays](firmware/relays/README.md) — control of two onboard relays.
- [Optocoupled Inputs](firmware/optocoupled_inputs/README.md) — isolated 12/24 Vdc digital inputs.
- [4-Digit 7-Segment Display](firmware/4_digit_7seg_display/README.md) — 4-digit display control using four HEF4543 BCD-to-7-segment latch/decoder/drivers.
- [6-Key ADC Keyboard](firmware/6_key_adc_keyboard/README.md) — six-key ADC keyboard with press confirmation and release debounce.
- [4x16 Text-Mode GLCD (ST7920)](firmware/4x16_text_mode_glcd/) — Demonstrates 4-line × 16-character text output on an ST7920 display.
- [CCP1 PWM LED Control](firmware/ccp1_pwm_led_control/) — Demonstrates CCP1 PWM generation on RC2, duty-cycle control, and the LV62 on-board LED indicator.
- [Software UART Transmission](https://github.com/sdelucena/PIC18F4550-Dev-Education-Board/blob/main/firmware/software_UART_Tx/README.md) — demonstrates software UART transmission at 9600 baud, 8N1, using an Arduino Nano as receiver.
- [Software UART Reception](https://github.com/sdelucena/PIC18F4550-Dev-Education-Board/blob/main/firmware/software_UART_Rx/README.md) — demonstrates software UART reception at 9600 baud, 8N1, using INT1 and an ST7920 GLCD.

Each example is a self-contained MPLAB X / XC8 project and is intended to demonstrate one hardware function of the LV62 board.


## Hardware Documentation

- **Block Diagram**
  [LV62_Block_Diagram_v1.0.pdf](hardware/block_diagram/LV62_Block_Diagram_v1.0.pdf)

- **Schematics and Board Functional Diagram**  
  [LV62_Schematics_and_Board_Functional_Diagram_v1.0.pdf](hardware/schematics/LV62_Schematics_and_Board_Functional_Diagram_v1.0.pdf)


## Target Audience

- Engineering and technical students
- Educators
- Embedded systems developers and hobbyists
- Anyone interested in low-level PIC microcontroller programming


## Status

Documentation and firmware examples are being progressively organized and published.


## Author

Samuel Euzedice de Lucena

