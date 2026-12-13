/* 
 * File:   software_UART_Rx.c
 * Author: Samuel
 * 
 * LV62 PIC18F4550 Dev-Education Board
 *
 * Demonstration of the software UART receiver.
 *
 *
 * 
 * MPLAB X IDE v6.20
 * XC8 (v3.10)
 * 
 * Created on December 12, 2026.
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
#include "glcd.h"

//----------------------------------------------------------------------------//
// DEFINES
//----------------------------------------------------------------------------//

#undef _XTAL_FREQ
#define _XTAL_FREQ 48000000UL

#define rxPin RB1
        
#define RX_DIRECTION 1          // Rx (input) pin direction.


//----------------------------------------------------------------------------//
// FUNCTION DECLARATIONS
//----------------------------------------------------------------------------//

void rs485_init();
unsigned char rs485rx();
void highISR();


#define RX_BUFFER_SIZE 10
volatile unsigned char receivedByte;
volatile unsigned char rxBuffer[RX_BUFFER_SIZE];
volatile unsigned char rxCount = 0;

volatile unsigned char rxComplete = 0;
volatile unsigned char frameError = 0;

//----------------------------------------------------------------------------//
// MAIN
//----------------------------------------------------------------------------//
/*
 The correct architecture is:
 
    INT1 detects the start bit -> ISR calls rs485rx()
 
    -> Store received byte in a buffer -> Main loop updates the GLCD
 
 
 ISR: receives each character, stores it in the buffer, and increments rxCount.

 Main: waits until the buffer contains ten characters, then displays them on the GLCD.
*/

int main(void){
    
    glcdInit();
    
    glcdClear();
    
    rs485_init();
    
    // -----------------------------------
  
    while(1)
    {
        if(rxComplete)
        {
            INT1IE = 0;

            glcdClear();

            for(unsigned char i = 0; i < RX_BUFFER_SIZE; i++)
            {
                glcdWriteChar(1, i, rxBuffer[i]);
            }

            rxCount = 0;
            rxComplete = 0;

            INT1IF = 0;
            INT1IE = 1;
        }
    }
      
    // ------------------------------------
    return 0;
}


////////////////////////////////////////////////////////////////////////////////
// OBS: Please, insert 3 mini-jumpers on connector J6.                        //
//////////////////////////////////////////////////////////////////////////////// 
void rs485_init(){
    
    ADCON1 = 0x0F;                  // Configure all analog inputs as digital.
    
    //TRISAbits.uartDirectionPin = 0; // Port direction control bit (1: Tx; 0: Rx). 
    //TRISAbits.txPin = TX_DIRECTION;
    TRISBbits.rxPin = RX_DIRECTION; // RB1/INT1 as input.
    
    //uartDirectionPin = RX_DIRECTION;    // RA4
    //txPin = 1;                          // RA5 (idle).
    
    // === INT1 interrupt initialization:
   
    TRISBbits.rxPin = 1;      // Set RB1 (INT1) as digital input
    INTCON2bits.INTEDG1 = 0;  // 1 = Rising edge, 0 = Falling edge
    
    RCONbits.IPEN = 1;        // Enable interrupt priority levels
    INTCON3bits.INT1IP = 1;   // Set INT1 to High Priority
    
    INTCON3bits.INT1IF = 0;   // Clear INT1 interrupt flag
    INTCON3bits.INT1IE = 1;   // Enable INT1 external interrupt
    
    INTCONbits.GIEH = 1;      // Enable all high-priority interrupts
    //INTCONbits.GIEL = 1;      // Enable all low-priority interrupts (if used)
    
    RCONbits.IPEN = 1;          // Enable priority levels.
    INTCON3bits.INT1IP = 1;     // Assign high priority to INT1.
    
    /// GIE = 1;      
}
// void rs485_init()                                                          //    
//////////////////////////////////////////////////////////////////////////////// 


////////////////////////////////////////////////////////////////////////////////
//  Assumes that the falling edge on INT1 pin triggers the ISR, i.e., a start //
//  bit is detected. Then, the ISR reads 8 data bits and the stop bit.        //
//  Parity bit is not used. Bit rate is fixed at 9600 bps (bit duration =     //
//  104,1 us.                                                                 //
////////////////////////////////////////////////////////////////////////////////  
unsigned char rs485rx(void)
{
    unsigned char rxData = 0;
    unsigned char rj;
    unsigned char rxMask = 0x01;

    frameError = 0;

    __delay_us(52);             // To align with middle of start bit.  

    for(rj = 0; rj < 8; rj++)
    {
        __delay_us(104);        // 1 bit duration. 

        if(rxPin == 1)
            rxData |= rxMask;

        rxMask <<= 1;
    }

    __delay_us(104);

    if(rxPin == 0)
        frameError = 1;

    return rxData;
}
// unsigned char rs485rx()                                                    //    
//////////////////////////////////////////////////////////////////////////////// 


////////////////////////////////////////////////////////////////////////////////
// Validate an interrupt event at the beginning of ISR not only by the        //
//   interrupt flag but also with the enable flag, because interrupt flags    //
//   are set by hardware events even when they are not enabled by their own   //
//   interrupt enable bits.                                                   //
//                                                                            //
//--------------------------------------------------------------------------
//  INTERRUPÇAO EXT INT1:                                                 //
//--------------------------------------------------------------------------                                                             //
// This ISR lê os bits que chegam ao pino RB1, provenientes   //
//     da RS483. Também verifica se houve error de enquadramento e sobre- // 
//     -escrita.                                                          // 
//     Os parâmetros do protocolo são: 8 bits, 9600 bps, sem paridade, 1  //
//     bit de parada.                                                     //
//------------------------------------------------------------------------//

//void __interrupt(high_priority) highISR(void){
//    
//    unsigned char x, ix, ij, rxMask, stopBit;
//    
//    if(INT1IF && INT1IE)
//    {
//        INT1IE = 0;
//
//        receivedByte = rs485rx();
//
//        INT1IF = 0;
//        INT1IE = 1;
//    }
//    
    
//    if(INT1IF && INT1IE) {
// 
//        INT1IE = 0;       
//        
//        ix = 0b00000000;
//        rxMask = 0b00000001;
//        
//        __delay_us(52);             // Align reading with start bit midpoint.
//        
//        for(ij = 0; ij < 8; ij++){  // Receive 8 bits: b0 to b7.
//            
//            __delay_us(104);        // Align reading with the midpoint of next bit.
//            
//            if(rxPin == 1) x = x | rxMask;
//            
//            rxMask = rxMask << 1;    
//        }
//        
//        __delay_us(104);
//         
//        stopBit = rxPin;
//        
//        GIEH =1;        // Prepare for reception of next character.
//        INT1IE = 1;
//        INT1IF = 0;   
//        
//    }
//}    
// ISR INT1                                                                   //
////////////////////////////////////////////////////////////////////////////////

/*
The ISR is responsible for receiving and storing each character.
Notice that the ISR sets rxComplete only after receiving all ten characters.

Valid frame: store the character.
Invalid frame: discard the character.
No retransmission request yet.
*/

void __interrupt(high_priority) highISR(void)
{
    if(INT1IF && INT1IE)
    {
        INT1IE = 0;

        receivedByte = rs485rx();

        if(!frameError && rxCount < RX_BUFFER_SIZE)
        {
            rxBuffer[rxCount] = receivedByte;
            rxCount++;

            if(rxCount == RX_BUFFER_SIZE)
            rxComplete = 1;
        }

        INT1IF = 0;
        INT1IE = 1;
    }
}
// ISR INT1                                                                   //
////////////////////////////////////////////////////////////////////////////////