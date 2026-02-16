/*-------------------------------------------------------------------------------------------------
    Layer       : IOD
    Module      : I2C_CharDisplay
    CPU         : R7F701684 RH850F1KMS-1
    Description : I2C Character Display Driver
-------------------------------------------------------------------------------------------------*/
#ifndef I2C_CHARDISPLAY_H
#define I2C_CHARDISPLAY_H

/*-----------------------------------------------------------------------------
    include
-----------------------------------------------------------------------------*/
#include <stdint.h>
#include "I2C.h"
#include "PORT.h"

/*-----------------------------------------------------------------------------
    type
-----------------------------------------------------------------------------*/
typedef struct
{
    I2C            *i2c;
    uint8_t         address7;
    uint8_t         resetPort;
    uint8_t         resetPin;
    uint8_t         backlightOn;
    uint32_t        delayLoop;
    PORT_Pin        resetPinObj;
    I2C_Result      lastResult;
} IOD_I2C_CharDisplay;

/*-----------------------------------------------------------------------------
    signature
-----------------------------------------------------------------------------*/
void       IOD_I2C_CharDisplay_InitConfig   ( IOD_I2C_CharDisplay * const this );
I2C_Result IOD_I2C_CharDisplay_Constructor  ( IOD_I2C_CharDisplay * const this ,
                                               I2C * const i2c ,
                                               uint8_t address7 ,
                                               uint8_t resetPort ,
                                               uint8_t resetPin );
I2C_Result IOD_I2C_CharDisplay_Clear        ( IOD_I2C_CharDisplay * const this );
I2C_Result IOD_I2C_CharDisplay_SetCursor    ( IOD_I2C_CharDisplay * const this , uint8_t row , uint8_t col );
I2C_Result IOD_I2C_CharDisplay_WriteString  ( IOD_I2C_CharDisplay * const this , const char *text );
I2C_Result IOD_I2C_CharDisplay_WriteLine16  ( IOD_I2C_CharDisplay * const this , uint8_t row , const char *text );

#endif
