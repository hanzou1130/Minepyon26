/*-------------------------------------------------------------------------------------------------
    Layer       : MCAL
    Module      : I2C
    CPU         : R7F701684 RH850F1KMS-1
    Description : I2C Base Class
-------------------------------------------------------------------------------------------------*/
#ifndef I2C_H
#define I2C_H

/*-----------------------------------------------------------------------------
    include
-----------------------------------------------------------------------------*/
#include    <stdint.h>
#include    <stddef.h>

/*-----------------------------------------------------------------------------
    define
-----------------------------------------------------------------------------*/
typedef enum
{
    I2C_RESULT_OK = 0,
    I2C_RESULT_INVALID,
    I2C_RESULT_NOT_READY,
    I2C_RESULT_BUSY,
    I2C_RESULT_NACK,
    I2C_RESULT_TIMEOUT,
    I2C_RESULT_UNSUPPORTED,
    I2C_RESULT_ERROR
} I2C_Result;

/*-----------------------------------------------------------------------------
    VMT
-----------------------------------------------------------------------------*/
typedef struct _I2C I2C;

typedef struct
{
    I2C_Result ( * Open )      ( I2C * const this );
    I2C_Result ( * Close )     ( I2C * const this );
    I2C_Result ( * SetClock )  ( I2C * const this , uint32_t clockHz );
    I2C_Result ( * Write )     ( I2C * const this , const uint8_t *txData , uint16_t txSize , uint8_t issueStop );
    I2C_Result ( * Read )      ( I2C * const this , uint8_t *rxData , uint16_t rxSize , uint8_t issueStop );
    I2C_Result ( * WriteRead ) ( I2C * const this ,
                                 const uint8_t *txData , uint16_t txSize ,
                                 uint8_t *rxData , uint16_t rxSize );
} I2C_Ops;

struct _I2C
{
    uint8_t             channel;
    uint8_t             slaveAddress7;
    uint32_t            clockHz;
    uint32_t            timeoutLoop;
    const I2C_Ops      *ops;
    void               *context;
    uint8_t             opened;
};

/*-----------------------------------------------------------------------------
    signature
-----------------------------------------------------------------------------*/
void       I2C_InitConfig     ( I2C * const this );
I2C_Result I2C_Constructor    ( I2C * const this );
I2C_Result I2C_Destructor     ( I2C * const this );
void       I2C_SetOps         ( I2C * const this , const I2C_Ops *ops , void *context );
void       I2C_SetAddress7    ( I2C * const this , uint8_t address7 );
I2C_Result I2C_SetClock       ( I2C * const this , uint32_t clockHz );
void       I2C_SetTimeoutLoop ( I2C * const this , uint32_t timeoutLoop );
I2C_Result I2C_Write          ( I2C * const this , const uint8_t *txData , uint16_t txSize , uint8_t issueStop );
I2C_Result I2C_Read           ( I2C * const this , uint8_t *rxData , uint16_t rxSize , uint8_t issueStop );
I2C_Result I2C_WriteRead      ( I2C * const this ,
                                const uint8_t *txData , uint16_t txSize ,
                                uint8_t *rxData , uint16_t rxSize );

#include    "I2C_RIIC.h"
#include    "I2C_SW.h"

#endif
