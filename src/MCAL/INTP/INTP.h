/*-------------------------------------------------------------------------------------------------
    Layer       : MCAL
    Module      : INTP
    CPU         : R7F701684 RH850F1KMS-1
    Description : Interrupt Port Driver (derived from Port)
-------------------------------------------------------------------------------------------------*/
#ifndef INTP_H
#define INTP_H

/*-------------------------------------------------------------------------------------------------
    include
-------------------------------------------------------------------------------------------------*/
#include <stdint.h>
#include "PORT.h"
#include "ICU.h"

/*-------------------------------------------------------------------------------------------------
    type
-------------------------------------------------------------------------------------------------*/
typedef struct
{
    PORT              base;
    uint8_t           intpChannel;
    uint16_t          icuChannel;
    ICU_ExternalSense sense;
    Callback          callback;
} INTP;

/*-------------------------------------------------------------------------------------------------
    signature
-------------------------------------------------------------------------------------------------*/
void INTP_InitConfig   ( INTP * const this );
void INTP_Constructor  ( INTP * const this , uint8_t port , uint8_t pin , uint8_t intpChannel , uint16_t icuChannel );
void INTP_SetSense     ( INTP * const this , ICU_ExternalSense sense );
void INTP_SetCallback  ( INTP * const this , Callback callback );
void INTP_Enable       ( INTP * const this );
void INTP_Disable      ( INTP * const this );

static inline PORT* INTP_AsPort ( INTP * const this )
{
    return &this->base;
}

static inline const PORT* INTP_AsPortConst ( const INTP * const this )
{
    return &this->base;
}

#endif
