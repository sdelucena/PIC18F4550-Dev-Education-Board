/*
 * File:   glcd.c
 * Author: Samuel
 *
 * XC8 (v3.10)
 * 
 * MPLAB X v6.20
 * 
 * Created on 30 de Novembro de 2026, 11:04
 */

#include "glcd.h"
#include <xc.h>


static char glcdBuffer[4][16];

////////////////////////////////////////////////////////////////////////////////
// Send a command to the GLCD over the 4-bit data bus.                         //
// In 4-bit mode, each byte is sent as a high nibble followed by a low nibble. //
// PIC RD3-RD0 connect to the GLCD D7-D4 inputs.                               //
////////////////////////////////////////////////////////////////////////////////
void glcdCommand(unsigned char command){

    unsigned char gctemp1uc,gctemp2uc;

    gctemp1uc = command;
    gctemp2uc = command;

    // Write the high nibble:
    GLCD_RS = CONTROL;
    __delay_us(20);                 // Allow the register-select signal to settle.

    gctemp1uc = gctemp1uc & 0xF0;
    gctemp1uc = gctemp1uc>>4;       // The nibble is placed on PIC PORTD bits RD3-RD0.

    GLCD_ENABLE = 1;
    PORTD = gctemp1uc;
    __delay_us(5);                  // Enable pulse width.
    GLCD_ENABLE = 0;
    __delay_us(5);
    
    // Write the low nibble:
    gctemp2uc = gctemp2uc & 0x0F;   // The nibble is placed on PIC PORTD bits RD3-RD0.

    GLCD_ENABLE = 1;
    PORTD = gctemp2uc;
    __delay_us(5);                  // Enable pulse width.
    GLCD_ENABLE = 0;
    __delay_us(5);
}
////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////
// Send a data byte to the GLCD over the 4-bit parallel bus.                  //
//                                                                            //
// In 4-bit mode, each byte is sent as a high nibble followed by a low nibble. //
// PIC RD3-RD0 connect to the GLCD D7-D4 inputs.                               //
////////////////////////////////////////////////////////////////////////////////
void glcdData(unsigned char data){

    unsigned char gdtemp1uc,gdtemp2uc;

    gdtemp1uc = data;
    gdtemp2uc = data;

    // Write the high nibble:
    GLCD_RS = DATA;
    __delay_us(20);                 // Allow the register-select signal to settle.

    gdtemp1uc = gdtemp1uc & 0xF0;
    gdtemp1uc = gdtemp1uc>>4;       // The nibble is placed on PIC PORTD bits RD3-RD0.

    GLCD_ENABLE = 1;
    PORTD = gdtemp1uc;
    __delay_us(5);                  // Enable pulse width.
    GLCD_ENABLE = 0;
    __delay_us(5);                  // Data hold time.

    // Write the low nibble:
    gdtemp2uc = gdtemp2uc & 0x0F;   // The nibble is placed on PIC PORTD bits RD3-RD0.

    GLCD_ENABLE = 1;
    PORTD = gdtemp2uc;
    __delay_us(5);                  // Enable pulse width.
    GLCD_ENABLE = 0;
    __delay_us(5);                  // Data hold time.
}
////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////
// Write a null-terminated string to a selected display line.                 //
// The function writes up to 16 characters and pads shorter strings with spaces.//
// ST7920 text-mode DDRAM addresses select the four display lines.              //
////////////////////////////////////////////////////////////////////////////////

