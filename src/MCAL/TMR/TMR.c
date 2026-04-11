/*-------------------------------------------------------------------------------------------------
    Layer       : MCAL
    Module      : TMR
    CPU         : R7F701684 RH850F1KMS-1
    Description : Timer Base Class
-------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------
    include
-------------------------------------------------------------------------------------------------*/
#include <stdint.h>
#include <stddef.h>
#include "TMR.h"

/*-------------------------------------------------------------------------------------------------
    signature
-------------------------------------------------------------------------------------------------*/
static void     TMR_VmtDestructor       ( TMR * const this );
static void     TMR_VmtStart            ( TMR * const this );
static void     TMR_VmtStop             ( TMR * const this );
static uint16_t TMR_VmtGetCounter       ( TMR * const this );
static uint16_t TMR_VmtGetReload        ( TMR * const this );
static void     TMR_VmtSetReload        ( TMR * const this , uint16_t reload );
static void     TMR_VmtSetMode          ( TMR * const this , uint16_t cmor , uint16_t cmur );
static uint8_t  TMR_VmtIsRunning        ( TMR * const this );
static void     TMR_VmtSetCallback      ( TMR * const this , Callback callback );
static void     TMR_VmtHandleInterrupt  ( TMR * const this );

/*-------------------------------------------------------------------------------------------------
    VMT
-------------------------------------------------------------------------------------------------*/
static const TMR_VMT s_tmrVMT =
{
    TMR_VmtDestructor      ,
    TMR_VmtStart           ,
    TMR_VmtStop            ,
    TMR_VmtGetCounter      ,
    TMR_VmtGetReload       ,
    TMR_VmtSetReload       ,
    TMR_VmtSetMode         ,
    TMR_VmtIsRunning       ,
    TMR_VmtSetCallback     ,
    TMR_VmtHandleInterrupt
};

/*-------------------------------------------------------------------------------------------------
    Constructor
-------------------------------------------------------------------------------------------------*/
void     TMR_Constructor              ( TMR * const this , const TMR_Register *registerSet , const TMR_Config *config )
{
    const TMR_Config *initConfig;
    uint16_t tpsValue;
    uint16_t clockValue;

    this->vmt         = &s_tmrVMT;
    this->registerSet = registerSet;

    initConfig = config;

    this->channel = initConfig->channel;

    tpsValue = this->registerSet->tpsDefault;
    tpsValue &= ( uint16_t )( ~this->registerSet->tpsClockMask );

    clockValue = ( uint16_t )initConfig->clock;
    clockValue <<= this->registerSet->tpsClockShift;
    clockValue &= this->registerSet->tpsClockMask;

    tpsValue |= clockValue;

    *this->registerSet->tps = tpsValue;
    *this->registerSet->tt = this->registerSet->channelMask;
    *this->registerSet->cdr = initConfig->reload;
    *this->registerSet->cmor = initConfig->cmor;
    *this->registerSet->cmur = initConfig->cmur;
    *this->registerSet->csc = this->registerSet->cscClov;

    this->callback    = NULL;
}

/*-------------------------------------------------------------------------------------------------
    Destructor
-------------------------------------------------------------------------------------------------*/
void     TMR_Destructor               ( TMR * const this )
{
    this->vmt->Destructor ( this );
}

/*-------------------------------------------------------------------------------------------------
    Start
-------------------------------------------------------------------------------------------------*/
void     TMR_Start                    ( TMR * const this )
{
    this->vmt->Start ( this );
}

/*-------------------------------------------------------------------------------------------------
    Stop
-------------------------------------------------------------------------------------------------*/
void     TMR_Stop                     ( TMR * const this )
{
    this->vmt->Stop ( this );
}

/*-------------------------------------------------------------------------------------------------
    GetCounter
-------------------------------------------------------------------------------------------------*/
uint16_t TMR_GetCounter               ( TMR * const this )
{
    return this->vmt->GetCounter ( this );
}

/*-------------------------------------------------------------------------------------------------
    GetReload
-------------------------------------------------------------------------------------------------*/
uint16_t TMR_GetReload                ( TMR * const this )
{
    return this->vmt->GetReload ( this );
}

