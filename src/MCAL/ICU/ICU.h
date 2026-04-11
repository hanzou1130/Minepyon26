/*-------------------------------------------------------------------------------------------------
    Layer       : MCAL
    Module      : ICU
    CPU         : R7F701684 RH850F1KMS-1
    Description : Interrupt Control Unit Driver
-------------------------------------------------------------------------------------------------*/
#ifndef ICU_H
#define ICU_H

/*-------------------------------------------------------------------------------------------------
    include
-------------------------------------------------------------------------------------------------*/
#include <stdint.h>

/*-------------------------------------------------------------------------------------------------
    define
-------------------------------------------------------------------------------------------------*/
#define ICU_CHANNEL_MAX  358U

typedef void ( * Callback ) ( void );

typedef enum
{
    ICU_EXT_SENSE_DISABLE      = 0U,
    ICU_EXT_SENSE_RISING_EDGE  = 1U,
    ICU_EXT_SENSE_FALLING_EDGE = 2U,
    ICU_EXT_SENSE_BOTH_EDGE    = 3U,
    ICU_EXT_SENSE_LOW_LEVEL    = 4U,
    ICU_EXT_SENSE_HIGH_LEVEL   = 5U
} ICU_ExternalSense;

/*-------------------------------------------------------------------------------------------------
    register
-------------------------------------------------------------------------------------------------*/
typedef struct
{
    uint16_t PR     : 4;
    uint16_t        : 2;
    uint16_t TB     : 1;
    uint16_t MK     : 1;
    uint16_t        : 4;
    uint16_t RF     : 1;
    uint16_t        : 2;
    uint16_t CT     : 1;
} ICxxx;

/*-------------------------------------------------------------------------------------------------
    VMT
-------------------------------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------------------------------
    signature
-------------------------------------------------------------------------------------------------*/
void     ICU_Constructor      ( void );
void     ICU_SetCallback      ( uint16_t channel , Callback callback );
void     ICU_Enable           ( uint16_t channel );
void     ICU_Disable          ( uint16_t channel );
void     ICU_ClrRF            ( uint16_t channel );
void     ICU_SetRF            ( uint16_t channel );
void     ICU_Handler          ( uint16_t channel );
void     ICU_SetExternalSense ( uint8_t intpChannel , ICU_ExternalSense sense );
uint8_t  ICU_GetExternalSenseRaw ( uint8_t intpChannel );
void     TrapHandler          ( void );
void     TrapHandler_EI       ( void );

extern volatile uint16_t ICU_DiagLastChannel;
extern volatile uint32_t ICU_DiagHitCount;

#endif