void glcdWriteString(unsigned char lineNumber, const char *string)
{
    unsigned char lineIndex;
    unsigned char address;
    unsigned char w;

    switch(lineNumber) {
        case 1: lineIndex = 0; address = 0x80; break;
        case 2: lineIndex = 1; address = 0x90; break;
        case 3: lineIndex = 2; address = 0x88; break;
        case 4: lineIndex = 3; address = 0x98; break;
        default: return;
    }

    // Update the software buffer.
    for(w = 0; w < 16; w++) {
        if(string[w] != '\0') {
            glcdBuffer[lineIndex][w] = string[w];
        }
        else {
            break;
        }
    }

    while(w < 16) {
        glcdBuffer[lineIndex][w] = ' ';
        w++;
    }

    // Write the complete line to the GLCD.
    glcdCommand(address);

    for(w = 0; w < 16; w++) {
        glcdData(glcdBuffer[lineIndex][w]);
    }
}
////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////
// Initialize the ST7920 controller for 4-bit text mode.                      //
////////////////////////////////////////////////////////////////////////////////
void glcdInit(void){

    // Initialize the ST7920 controller.

    unsigned char row, column;

    // Initialize the software display buffer.
    for(row = 0; row < 4; row++) {
        for(column = 0; column < 16; column++) {
            glcdBuffer[row][column] = ' ';
        }
    }
    
    
    ADCON1 = 0x0F;         // Configure all analog inputs as digital.
    TRISD = 0x00;          // GLCD data bus: outputs.

    TRISEbits.RE0 = 0;     // GLCD reset: output.
    TRISEbits.RE1 = 0;     // GLCD enable: output.
    TRISEbits.RE2 = 0;     // GLCD register select: output.
    
    GLCD_ENABLE = 0;
    __delay_ms(100);
    
    GLCD_RST = 0;            // Assert GLCD reset.
    __delay_ms(80);          // Allow the required startup time for 4-bit interfacing.
    GLCD_RST = 1;

    __delay_ms(50);          // Allow the controller to complete its startup sequence.

    glcdCommand(0b00100000); // Function Set: 4-bit interface, basic instruction set.
    __delay_us(200);         // Wait for the controller to process the instruction.

    glcdCommand(0b00100000); // Function Set: 4-bit interface, basic instruction set.
    __delay_us(200);         // Wait for the controller to process the instruction.

    glcdCommand(0b00001100); // Display Control: display on, cursor off, and cursor blink off.
    __delay_us(200);         // Wait for the controller to process the instruction.

    glcdCommand(0b00000001); // Clear the display.
    __delay_ms(20);          // Clear-display commands require a longer delay.

    glcdCommand(0b00000110); // Entry Mode: increment the address; do not shift the display.
    __delay_us(200);         // Wait for the controller to process the instruction.

    glcdCommand(0b00000010); // Return Home moves the cursor to the origin.

    backlightPwmInit();      // Turn on the GLCD backlight at near-maximum brightness.
}
////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////
// Configure CCP2 PWM to control the GLCD backlight brightness.               //
////////////////////////////////////////////////////////////////////////////////
void backlightPwmInit(void){

    PR2 = 0xFF;             // Set the PWM period register.
    CCPR2L = 0xF0;          // Set the backlight duty cycle near maximum.
    TRISCbits.RC1 = 0;      // Configure RC1/CCP2 as an output.
    T2CON = 0b00000010;     // Configure Timer2 prescaler; keep Timer2 off initially.
    TMR2ON = 1;
    CCP2CON = 0b00111100;   // Select PWM mode and set the duty-cycle LSBs.
}
////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////
void glcdClear(void) {
    unsigned char row, column;

    glcdCommand(0x01);
    __delay_ms(20);

    // Clear the software display buffer.
    for(row = 0; row < 4; row++) {
        for(column = 0; column < 16; column++) {
            glcdBuffer[row][column] = ' ';
        }
    }
}
////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////
void glcdWriteChar(unsigned char lineNumber,
                   unsigned char column,
                   char character)
{
    unsigned char lineIndex;
    unsigned char address;
    unsigned char pairColumn;

    switch(lineNumber) {
        case 1: lineIndex = 0; address = 0x80; break;
        case 2: lineIndex = 1; address = 0x90; break;
        case 3: lineIndex = 2; address = 0x88; break;
        case 4: lineIndex = 3; address = 0x98; break;
        default: return;
    }

    if(column > 15) return;

    // Update the requested character.
    glcdBuffer[lineIndex][column] = character;

    // Find the beginning of its two-character DDRAM pair.
    pairColumn = column & 0xFE;

    // Select the corresponding DDRAM address.
    glcdCommand(address + (pairColumn / 2));

    // Write both characters, preserving the neighbor.
    glcdData(glcdBuffer[lineIndex][pairColumn]);
    glcdData(glcdBuffer[lineIndex][pairColumn + 1]);
}
////////////////////////////////////////////////////////////////////////////////