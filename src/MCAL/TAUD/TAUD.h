/*-------------------------------------------------------------------------------------------------
    Layer       : MCAL
    Module      : TAUD
    CPU         : R7F701684 RH850F1KMS-1
    Description : TAUD Interval Timer Driver
-------------------------------------------------------------------------------------------------*/
#ifndef TAUD_H
#define TAUD_H

/*-------------------------------------------------------------------------------------------------
    include
-------------------------------------------------------------------------------------------------*/
#include    <stdint.h>
#include    "ICU.h"

/*-------------------------------------------------------------------------------------------------
    VMT
-------------------------------------------------------------------------------------------------*/
typedef struct _TAUD TAUD;

struct _TAUD
{
    uint8_t channel;
    uint8_t clock;
    uint16_t reload;
    uint16_t cmor;
    uint16_t cmur;
    Callback callback;
};

/*-------------------------------------------------------------------------------------------------
    signature
-------------------------------------------------------------------------------------------------*/
void     TAUD_InitConfig               ( TAUD * const this );
void     TAUD_Constructor              ( TAUD * const this );
void     TAUD_Destructor               ( TAUD * const this );
void     TAUD_Start                    ( TAUD * const this );
void     TAUD_Stop                     ( TAUD * const this );
uint16_t TAUD_GetCounter               ( TAUD * const this );
uint16_t TAUD_GetReload                ( TAUD * const this );
void     TAUD_SetReload                ( TAUD * const this , uint16_t reload );
void     TAUD_SetMode                  ( TAUD * const this , uint16_t cmor , uint16_t cmur );
uint8_t  TAUD_IsRunning                ( TAUD * const this );
void     TAUD_SetCallback              ( TAUD * const this , Callback callback );
void     TAUD_HandleInterrupt          ( TAUD * const this );

#endif
