/*-------------------------------------------------------------------------------------------------
    Layer       : MCAL
    Module      : ICU
    CPU         : R7F701684 RH850F1KMS-1
    Description : Interrupt Control Unit Driver
-------------------------------------------------------------------------------------------------*/

/*-----------------------------------------------------------------------------
    pragma
-----------------------------------------------------------------------------*/

/*-----------------------------------------------------------------------------
    include
-----------------------------------------------------------------------------*/
#include    <stdint.h>
#include    <stddef.h>
#include    "ICU.h"

/*-----------------------------------------------------------------------------
    define
-----------------------------------------------------------------------------*/
#define ICU_INTC1_CHANNEL_END   32U
#define ICU_IC_REG_STRIDE       2U
#define ICU_INTC1_IC_BASE       0xFFFEEA00UL
#define ICU_INTC2_IC_BASE       0xFFFFB000UL

#define ICU_FCLA0CTL_INTP_BASE  0xFFC34020UL
#define ICU_FCLA0CTL_INTP_STEP  4U

#define ICU_FCLA0CTL_SENSE_MASK 0x07U

/*-----------------------------------------------------------------------------

-----------------------------------------------------------------------------*/
static Callback ICU_Callback[ ICU_CHANNEL_MAX ];

/*-----------------------------------------------------------------------------

-----------------------------------------------------------------------------*/
static volatile ICxxx* ICU_GetICREG ( uint16_t channel )
{
    uintptr_t address;

    if ( channel < ICU_INTC1_CHANNEL_END )
    {
        address = ICU_INTC1_IC_BASE + ( ( uintptr_t )channel * ICU_IC_REG_STRIDE );
    }
    else
    {
        address = ICU_INTC2_IC_BASE + ( ( uintptr_t )channel * ICU_IC_REG_STRIDE );
    }

    return ( volatile ICxxx* )address;
}

static volatile uint8_t* ICU_GetExternalSenseReg ( uint8_t intpChannel )
{
    uintptr_t address;

    address = ICU_FCLA0CTL_INTP_BASE + ( ( uintptr_t )intpChannel * ICU_FCLA0CTL_INTP_STEP );

    return ( volatile uint8_t* )address;
}

void     TrapHandler          ( void )
{
    for ( ; ; )
    {
    }
}

void     TrapHandler_EI       ( void )
{
    for ( ; ; )
    {
    }
}

/*-----------------------------------------------------------------------------
    Constructor
-----------------------------------------------------------------------------*/
void     ICU_Constructor      ( void )
{
    uint16_t channel;

    for ( channel = 0U ; channel < ICU_CHANNEL_MAX ; channel++ )
    {
        ICU_Callback[ channel ] = TrapHandler;
    }
}

/*-----------------------------------------------------------------------------
    SetCallback
-----------------------------------------------------------------------------*/
void     ICU_SetCallback      ( uint16_t ch , Callback callback )
{
    ICU_Callback[ ch ] = callback;
}

/*-----------------------------------------------------------------------------
    Enable
-----------------------------------------------------------------------------*/
void     ICU_Enable           ( uint16_t ch )
{
    volatile ICxxx* ICREG;

    ICREG = ICU_GetICREG( ch );

    ICREG->TB = 1U;
    ICREG->MK = 0U;
}

/*-----------------------------------------------------------------------------
    Disable
-----------------------------------------------------------------------------*/
void     ICU_Disable          ( uint16_t ch )
{
    volatile ICxxx* ICREG;

    ICREG = ICU_GetICREG( ch );

    ICREG->MK = 1U;
}

/*-----------------------------------------------------------------------------
    ClrRF
-----------------------------------------------------------------------------*/
void     ICU_ClrRF            ( uint16_t ch )
{
    volatile ICxxx* ICREG;

    ICREG = ICU_GetICREG( ch );

    ICREG->RF = 0U;
}

/*-----------------------------------------------------------------------------
    ICU_Handler
-----------------------------------------------------------------------------*/
void     ICU_Handler          ( uint16_t ch )
{
    volatile ICxxx* ICREG;

    if ( ch >= ICU_CHANNEL_MAX )
    {
        return;
    }

    ICREG = ICU_GetICREG( ch );

    ICREG->RF = 1U;

    if ( ICREG->MK != 0U )
    {
        return;
    }

    ICREG->RF = 0U;

    ICU_Callback[ ch ]();
}

/*-----------------------------------------------------------------------------
    SetExternalSense
-----------------------------------------------------------------------------*/
void     ICU_SetExternalSense ( uint8_t intpChannel , ICU_ExternalSense sense )
{
    volatile uint8_t* reg;
    uint8_t           value;

    reg = ICU_GetExternalSenseReg( intpChannel );

    value = *reg;
    value = ( uint8_t )( value & ( uint8_t )( ~ICU_FCLA0CTL_SENSE_MASK ) );
    value = ( uint8_t )( value | ( uint8_t )sense );
    *reg = value;
}
