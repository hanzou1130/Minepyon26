/*-------------------------------------------------------------------------------------------------
    Layer       : MCAL
    Module      : I2C_RIIC
    CPU         : R7F701684 RH850F1KMS-1
    Description : RIIC backend for I2C class
-------------------------------------------------------------------------------------------------*/
#ifndef I2C_RIIC_H
#define I2C_RIIC_H

/*-----------------------------------------------------------------------------
    include
-----------------------------------------------------------------------------*/
#include    <stdint.h>
#include    <stddef.h>
#include    "I2C.h"
#include    "PORT.h"

/*-----------------------------------------------------------------------------
    class
-----------------------------------------------------------------------------*/
typedef struct
{
    uint8_t   channel;
    uintptr_t baseAddress;
    uint16_t  irqTi;
    uint16_t  irqEe;
    uint16_t  irqRi;
    uint16_t  irqTei;
    PORT_Pin  scl;
    PORT_Pin  sda;
    uint16_t  delayLoop;
    uint8_t   useSoftwareFallback;
    uint8_t   opened;
} I2C_RIIC;

/*-----------------------------------------------------------------------------
    signature
-----------------------------------------------------------------------------*/
void I2C_RIIC_InitConfig ( I2C_RIIC * const this , uint8_t channel );
void I2C_RIIC_Attach     ( I2C * const i2c , I2C_RIIC * const riic );

#endif
