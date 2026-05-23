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
#include <stdint.h>

/*-------------------------------------------------------------------------------------------------
    define
-------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------
    type
-------------------------------------------------------------------------------------------------*/
typedef enum
{
    OSTM_MODE_INTERVAL    = 0x00U,
    OSTM_MODE_FREE_RUNNING = 0x02U
} OSTM_Mode;

typedef struct
{
    uint8_t unit;
} OSTM;

/*-------------------------------------------------------------------------------------------------
    signature
-------------------------------------------------------------------------------------------------*/
void     OSTM_Constructor ( OSTM * const this );
void     OSTM_SetCompare  ( const OSTM * const this , uint32_t compare );
void     OSTM_SetMode     ( const OSTM * const this , OSTM_Mode mode );
void     OSTM_Start       ( const OSTM * const this );
void     OSTM_Stop        ( const OSTM * const this );
uint32_t OSTM_GetCount    ( const OSTM * const this );
void     OSTM_Delayms     ( const OSTM * const this , uint32_t delayms );

#endif