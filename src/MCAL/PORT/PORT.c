/*-------------------------------------------------------------------------------------------------
    Layer       : MCAL
    Module      : PORT
    CPU         : R7F701684 RH850F1KMS-1
    Description : Port Driver
-------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------
    pragma
-------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------
    include
-------------------------------------------------------------------------------------------------*/
#include <stddef.h>
#include "PORT.h"

/*-------------------------------------------------------------------------------------------------
    define
-------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------
    declaration
-------------------------------------------------------------------------------------------------*/
static PORT Port[9][6];

/*-------------------------------------------------------------------------------------------------
    register
-------------------------------------------------------------------------------------------------*/
#define PORT_PPCMD_UNLOCK_VALUE         0x000000A5UL
#define PORT_PPROTS_PRERR_MASK          0x00000001UL

#define PORT_BASE                       0xFFC10000UL

#define PORT_P(ch)                      ( *( volatile uint16_t * )( ( uintptr_t )PORT_BASE + 0x0000UL + ( ( uintptr_t )( ch ) * 0x4UL ) ) )
#define PORT_PSR(ch)                    ( *( volatile uint16_t * )( ( uintptr_t )PORT_BASE + 0x0100UL + ( ( uintptr_t )( ch ) * 0x4UL ) ) )
#define PORT_PPR(ch)                    ( *( volatile uint16_t * )( ( uintptr_t )PORT_BASE + 0x0200UL + ( ( uintptr_t )( ch ) * 0x4UL ) ) )
#define PORT_PM(ch)                     ( *( volatile uint16_t * )( ( uintptr_t )PORT_BASE + 0x0300UL + ( ( uintptr_t )( ch ) * 0x4UL ) ) )
#define PORT_PMC(ch)                    ( *( volatile uint16_t * )( ( uintptr_t )PORT_BASE + 0x0400UL + ( ( uintptr_t )( ch ) * 0x4UL ) ) )
#define PORT_PFC(ch)                    ( *( volatile uint16_t * )( ( uintptr_t )PORT_BASE + 0x0500UL + ( ( uintptr_t )( ch ) * 0x4UL ) ) )
#define PORT_PFCE(ch)                   ( *( volatile uint16_t * )( ( uintptr_t )PORT_BASE + 0x0600UL + ( ( uintptr_t )( ch ) * 0x4UL ) ) )
#define PORT_PNOT(ch)                   ( *( volatile uint16_t * )( ( uintptr_t )PORT_BASE + 0x0700UL + ( ( uintptr_t )( ch ) * 0x4UL ) ) )
#define PORT_PMSR(ch)                   ( *( volatile uint16_t * )( ( uintptr_t )PORT_BASE + 0x0800UL + ( ( uintptr_t )( ch ) * 0x4UL ) ) )
#define PORT_PMCSR(ch)                  ( *( volatile uint16_t * )( ( uintptr_t )PORT_BASE + 0x0900UL + ( ( uintptr_t )( ch ) * 0x4UL ) ) )
#define PORT_PFCAE(ch)                  ( *( volatile uint16_t * )( ( uintptr_t )PORT_BASE + 0x0A00UL + ( ( uintptr_t )( ch ) * 0x4UL ) ) )

