/*-------------------------------------------------------------------------------------------------
    Layer       : MCAL
    Module      : OSTM
    CPU         : R7F701684 RH850F1KMS-1
    Description : OS Timer Driver
-------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------
    include
-------------------------------------------------------------------------------------------------*/
#include    <stdint.h>
#include    <stddef.h>
#include    "ICU.h"
#include    "OSTM.h"

/*-------------------------------------------------------------------------------------------------
    register
-------------------------------------------------------------------------------------------------*/
#define OSTM_BASE_0              0xFFD70000UL

/*-------------------------------------------------------------------------------------------------
    define
-------------------------------------------------------------------------------------------------*/
#define OSTM_CTL_MD0             0x01U
#define OSTM_CTL_MD1             0x02U
#define OSTM_TRIGGER             0x01U
#define OSTM0_INTC_CHANNEL       84U
#define OSTM_FREERUN_1US_COMPARE ( OSTM_CLOCK_HZ / 1000000UL )

/*-------------------------------------------------------------------------------------------------
    local
-------------------------------------------------------------------------------------------------*/
static const uintptr_t s_ostmBaseAddr[ OSTM_INSTANCE_MAX ] =
{
    OSTM_BASE_0
};
static uint8_t  s_ostmRunning   [ OSTM_INSTANCE_MAX ];

static OSTM *s_ostmInstance[ OSTM_INSTANCE_MAX ];

/*-------------------------------------------------------------------------------------------------
    signature
-------------------------------------------------------------------------------------------------*/
static volatile uint32_t* OSTM_RegCMP ( uint8_t devCh );
static volatile uint32_t* OSTM_RegCNT ( uint8_t devCh );
static volatile uint8_t*  OSTM_RegTS  ( uint8_t devCh );
static volatile uint8_t*  OSTM_RegTT  ( uint8_t devCh );
static volatile uint8_t*  OSTM_RegCTL ( uint8_t devCh );

static void OSTM_IrqDispatch ( uint8_t devCh );
static void OSTM_IrqHandler_0 ( void );

static Callback s_ostmIrqHandler[ OSTM_INSTANCE_MAX ] =
{
    OSTM_IrqHandler_0
};

/*-------------------------------------------------------------------------------------------------
    Setup
-------------------------------------------------------------------------------------------------*/
void     OSTM_Setup          ( OSTM * const this )
{
    this->devCh               = 0U;
    this->intCh      = OSTM0_INTC_CHANNEL;
    this->compare          = OSTM_FREERUN_1US_COMPARE;
    this->mode             = OSTM_FREERUN;
    this->interruptOnStart = 0U;

    OSTM_Constructor( this );
}

/*-------------------------------------------------------------------------------------------------
    Constructor
-------------------------------------------------------------------------------------------------*/
void     OSTM_Constructor     ( OSTM * const this )
{
    uint8_t devCh;

    devCh = this->devCh;

    this->base.vmt         = NULL;
    this->base.registerSet = NULL;
    this->base.channel     = devCh;
    this->base.callback    = NULL;

    s_ostmRunning[ devCh ] = 0U;

    *OSTM_RegTT( devCh ) = OSTM_TRIGGER;
    *OSTM_RegCMP( devCh ) = this->compare;

    OSTM_SetMode( this, this->mode );

    s_ostmInstance[ devCh ] = this;
}

/*-------------------------------------------------------------------------------------------------
    Destructor
-------------------------------------------------------------------------------------------------*/
void     OSTM_Destructor      ( OSTM * const this )
{
    OSTM_Stop( this );
    s_ostmInstance[ this->devCh ] = NULL;
    this->base.callback = NULL;
}

/*-------------------------------------------------------------------------------------------------
    Start
-------------------------------------------------------------------------------------------------*/
void     OSTM_Start           ( OSTM * const this )
{
    s_ostmRunning[ this->devCh ] = 1U;
    *OSTM_RegTS( this->devCh ) = OSTM_TRIGGER;
}

/*-------------------------------------------------------------------------------------------------
    Stop
-------------------------------------------------------------------------------------------------*/
void     OSTM_Stop            ( OSTM * const this )
{
    s_ostmRunning[ this->devCh ] = 0U;
    *OSTM_RegTT( this->devCh ) = OSTM_TRIGGER;
}

