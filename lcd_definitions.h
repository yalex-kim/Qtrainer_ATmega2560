#ifndef LCD_DEFINITIONS_H
#define LCD_DEFINITIONS_H

/*************************************************************************
 * Qtrainer YB Hardware Configuration for Peter Fleury's LCD Library
 *
 * Hardware: ATmega2560 @ 11.0592MHz
 * LCD: YHC1602AR-B-B6WTDW (16x2, HD44780 compatible)
 * Connection: All pins connected to PORTK
 *************************************************************************/

// Include clock configuration for F_CPU definition
#include "Config/clock_config.h"

// Display configuration
#define LCD_LINES           2       // 16x2 LCD
#define LCD_DISP_LENGTH    16       // 16 characters per line
#define LCD_LINE_LENGTH  0x40       // HD44780 standard
#define LCD_START_LINE1  0x00
#define LCD_START_LINE2  0x40
#define LCD_WRAP_LINES      0

// 4-bit IO mode
#define LCD_IO_MODE      1

// All pins on PORTK
#define LCD_PORT         PORTK

// Control pins (all on PORTK)
#define LCD_RS_PORT      PORTK
#define LCD_RS_PIN       0          // PK0 = RS

#define LCD_RW_PORT      PORTK
#define LCD_RW_PIN       1          // PK1 = RW

#define LCD_E_PORT       PORTK
#define LCD_E_PIN        2          // PK2 = E

#define LCD_BL_PORT      PORTK
#define LCD_BL_PIN       3          // PK3 = BL

// Data pins D4-D7 on PK4-PK7
#define LCD_DATA0_PORT   PORTK
#define LCD_DATA0_PIN    4          // PK4 = D4

#define LCD_DATA1_PORT   PORTK
#define LCD_DATA1_PIN    5          // PK5 = D5

#define LCD_DATA2_PORT   PORTK
#define LCD_DATA2_PIN    6          // PK6 = D6

#define LCD_DATA3_PORT   PORTK
#define LCD_DATA3_PIN    7          // PK7 = D7

#endif /* LCD_DEFINITIONS_H */