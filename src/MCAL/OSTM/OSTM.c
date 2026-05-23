/*-------------------------------------------------------------------------------------------------
    Layer       : MCAL
    Module      : OSTM
    CPU         : R7F701684 RH850F1KMS-1
    Description : OS Timer Driver
-------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------
    include
-------------------------------------------------------------------------------------------------*/
#include "OSTM.h"

/*-------------------------------------------------------------------------------------------------
    define
-------------------------------------------------------------------------------------------------*/
#define OSTM_UNIT               1U
#define OSTM0_BASE              0xFFD70000UL

/*-------------------------------------------------------------------------------------------------
    register
-------------------------------------------------------------------------------------------------*/
#define OSTM0CMP                ( *( volatile uint32_t * )( OSTM0_BASE + 0x0000UL ) )
#define OSTM0CNT                ( *( volatile uint32_t * )( OSTM0_BASE + 0x0004UL ) )
#define OSTM0TE                 ( *( volatile uint8_t  * )( OSTM0_BASE + 0x0010UL ) )
#define OSTM0TS                 ( *( volatile uint8_t  * )( OSTM0_BASE + 0x0014UL ) )
#define OSTM0TT                 ( *( volatile uint8_t  * )( OSTM0_BASE + 0x0018UL ) )
#define OSTM0CTL                ( *( volatile uint8_t  * )( OSTM0_BASE + 0x0020UL ) )

#define OSTMnTE                 0x01
#define OSTMnTS                 0x01
#define OSTMnTT                 0x01

#define OSTM_CPUCLK_L_HZ        120000000UL
#define OSTM_PCLK_DIVIDER       2UL
#define OSTM_PCLK_HZ            ( OSTM_CPUCLK_L_HZ / OSTM_PCLK_DIVIDER )
#define OSTM_1MS_COUNT          ( OSTM_PCLK_HZ / 1000UL )

/*-------------------------------------------------------------------------------------------------
    signature
-------------------------------------------------------------------------------------------------*/
static void OSTM_WaitStart ( void );
static void OSTM_WaitStop  ( void );

/*-------------------------------------------------------------------------------------------------
    OSTM_WaitStart
-------------------------------------------------------------------------------------------------*/
static void OSTM_WaitStart ( void )
{
    while ( ( OSTM0TE & OSTMnTE ) == 0U )
    {
    }
}

/*-------------------------------------------------------------------------------------------------
    OSTM_WaitStop
-------------------------------------------------------------------------------------------------*/
static void OSTM_WaitStop  ( void )
{
    while ( ( OSTM0TE & OSTMnTE ) != 0U )
    {
    }
}

/*-------------------------------------------------------------------------------------------------
    Constructor
-------------------------------------------------------------------------------------------------*/
void OSTM_Constructor ( OSTM * const this )
{
    this->unit = OSTM_UNIT;
    OSTM_Stop ( this );
    OSTM_SetMode ( this , OSTM_MODE_INTERVAL );
    OSTM_SetCompare ( this , OSTM_1MS_COUNT - 1UL );
}

/*-------------------------------------------------------------------------------------------------
    SetCompare
-------------------------------------------------------------------------------------------------*/
void OSTM_SetCompare ( const OSTM * const this , uint32_t compare )
{
    OSTM0CMP = compare;
}

/*-------------------------------------------------------------------------------------------------
    SetMode
-------------------------------------------------------------------------------------------------*/
void OSTM_SetMode ( const OSTM * const this , OSTM_Mode mode )
{
    OSTM0CTL = mode;
}

/*-------------------------------------------------------------------------------------------------
    Start
-------------------------------------------------------------------------------------------------*/
void OSTM_Start ( const OSTM * const this )
{
    OSTM0TS = OSTMnTS;
    OSTM_WaitStart ( );
}

/*-------------------------------------------------------------------------------------------------
    Stop
-------------------------------------------------------------------------------------------------*/
void OSTM_Stop ( const OSTM * const this )
{
    OSTM0TT = OSTMnTT;
    OSTM_WaitStop ( );
}

/*-------------------------------------------------------------------------------------------------
    GetCount
-------------------------------------------------------------------------------------------------*/
uint32_t OSTM_GetCount ( const OSTM * const this )
{
    return OSTM0CNT;
}

/*-------------------------------------------------------------------------------------------------
    Delayms
-------------------------------------------------------------------------------------------------*/
void OSTM_Delayms ( const OSTM * const this , uint32_t delayms )
{
    uint32_t previousCount;
    uint32_t currentCount;

    if ( delayms == 0UL )
    {
        return;
    }

    OSTM_Stop       ( this );
    OSTM_SetMode    ( this , OSTM_MODE_INTERVAL );
    OSTM_SetCompare ( this , OSTM_1MS_COUNT * delayms - 1UL );
    OSTM_Start      ( this );

    do
    {
        previousCount = OSTM_GetCount ( this );
    } while ( previousCount == 0UL );

    while ( 1 )
    {
        currentCount = OSTM_GetCount ( this );
        if ( currentCount > previousCount )
        {
            break;
        }

        previousCount = currentCount;
    }


    OSTM_Stop       ( this );
}