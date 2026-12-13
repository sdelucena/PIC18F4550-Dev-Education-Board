/* 
 * File:   
 * Author: 
 * Comments:
 * Revision history: 
 */

#ifndef GLCD_H
#define GLCD_H

#include <xc.h>

#define _XTAL_FREQ 48000000UL

// GLCD control pins
#define GLCD_RST       RE0
#define GLCD_ENABLE    RE1
#define GLCD_RS        RE2

#define CONTROL        0
#define DATA           1

// GLCD functions
void glcdInit(void);
void glcdCommand(unsigned char command);
void glcdData(unsigned char data);
void glcdWriteString(unsigned char lineNumber, const char *string);
void glcdWriteChar(unsigned char lineNumber,
                    unsigned char column,
                    char character);
void glcdClear(void);

void backlightPwmInit(void);

#endif