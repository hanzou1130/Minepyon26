/*-------------------------------------------------------------------------------------------------
    Layer       : IOD
    Module      : LCD2004
    CPU         : R7F701684 RH850F1KMS-1
    Description : I2C Character Display Driver
-------------------------------------------------------------------------------------------------*/
#ifndef LCD_H
#define LCD_H

/*-------------------------------------------------------------------------------------------------
    include
-------------------------------------------------------------------------------------------------*/
#include "I2C.h"

/*-------------------------------------------------------------------------------------------------
    type
-------------------------------------------------------------------------------------------------*/
typedef struct
{
    I2C            *i2c;
    uint8_t         address7;
    uint8_t         resetPort;
    uint8_t         resetPin;
    uint8_t         backlightOn;
    uint32_t        delayLoop;
    Port            resetPinObj;
    I2C_Result      lastResult;
} LCD2004;

/*-------------------------------------------------------------------------------------------------
    signature
-------------------------------------------------------------------------------------------------*/
void       LCD_InitConfig   ( LCD2004 * const this );
void       LCD_Connect       ( LCD2004 * const this ,
                                  I2C * const i2c );
I2C_Result LCD_Constructor  ( LCD2004 * const this ,
                                  uint8_t address7 ,
                                  uint8_t resetPort ,
                                  uint8_t resetPin );
I2C_Result LCD_Clear        ( LCD2004 * const this );
I2C_Result LCD_SetCursor    ( LCD2004 * const this , uint8_t row , uint8_t col );
I2C_Result LCD_WriteString  ( LCD2004 * const this , const char *text );
I2C_Result LCD_WriteLine16  ( LCD2004 * const this , uint8_t row , const char *text );

#endif