#define PORT_PIBC(ch)                   ( *( volatile uint16_t * )( ( uintptr_t )PORT_BASE + 0x4000UL + ( ( uintptr_t )( ch ) * 0x4UL ) ) )
#define PORT_PBDC(ch)                   ( *( volatile uint16_t * )( ( uintptr_t )PORT_BASE + 0x4100UL + ( ( uintptr_t )( ch ) * 0x4UL ) ) )
#define PORT_PIPC(ch)                   ( *( volatile uint16_t * )( ( uintptr_t )PORT_BASE + 0x4200UL + ( ( uintptr_t )( ch ) * 0x4UL ) ) )
#define PORT_PU(ch)                     ( *( volatile uint16_t * )( ( uintptr_t )PORT_BASE + 0x4300UL + ( ( uintptr_t )( ch ) * 0x4UL ) ) )
#define PORT_PD(ch)                     ( *( volatile uint16_t * )( ( uintptr_t )PORT_BASE + 0x4400UL + ( ( uintptr_t )( ch ) * 0x4UL ) ) )
#define PORT_PODC(ch)                   ( *( volatile uint16_t * )( ( uintptr_t )PORT_BASE + 0x4500UL + ( ( uintptr_t )( ch ) * 0x4UL ) ) )
#define PORT_PDSC(ch)                   ( *( volatile uint16_t * )( ( uintptr_t )PORT_BASE + 0x4600UL + ( ( uintptr_t )( ch ) * 0x4UL ) ) )
#define PORT_PIS(ch)                    ( *( volatile uint16_t * )( ( uintptr_t )PORT_BASE + 0x4700UL + ( ( uintptr_t )( ch ) * 0x4UL ) ) )

#define PORT_PPROTS(ch)                 ( *( volatile uint16_t * )( ( uintptr_t )PORT_BASE + 0x4B00UL + ( ( uintptr_t )( ch ) * 0x4UL ) ) )
#define PORT_PPCMD(ch)                  ( *( volatile uint16_t * )( ( uintptr_t )PORT_BASE + 0x4C00UL + ( ( uintptr_t )( ch ) * 0x4UL ) ) )

#define PORT_AP0                        ( *( volatile uint16_t * )( ( uintptr_t )PORT_BASE + 0x00C8UL ) )
#define PORT_APSR0                      ( *( volatile uint16_t * )( ( uintptr_t )PORT_BASE + 0x01C8UL ) )
#define PORT_APPR0                      ( *( volatile uint16_t * )( ( uintptr_t )PORT_BASE + 0x02C8UL ) )
#define PORT_APM0                       ( *( volatile uint16_t * )( ( uintptr_t )PORT_BASE + 0x03C8UL ) )
#define PORT_APNOT0                     ( *( volatile uint16_t * )( ( uintptr_t )PORT_BASE + 0x07C8UL ) )
#define PORT_APMSR0                     ( *( volatile uint16_t * )( ( uintptr_t )PORT_BASE + 0x08C8UL ) )
#define PORT_APIBC0                     ( *( volatile uint16_t * )( ( uintptr_t )PORT_BASE + 0x40C8UL ) )
#define PORT_APBDC0                     ( *( volatile uint16_t * )( ( uintptr_t )PORT_BASE + 0x41C8UL ) )

#define PORT_PPROTS32(ch)               ( *( volatile uint32_t * )( ( uintptr_t )PORT_BASE + 0x4B00UL + ( ( uintptr_t )( ch ) * 0x4UL ) ) )
#define PORT_PPCMD32(ch)                ( *( volatile uint32_t * )( ( uintptr_t )PORT_BASE + 0x4C00UL + ( ( uintptr_t )( ch ) * 0x4UL ) ) )

#define PORT_P_ADDR(ch)                 ( ( uintptr_t )PORT_BASE + 0x0000UL + ( ( uintptr_t )( ch ) * 0x4UL ) )
#define PORT_PM_ADDR(ch)                ( ( uintptr_t )PORT_BASE + 0x0300UL + ( ( uintptr_t )( ch ) * 0x4UL ) )
#define PORT_PMC_ADDR(ch)               ( ( uintptr_t )PORT_BASE + 0x0400UL + ( ( uintptr_t )( ch ) * 0x4UL ) )
#define PORT_PU_ADDR(ch)                ( ( uintptr_t )PORT_BASE + 0x4300UL + ( ( uintptr_t )( ch ) * 0x4UL ) )

