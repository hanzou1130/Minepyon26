/*-------------------------------------------------------------------------------------------------
    Layer       : MCAL
    Module      : OSTM
    CPU         : R7F701684 RH850F1KMS-1
    Description : OS Timer Driver
-------------------------------------------------------------------------------------------------*/
#ifndef OSTM_H
#define OSTM_H

/*-------------------------------------------------------------------------------------------------
    include
-------------------------------------------------------------------------------------------------*/
#include    <stdint.h>
#include    "TMR.h"
#include    "ICU.h"

/*-------------------------------------------------------------------------------------------------
    define
-------------------------------------------------------------------------------------------------*/
#define OSTM_INSTANCE_MAX  1U

#ifndef OSTM_SOURCE_CLOCK_HZ
#define OSTM_SOURCE_CLOCK_HZ 16000000UL
#endif

#ifndef OSTM_CLOCK_DIVIDER
#define OSTM_CLOCK_DIVIDER  4UL
#endif

#ifndef OSTM_CLOCK_HZ
#define OSTM_CLOCK_HZ      ( OSTM_SOURCE_CLOCK_HZ / OSTM_CLOCK_DIVIDER )
#endif

typedef enum
{
    OSTM_INTERVAL = 0U  ,
    OSTM_FREERUN  = 1U
} OSTM_Mode;

/*-------------------------------------------------------------------------------------------------
    class
-------------------------------------------------------------------------------------------------*/
typedef struct
{
    TMR           base;
    uint8_t       devCh;
    uint16_t      intCh;
    uint32_t      compare;
    OSTM_Mode     mode;
    uint8_t       interruptOnStart;
} OSTM;

/*-------------------------------------------------------------------------------------------------
    signature
-------------------------------------------------------------------------------------------------*/
void     OSTM_Constructor    ( OSTM * const this );
void     OSTM_Destructor     ( OSTM * const this );
void     OSTM_Setup          ( OSTM * const this );
void     OSTM_Start          ( OSTM * const this );
void     OSTM_Stop           ( OSTM * const this );
void     OSTM_SetMode        ( OSTM * const this , OSTM_Mode mode );
void     OSTM_SetInterval    ( OSTM * const this , uint32_t intervalMs );
void     OSTM_SetFreerun     ( OSTM * const this );
uint32_t OSTM_GetCounter     ( OSTM * const this );
uint32_t OSTM_GetCompare     ( OSTM * const this );
void     OSTM_SetCompare     ( OSTM * const this , uint32_t compare );
void     OSTM_SetCallback    ( OSTM * const this , Callback callback );
void     OSTM_HandleInterrupt( OSTM * const this );

#endif
