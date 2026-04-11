/*-------------------------------------------------------------------------------------------------
    Layer       : MCAL
    Module      : ICU
    CPU         : R7F701684 RH850F1KMS-1
    Description : Interrupt Control Unit Driver
-------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------
    pragma
-------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------
    include
-------------------------------------------------------------------------------------------------*/
#include    <stdint.h>
#include    <stddef.h>
#include    "ICU.h"

/*-------------------------------------------------------------------------------------------------
    define
-------------------------------------------------------------------------------------------------*/
#define ICU_INTC1_CHANNEL_END   32U
#define ICU_IC_REG_STRIDE       2U
#define ICU_INTC1_IC_BASE       0xFFFEEA00UL
#define ICU_INTC2_IC_BASE       0xFFFFB000UL

#define ICU_FCLA0CTL_INTP_BASE  0xFFC34020UL
#define ICU_FCLA0CTL_INTP_STEP  4U

#define ICU_FCLA0CTL_SENSE_MASK 0x07U
#define ICU_EIINT_CODE_BASE     0x100U

#define ICU_IC_TB_MASK          0x0040U
#define ICU_IC_MK_MASK          0x0080U
#define ICU_IC_RF_MASK          0x1000U

/*-------------------------------------------------------------------------------------------------

-------------------------------------------------------------------------------------------------*/
static Callback ICU_Callback[ ICU_CHANNEL_MAX ];
volatile uint16_t ICU_DiagLastChannel;
volatile uint32_t ICU_DiagHitCount;

static uint16_t ICU_NormalizeChannel ( uint16_t value )
{
    if ( value < ICU_CHANNEL_MAX )
    {
        return value;
    }

    if ( ( value >= ICU_EIINT_CODE_BASE ) &&
         ( ( uint16_t )( value - ICU_EIINT_CODE_BASE ) < ICU_CHANNEL_MAX ) )
    {
        return ( uint16_t )( value - ICU_EIINT_CODE_BASE );
    }

    return ICU_CHANNEL_MAX;
}

/*-------------------------------------------------------------------------------------------------

-------------------------------------------------------------------------------------------------*/
static volatile uint16_t* ICU_GetICREG ( uint16_t channel )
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

    return ( volatile uint16_t* )address;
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

/*-------------------------------------------------------------------------------------------------
    Constructor
-------------------------------------------------------------------------------------------------*/
void     ICU_Constructor      ( void )
{
    uint16_t channel;

    for ( channel = 0U ; channel < ICU_CHANNEL_MAX ; channel++ )
    {
        ICU_Callback[ channel ] = TrapHandler;
    }

    ICU_DiagLastChannel = 0U;
    ICU_DiagHitCount    = 0U;
}

/*-------------------------------------------------------------------------------------------------
    SetCallback
-------------------------------------------------------------------------------------------------*/
void     ICU_SetCallback      ( uint16_t ch , Callback callback )
{
    ch = ICU_NormalizeChannel( ch );
    if ( ch >= ICU_CHANNEL_MAX )
    {
        return;
    }

    ICU_Callback[ ch ] = callback;
}

/*-------------------------------------------------------------------------------------------------
    Enable
-------------------------------------------------------------------------------------------------*/
void     ICU_Enable           ( uint16_t ch )
{
    volatile uint16_t* ICREG;
    uint16_t value;

    ch = ICU_NormalizeChannel( ch );
    if ( ch >= ICU_CHANNEL_MAX )
    {
        return;
    }

    ICREG = ICU_GetICREG( ch );
    value = *ICREG;
    value = ( uint16_t )( value | ICU_IC_TB_MASK );
    value = ( uint16_t )( value & ( uint16_t )( ~ICU_IC_MK_MASK ) );
    *ICREG = value;
}

/*-------------------------------------------------------------------------------------------------
    Disable
-------------------------------------------------------------------------------------------------*/
void     ICU_Disable          ( uint16_t ch )
{
    volatile uint16_t* ICREG;
    uint16_t value;

    ch = ICU_NormalizeChannel( ch );
    if ( ch >= ICU_CHANNEL_MAX )
    {
        return;
    }

    ICREG = ICU_GetICREG( ch );
    value = *ICREG;
    value = ( uint16_t )( value | ICU_IC_MK_MASK );
    *ICREG = value;
}

/*-------------------------------------------------------------------------------------------------
    ClrRF
-------------------------------------------------------------------------------------------------*/
void     ICU_ClrRF            ( uint16_t ch )
{
    volatile uint16_t* ICREG;
    uint16_t value;

    ch = ICU_NormalizeChannel( ch );
    if ( ch >= ICU_CHANNEL_MAX )
    {
        return;
    }

    ICREG = ICU_GetICREG( ch );
    value = *ICREG;
    value = ( uint16_t )( value & ( uint16_t )( ~ICU_IC_RF_MASK ) );
    *ICREG = value;
}

/*-------------------------------------------------------------------------------------------------
    SetRF
-------------------------------------------------------------------------------------------------*/
void     ICU_SetRF            ( uint16_t ch )
{
    volatile uint16_t* ICREG;
    uint16_t value;

    ch = ICU_NormalizeChannel( ch );
    if ( ch >= ICU_CHANNEL_MAX )
    {
        return;
    }

    ICREG = ICU_GetICREG( ch );
    value = *ICREG;
    value = ( uint16_t )( value | ICU_IC_RF_MASK );
    *ICREG = value;
}

/*-------------------------------------------------------------------------------------------------
    ICU_Handler
-------------------------------------------------------------------------------------------------*/
void     ICU_Handler          ( uint16_t ch )
{
    ch = ICU_NormalizeChannel( ch );

    if ( ch >= ICU_CHANNEL_MAX )
    {
        return;
    }

    ICU_DiagLastChannel = ch;
    ICU_DiagHitCount++;

    ICU_ClrRF( ch );

    ICU_Callback[ ch ]();
}

/*-------------------------------------------------------------------------------------------------
    SetExternalSense
-------------------------------------------------------------------------------------------------*/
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

/*-------------------------------------------------------------------------------------------------
    GetExternalSenseRaw
-------------------------------------------------------------------------------------------------*/
uint8_t  ICU_GetExternalSenseRaw ( uint8_t intpChannel )
{
    volatile uint8_t* reg;

    reg = ICU_GetExternalSenseReg( intpChannel );
    return *reg;
}
