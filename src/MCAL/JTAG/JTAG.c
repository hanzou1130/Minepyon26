/*-------------------------------------------------------------------------------------------------
    Layer       : MCAL
    Module      : JTAG
    CPU         : R7F701684 RH850F1KMS-1
    Description : JTAG Driver
-------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------
    pragma
-------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------
    include
-------------------------------------------------------------------------------------------------*/
#include    <stdint.h>
#include    "JTAG.h"

/*-------------------------------------------------------------------------------------------------
    define
-------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------
    register
-------------------------------------------------------------------------------------------------*/
#define JPORT_BASE          ( uintptr_t )0xFFC20000UL

#define JPORT_JP0           ( *( volatile uint16_t * )( JPORT_BASE + 0x0000UL ) )
#define JPORT_JPSR0         ( *( volatile uint16_t * )( JPORT_BASE + 0x0010UL ) )
#define JPORT_JPPR0         ( *( volatile uint16_t * )( JPORT_BASE + 0x0020UL ) )
#define JPORT_JPM0          ( *( volatile uint16_t * )( JPORT_BASE + 0x0030UL ) )
#define JPORT_JPMC0         ( *( volatile uint16_t * )( JPORT_BASE + 0x0040UL ) )
#define JPORT_JPFC0         ( *( volatile uint16_t * )( JPORT_BASE + 0x0050UL ) )
#define JPORT_JPFCE0        ( *( volatile uint16_t * )( JPORT_BASE + 0x0060UL ) )
#define JPORT_JPNOT0        ( *( volatile uint16_t * )( JPORT_BASE + 0x0070UL ) )
#define JPORT_JPMSR0        ( *( volatile uint16_t * )( JPORT_BASE + 0x0080UL ) )
#define JPORT_JPMCSR0       ( *( volatile uint16_t * )( JPORT_BASE + 0x0090UL ) )
#define JPORT_JPIBC0        ( *( volatile uint16_t * )( JPORT_BASE + 0x0400UL ) )
#define JPORT_JPBDC0        ( *( volatile uint16_t * )( JPORT_BASE + 0x0410UL ) )
#define JPORT_JPU0          ( *( volatile uint16_t * )( JPORT_BASE + 0x0430UL ) )
#define JPORT_JPD0          ( *( volatile uint16_t * )( JPORT_BASE + 0x0440UL ) )
#define JPORT_JPODC0        ( *( volatile uint16_t * )( JPORT_BASE + 0x0450UL ) )
#define JPORT_JPDSC0        ( *( volatile uint16_t * )( JPORT_BASE + 0x0460UL ) )
#define JPORT_JPIS0         ( *( volatile uint16_t * )( JPORT_BASE + 0x0470UL ) )
#define JPORT_JPISA0        ( *( volatile uint16_t * )( JPORT_BASE + 0x04A0UL ) )
#define JPORT_JPPROTS0      ( *( volatile uint16_t * )( JPORT_BASE + 0x04B0UL ) )
#define JPORT_JPPCMD0       ( *( volatile uint16_t * )( JPORT_BASE + 0x04C0UL ) )

/*-------------------------------------------------------------------------------------------------
    Constructor
-------------------------------------------------------------------------------------------------*/
void    JTAG_Constructor   ( void )
{
}

/*-------------------------------------------------------------------------------------------------
    Destructor
-------------------------------------------------------------------------------------------------*/
void    JTAG_Destructor    ( void )
{
}
