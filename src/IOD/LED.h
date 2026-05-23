/*-------------------------------------------------------------------------------------------------
    Layer       : IOD
    Module      : LED
    CPU         : R7F701684 RH850F1KMS-1
    Description : LED Driver
-------------------------------------------------------------------------------------------------*/
#ifndef LED_H
#define LED_H

/*-------------------------------------------------------------------------------------------------
    include
-------------------------------------------------------------------------------------------------*/
#include    "PORT.h"

typedef PORT DIO;

static inline void DIO_SetOutput ( DIO * const dio , PORT_Level level )
{
    PORT_SetMode      ( dio , PORT_MODE_GPIO );
    PORT_SetDirection ( dio , PORT_OUTPUT );
    PORT_Write        ( dio , level );
}

static inline void DIO_Write ( DIO * const dio , PORT_Level level )
{
    PORT_Write ( dio , level );
}

/*-------------------------------------------------------------------------------------------------
    class
-------------------------------------------------------------------------------------------------*/
typedef struct
{
    DIO    *dio;
} LED;

/*-------------------------------------------------------------------------------------------------
    signature
-------------------------------------------------------------------------------------------------*/
void       LED_Constructor  ( LED * const this );
void       LED_Destructor   ( LED * const this );
void       LED_Connect      ( LED * const this , DIO * const dio );
void       LED_Disconnect   ( LED * const this );
void       LED_On           ( LED * const this );
void       LED_Off          ( LED * const this );

#endif