static void PORT_WriteBit ( volatile uint16_t *reg , uint8_t pin , uint8_t value )
{
    uint16_t mask;
    uint16_t current;

    mask = ( uint16_t )( 1U << pin );

    current = *reg;

    switch ( value )
    {
        case 0  : current = ( uint16_t )( current & ( uint16_t )( ~mask ) );  break;
        case 1  : current = ( uint16_t )( current | mask );                   break;
        default :                                                             break;
    }

    *reg = current;
}

static void PORT_WriteProtected16 ( uint8_t port , volatile uint16_t *reg , uint16_t value )
{
    PORT_PPCMD32( port ) = PORT_PPCMD_UNLOCK_VALUE;
    *reg =  value;
    *reg = ~value;
    *reg =  value;
}

static void PORT_WriteProtectedBit ( uint8_t port , volatile uint16_t *reg , uint8_t pin , uint8_t value )
{
    uint16_t mask;
    uint16_t current;

    mask = ( uint16_t )( 1U << pin );
    current = *reg;

    switch ( value )
    {
        case 0  : current = ( uint16_t )( current & ( uint16_t )( ~mask ) );  break;
        case 1  : current = ( uint16_t )( current | mask );                   break;
        default :                                                             break;
    }

    PORT_WriteProtected16( port , reg , current );
}


PORT    *GetPORT    ( uint8_t unit , uint8_t ch )
{
    return &Port[ unit ][ ch ];
}

/*-------------------------------------------------------------------------------------------------
    Constructor
-------------------------------------------------------------------------------------------------*/
void PORT_Constructor ( PORT * const this , uint8_t channel , uint8_t pin , uint8_t dir )
{
    this->channel   = channel;
    this->pin       = pin;
    this->dir       = dir;

    PORT_SetDirection   ( this , dir );
}

/*-------------------------------------------------------------------------------------------------
    SetMode
-------------------------------------------------------------------------------------------------*/
void PORT_SetMode ( PORT * const pin , PORT_Mode mode )
{
    uint16_t mask;
    uint16_t current;

    mask = ( uint16_t )( 1U << pin->pin );
    current = PORT_PMC( pin->channel );

    switch ( ( uint8_t )mode )
    {
        case 0  : current = ( uint16_t )( current & ( uint16_t )( ~mask ) );  break;
        case 1  : current = ( uint16_t )( current | mask );                   break;
        default :                                                             break;
    }

    PORT_WriteProtected16( pin->channel , &PORT_PMC( pin->channel ) , current );
}

/*-------------------------------------------------------------------------------------------------
    SetDirection
-------------------------------------------------------------------------------------------------*/
void PORT_SetDirection ( PORT * const pin , uint8_t direction )
{
    PORT_WriteProtectedBit( pin->channel , &PORT_PM( pin->channel ) , pin->pin , ( uint8_t )direction );
}

/*-------------------------------------------------------------------------------------------------
    SetPullup
-------------------------------------------------------------------------------------------------*/
void PORT_SetPullup ( PORT * const pin , uint8_t enable )
{
    uint8_t value;

    value = ( enable == 0U ) ? 0U : 1U;

    PORT_WriteProtectedBit( pin->channel , &PORT_PU( pin->channel ) , pin->pin , value );
}

/*-------------------------------------------------------------------------------------------------
    SetDrive
-------------------------------------------------------------------------------------------------*/
void PORT_SetDrive ( uint8_t port , uint8_t pin , PORT_DriveStrength strength )
{
    uint16_t mask;
    uint16_t current;

    mask = ( uint16_t )( 1U << pin );
    current = PORT_PDSC( port );

    if ( ( uint8_t )strength == 0U )
    {
        current = ( uint16_t )( current & ( uint16_t )( ~mask ) );
    }
    else
    {
        current = ( uint16_t )( current | mask );
    }

    PORT_WriteProtected16( port, &PORT_PDSC( port ), current );
}