/*-------------------------------------------------------------------------------------------------
    SetMode
-------------------------------------------------------------------------------------------------*/
void     OSTM_SetMode         ( OSTM * const this , OSTM_Mode mode )
{
    uint8_t ctl;

    this->mode = mode;

    ctl  = 0U;
    ctl |= ( mode == OSTM_FREERUN ) ? OSTM_CTL_MD1 : 0U;
    ctl |= ( uint8_t )( this->interruptOnStart & OSTM_CTL_MD0 );

    *OSTM_RegCTL( this->devCh ) = ctl;
}

/*-------------------------------------------------------------------------------------------------
    SetInterval
-------------------------------------------------------------------------------------------------*/
void     OSTM_SetInterval     ( OSTM * const this , uint32_t intervalMs )
{
    uint64_t compare;

    compare = ( ( uint64_t )OSTM_CLOCK_HZ * ( uint64_t )intervalMs ) / 1000ULL;

    OSTM_SetCompare( this, ( uint32_t )compare );
    OSTM_SetMode( this, OSTM_INTERVAL );
}

/*-------------------------------------------------------------------------------------------------
    SetFreerun
-------------------------------------------------------------------------------------------------*/
void     OSTM_SetFreerun      ( OSTM * const this )
{
    OSTM_SetMode( this, OSTM_FREERUN );
}

/*-------------------------------------------------------------------------------------------------
    GetCounter
-------------------------------------------------------------------------------------------------*/
uint32_t OSTM_GetCounter      ( OSTM * const this )
{
    return *OSTM_RegCNT( this->devCh );
}

/*-------------------------------------------------------------------------------------------------
    GetCompare
-------------------------------------------------------------------------------------------------*/
uint32_t OSTM_GetCompare      ( OSTM * const this )
{
    return *OSTM_RegCMP( this->devCh );
}

/*-------------------------------------------------------------------------------------------------
    SetCompare
-------------------------------------------------------------------------------------------------*/
void     OSTM_SetCompare      ( OSTM * const this , uint32_t compare )
{
    this->compare = compare;
    *OSTM_RegCMP( this->devCh ) = compare;
}

/*-------------------------------------------------------------------------------------------------
    SetCallback
-------------------------------------------------------------------------------------------------*/
void     OSTM_SetCallback     ( OSTM * const this , Callback callback )
{
    this->base.callback = callback;
    ICU_SetCallback( this->intCh, s_ostmIrqHandler[ this->devCh ] );
    ICU_Enable( this->intCh );
}

/*-------------------------------------------------------------------------------------------------
    HandleInterrupt
-------------------------------------------------------------------------------------------------*/
void     OSTM_HandleInterrupt ( OSTM * const this )
{
    if ( this->base.callback != NULL )
    {
        this->base.callback();
    }
}

/*-------------------------------------------------------------------------------------------------
    RegAccessor
-------------------------------------------------------------------------------------------------*/
static volatile uint32_t* OSTM_RegCMP ( uint8_t devCh )
{
    return ( volatile uint32_t* )( s_ostmBaseAddr[ devCh ] + 0x00UL );
}

static volatile uint32_t* OSTM_RegCNT ( uint8_t devCh )
{
    return ( volatile uint32_t* )( s_ostmBaseAddr[ devCh ] + 0x04UL );
}

static volatile uint8_t*  OSTM_RegTS  ( uint8_t devCh )
{
    return ( volatile uint8_t* )( s_ostmBaseAddr[ devCh ] + 0x14UL );
}

static volatile uint8_t*  OSTM_RegTT  ( uint8_t devCh )
{
    return ( volatile uint8_t* )( s_ostmBaseAddr[ devCh ] + 0x18UL );
}

static volatile uint8_t*  OSTM_RegCTL ( uint8_t devCh )
{
    return ( volatile uint8_t* )( s_ostmBaseAddr[ devCh ] + 0x20UL );
}

/*-------------------------------------------------------------------------------------------------
    IrqDispatch
-------------------------------------------------------------------------------------------------*/
static void OSTM_IrqDispatch ( uint8_t devCh )
{
    if ( s_ostmInstance[ devCh ] != NULL )
    {
        OSTM_HandleInterrupt( s_ostmInstance[ devCh ] );
    }
}

/*-------------------------------------------------------------------------------------------------
    IrqHandler
-------------------------------------------------------------------------------------------------*/
static void OSTM_IrqHandler_0 ( void ) { OSTM_IrqDispatch(0U); }
