/*-------------------------------------------------------------------------------------------------
    Layer       : MCAL
    Module      : TMR
    CPU         : R7F701684 RH850F1KMS-1
    Description : Timer Base Class
-------------------------------------------------------------------------------------------------*/
#ifndef TMR_H
#define TMR_H

/*-------------------------------------------------------------------------------------------------
    include
-------------------------------------------------------------------------------------------------*/
#include    <stdint.h>
#include    "ICU.h"

/*-------------------------------------------------------------------------------------------------
    VMT
-------------------------------------------------------------------------------------------------*/
typedef struct _TMR             TMR;
typedef struct _TMR_Register    TMR_Register;
typedef struct _TMR_Config      TMR_Config;

typedef struct
{
    void     ( * Destructor     ) ( TMR * const this );
    void     ( * Start          ) ( TMR * const this );
    void     ( * Stop           ) ( TMR * const this );
    uint16_t ( * GetCounter     ) ( TMR * const this );
    uint16_t ( * GetReload      ) ( TMR * const this );
    void     ( * SetReload      ) ( TMR * const this , uint16_t reload );
    void     ( * SetMode        ) ( TMR * const this , uint16_t cmor , uint16_t cmur );
    uint8_t  ( * IsRunning      ) ( TMR * const this );
    void     ( * SetCallback    ) ( TMR * const this , Callback callback );
    void     ( * HandleInterrupt) ( TMR * const this );
} TMR_VMT;

struct _TMR_Register
{
    volatile uint16_t *cdr;
    volatile uint16_t *cnt;
    volatile uint16_t *cmur;
    volatile uint16_t *csc;
    volatile uint16_t *cmor;
    volatile uint16_t *tps;
    volatile uint16_t *te;
    volatile uint16_t *ts;
    volatile uint16_t *tt;

    uint16_t    tpsDefault;
    uint16_t    tpsClockMask;
    uint8_t     tpsClockShift;
    uint16_t    cscClov;
    uint16_t    channelMask;
};

struct _TMR_Config
{
    uint8_t     channel;
    uint8_t     clock;
    uint16_t    reload;
    uint16_t    cmor;
    uint16_t    cmur;
};

/*-------------------------------------------------------------------------------------------------
    abstract class
-------------------------------------------------------------------------------------------------*/
struct _TMR
{
    const TMR_VMT *vmt;
    const TMR_Register *registerSet;
    uint8_t channel;
    Callback callback;
};

/*
    TMR is an abstract base class.
    Do not instantiate TMR directly.
    Derived timer classes must provide all TMR_VMT handlers.
*/

/*-------------------------------------------------------------------------------------------------
    signature
-------------------------------------------------------------------------------------------------*/
void     TMR_Constructor     ( TMR * const this , const TMR_Register *registerSet , const TMR_Config *config );
void     TMR_Destructor      ( TMR * const this );
void     TMR_Start           ( TMR * const this );
void     TMR_Stop            ( TMR * const this );
uint16_t TMR_GetCounter      ( TMR * const this );
uint16_t TMR_GetReload       ( TMR * const this );
void     TMR_SetReload       ( TMR * const this , uint16_t reload );
void     TMR_SetMode         ( TMR * const this , uint16_t cmor , uint16_t cmur );
uint8_t  TMR_IsRunning       ( TMR * const this );
void     TMR_SetCallback     ( TMR * const this , Callback callback );
void     TMR_HandleInterrupt ( TMR * const this );

#endif