/*-------------------------------------------------------------------------------------------------
    SetFunction
-------------------------------------------------------------------------------------------------*/
void PORT_SetFunction ( PORT * const pin , uint8_t functionNo )
{
    uint8_t select;
    uint8_t pfc;
    uint8_t pfce;
    uint8_t pfcae;

    if ( pin == NULL )
    {
        return;
    }

    if ( functionNo < 1U )
    {
        functionNo = 1U;
    }
    else if ( functionNo > 8U )
    {
        functionNo = 8U;
    }

    select = ( uint8_t )( functionNo - 1U );
    pfc   = ( uint8_t )( ( select >> 0U ) & 0x01U );
    pfce  = ( uint8_t )( ( select >> 1U ) & 0x01U );
    pfcae = ( uint8_t )( ( select >> 2U ) & 0x01U );

    PORT_WriteProtectedBit( pin->channel , &PORT_PFC  ( pin->channel ) , pin->pin , pfc );
    PORT_WriteProtectedBit( pin->channel , &PORT_PFCE ( pin->channel ) , pin->pin , pfce );
    PORT_WriteProtectedBit( pin->channel , &PORT_PFCAE( pin->channel ) , pin->pin , pfcae );
}

/*-------------------------------------------------------------------------------------------------
    SetInputBuffer
-------------------------------------------------------------------------------------------------*/
void PORT_SetInputBuffer ( PORT * const pin , uint8_t enable )
{
    uint8_t value;

    value = ( enable == 0U ) ? 0U : 1U;
    PORT_WriteProtectedBit( pin->channel , &PORT_PIBC( pin->channel ) , pin->pin , value );
}

/*-------------------------------------------------------------------------------------------------
    SetBidirection
-------------------------------------------------------------------------------------------------*/
void PORT_SetBidirection ( PORT * const pin , uint8_t enable )
{
    uint8_t value;

    value = ( enable == 0U ) ? 0U : 1U;
    PORT_WriteProtectedBit( pin->channel , &PORT_PBDC( pin->channel ) , pin->pin , value );
}

/*-------------------------------------------------------------------------------------------------
    SetPeripheralInput
-------------------------------------------------------------------------------------------------*/
void PORT_SetPeripheralInput ( PORT * const pin , uint8_t enable )
{
    uint8_t value;

    value = ( enable == 0U ) ? 0U : 1U;
    PORT_WriteProtectedBit( pin->channel , &PORT_PIPC( pin->channel ) , pin->pin , value );
}

/*-------------------------------------------------------------------------------------------------
    SetOpenDrain
-------------------------------------------------------------------------------------------------*/
void PORT_SetOpenDrain ( PORT * const pin , uint8_t enable )
{
    uint8_t value;

    value = ( enable == 0U ) ? 0U : 1U;
    PORT_WriteProtectedBit( pin->channel , &PORT_PODC( pin->channel ) , pin->pin , value );
}

/*-------------------------------------------------------------------------------------------------
    Write
-------------------------------------------------------------------------------------------------*/
void PORT_Write ( PORT * const pin , PORT_Level level )
{
    PORT_WriteBit( &PORT_P( pin->channel ), pin->pin, ( uint8_t )level );
}

/*-------------------------------------------------------------------------------------------------
    Read
-------------------------------------------------------------------------------------------------*/
PORT_Level PORT_Read ( PORT * const pin )
{
    uint16_t mask;
    uint16_t value;

    mask = ( uint16_t )( 1U << pin->pin );

    value = PORT_PPR( pin->channel );

    return ( ( value & mask ) == 0U ) ? PORT_LEVEL_LOW : PORT_LEVEL_HIGH;
}

/*-------------------------------------------------------------------------------------------------
    Toggle
-------------------------------------------------------------------------------------------------*/
void PORT_Toggle ( PORT * const pin )
{
    PORT_Level level;

    level = PORT_Read( pin );

    if ( level == PORT_LEVEL_LOW )
    {
        PORT_Write( pin, PORT_LEVEL_HIGH );
    }
    else
    {
        PORT_Write( pin, PORT_LEVEL_LOW );
    }
}