/*-------------------------------------------------------------------------------------------------
    SetReload
-------------------------------------------------------------------------------------------------*/
void     TMR_SetReload                ( TMR * const this , uint16_t reload )
{
    this->vmt->SetReload ( this , reload );
}

/*-------------------------------------------------------------------------------------------------
    SetMode
-------------------------------------------------------------------------------------------------*/
void     TMR_SetMode                  ( TMR * const this , uint16_t cmor , uint16_t cmur )
{
    this->vmt->SetMode ( this , cmor , cmur );
}

/*-------------------------------------------------------------------------------------------------
    IsRunning
-------------------------------------------------------------------------------------------------*/
uint8_t  TMR_IsRunning                ( TMR * const this )
{
    return this->vmt->IsRunning ( this );
}

/*-------------------------------------------------------------------------------------------------
    SetCallback
-------------------------------------------------------------------------------------------------*/
void     TMR_SetCallback              ( TMR * const this , Callback callback )
{
    this->vmt->SetCallback ( this , callback );
}

/*-------------------------------------------------------------------------------------------------
    HandleInterrupt
-------------------------------------------------------------------------------------------------*/
void     TMR_HandleInterrupt          ( TMR * const this )
{
    this->vmt->HandleInterrupt ( this );
}

/*-------------------------------------------------------------------------------------------------
    VmtDestructor
-------------------------------------------------------------------------------------------------*/
static void     TMR_VmtDestructor     ( TMR * const this )
{
    this->callback    = NULL;
    this->registerSet = NULL;
    this->vmt         = NULL;
}

/*-------------------------------------------------------------------------------------------------
    VmtStart
-------------------------------------------------------------------------------------------------*/
static void     TMR_VmtStart          ( TMR * const this )
{
    *this->registerSet->ts = this->registerSet->channelMask;
}

/*-------------------------------------------------------------------------------------------------
    VmtStop
-------------------------------------------------------------------------------------------------*/
static void     TMR_VmtStop           ( TMR * const this )
{
    *this->registerSet->tt = this->registerSet->channelMask;
}

/*-------------------------------------------------------------------------------------------------
    VmtGetCounter
-------------------------------------------------------------------------------------------------*/
static uint16_t TMR_VmtGetCounter     ( TMR * const this )
{
    return *this->registerSet->cnt;
}

/*-------------------------------------------------------------------------------------------------
    VmtGetReload
-------------------------------------------------------------------------------------------------*/
static uint16_t TMR_VmtGetReload      ( TMR * const this )
{
    return *this->registerSet->cdr;
}

/*-------------------------------------------------------------------------------------------------
    VmtSetReload
-------------------------------------------------------------------------------------------------*/
static void     TMR_VmtSetReload      ( TMR * const this , uint16_t reload )
{
    *this->registerSet->cdr = reload;
}

/*-------------------------------------------------------------------------------------------------
    VmtSetMode
-------------------------------------------------------------------------------------------------*/
static void     TMR_VmtSetMode       ( TMR * const this , uint16_t cmor , uint16_t cmur )
{
    *this->registerSet->cmor = cmor;
    *this->registerSet->cmur = cmur;
}

/*-------------------------------------------------------------------------------------------------
    VmtIsRunning
-------------------------------------------------------------------------------------------------*/
static uint8_t  TMR_VmtIsRunning      ( TMR * const this )
{
    return ((*this->registerSet->te & this->registerSet->channelMask) != 0U) ? 1U : 0U;
}

/*-------------------------------------------------------------------------------------------------
    VmtSetCallback
-------------------------------------------------------------------------------------------------*/
static void     TMR_VmtSetCallback    ( TMR * const this , Callback callback )
{
    this->callback = callback;
}

/*-------------------------------------------------------------------------------------------------
    VmtHandleInterrupt
-------------------------------------------------------------------------------------------------*/
static void     TMR_VmtHandleInterrupt ( TMR * const this )
{
    *this->registerSet->csc = this->registerSet->cscClov;

    if (this->callback != NULL)
    {
        this->callback();
    }
}
