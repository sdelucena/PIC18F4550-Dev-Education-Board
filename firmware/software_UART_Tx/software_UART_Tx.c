/*
 * File:   software_UART_Tx.c
 * Author: Samuel
 *
 * LV62 PIC18F4550 Dev-Education Board
 *
 * MPLAB X IDE v6.20
 * XC8 v3.10
 *
 * Demonstration of software UART transmission.
 * Uses an Arduino Nano as the UART receiver (D0 = Rx).
 *
 * Transmits ASCII characters '0' to '9', followed by
 * carriage return ('\r') and line feed ('\n'), repeatedly.
 *
 * The Arduino Nano displays the received data in its
 * Serial Monitor.
 *
 * Communication protocol: 9600 baud, 8N1.
 *
 * Created on 10 December 2026.
 */


//----------------------------------------------------------------------------//
// CONFIGURATION
//----------------------------------------------------------------------------//

//   HID BOOTLOADER: Before programming this application, set 'File' / 'Project 
//   Properties' / 'XC8 Linker' / 'Option categories' / 'Additional options'
//   / 'Codeoffset' 0x1000

#pragma config PBADEN = OFF


//----------------------------------------------------------------------------//
// INCLUDES
//----------------------------------------------------------------------------//

#include <xc.h>


//----------------------------------------------------------------------------//
// DEFINES
//----------------------------------------------------------------------------//

#undef _XTAL_FREQ
#define _XTAL_FREQ 48000000UL

#define txPin LATA5  // = 1; // RA5

#define TX_DIRECTION 0         // Tx (output) pin direction.


//----------------------------------------------------------------------------//
// FUNCTION DECLARATIONS
//----------------------------------------------------------------------------//

void rs485tx(unsigned char tx);

void main(void){ 

    ADCON1 = 0x0F;                  // Configure all analog inputs as digital.
    
    TRISAbits.RA5 = TX_DIRECTION;
    
    txPin = 1;                      // Tx (RA5) idle. 
    
    char j= '0';   // 0 in ASCII. 
    
    while(1){
        
        rs485tx(j++);
          
        if(j > '9')
        {
            j = '0';

            rs485tx('\r');
            rs485tx('\n');
        }
        
        __delay_ms(10);
    }
}


////////////////////////////////////////////////////////////////////////////////
// Transmission of a character using a software UART implementation.
// Protocol: 9600 bps, 8 data bits, no parity, 1 stop bit.
// RA5 is the TX output pin. Its idle state is HIGH.
////////////////////////////////////////////////////////////////////////////////
void rs485tx(unsigned char tx){

    unsigned char txData; 
    unsigned char txMask = 0b00000001;
    
    txData = tx;
        
    txPin = 0;          // Start Bit.
    __delay_us(104);    // 9600 bps => T = 104,1 us
        
    for(char x=0; x < 8; x++){
        
        if( (txData & txMask) == 0)
            txPin = 0;
            
        else txPin = 1;
            
        __delay_us(104);
            
        txMask = txMask << 1;   // Prepare mask for the next bit.
    }    
            
    txPin = 1;                  // Stop bit.
    __delay_us(104);
        
    txPin = 1;                  // Line idle for at least 1 bit duration.
    __delay_us(104);
         
}
// void rs485tx(unsigned char tx)                                             //    
////////////////////////////////////////////////////////////////////////////////
