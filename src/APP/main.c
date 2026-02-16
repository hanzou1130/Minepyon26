/*-----------------------------------------------------------------------------
    AI Platform Project　Minepyon Ver0.0.0
    Renesas RH850/F1KM-S1 Starter Kit V3
-----------------------------------------------------------------------------*/

/*-----------------------------------------------------------------------------
    include
-----------------------------------------------------------------------------*/
#include <stdint.h>
#include "TMR.h"
#include "TAUD.h"
#include "ICU.h"
#include "OSTM.h"
#include "PORT.h"
#include "MCAL.h"
#include "I2C_CharDisplay.h"

/*-----------------------------------------------------------------------------
    define
-----------------------------------------------------------------------------*/
#define APP_TAUD0_RELOAD_50MS    0xC350U
#define APP_TAUD0_CLOCK_DIV_LOG2 4U
#define APP_LED_DELAY_LOOP       120000UL
#define APP_LCD_I2C_ADDRESS      0x27U
#define APP_LCD_RESET_PORT       1U
#define APP_LCD_RESET_PIN        0U

/*-----------------------------------------------------------------------------
    local
-----------------------------------------------------------------------------*/
static PORT_Pin     LED17;
static TAUD         s_taud0;
static IOD_I2C_CharDisplay s_lcd;
static volatile I2C_Result s_lcdInitResult;
static volatile I2C_Result s_lcdTextResult;

/*-----------------------------------------------------------------------------
    WaitLoop
-----------------------------------------------------------------------------*/
static void APP_WaitLoop ( uint32_t loop )
{
    volatile uint32_t index;

    for ( index = 0U; index < loop; index++ )
    {
    }
}

/*-----------------------------------------------------------------------------
    TAUD_Test
-----------------------------------------------------------------------------*/
static void    APP_TAUD_Callback   ( void )
{
    PORT_Toggle     ( &LED17 );
}

void TAUD_Test  ( void )
{
    TAUD_InitConfig ( &s_taud0 );
    s_taud0.clock  = APP_TAUD0_CLOCK_DIV_LOG2;
    s_taud0.reload = APP_TAUD0_RELOAD_50MS;

    TAUD_Constructor( &s_taud0 );
    TAUD_SetCallback( &s_taud0 , APP_TAUD_Callback );
    TAUD_Start      ( &s_taud0 );
}

/*-----------------------------------------------------------------------------
    LCD_Test
-----------------------------------------------------------------------------*/
static void APP_LCD_Test ( void )
{
    IOD_I2C_CharDisplay_InitConfig ( &s_lcd );

    s_lcdInitResult = IOD_I2C_CharDisplay_Constructor ( &s_lcd ,
                                                         &I2C_0 ,
                                                         APP_LCD_I2C_ADDRESS ,
                                                         APP_LCD_RESET_PORT ,
                                                         APP_LCD_RESET_PIN );

    if ( s_lcdInitResult != I2C_RESULT_OK )
    {
        s_lcdTextResult = s_lcdInitResult;
        return;
    }

    s_lcdTextResult = IOD_I2C_CharDisplay_WriteLine16 ( &s_lcd , 0U , "RH850 I2C LCD" );
    if ( s_lcdTextResult != I2C_RESULT_OK )
    {
        return;
    }

    s_lcdTextResult = IOD_I2C_CharDisplay_WriteLine16 ( &s_lcd , 1U , "P10 RESET OK" );
}

/*-----------------------------------------------------------------------------
    I2C_ResultIndicator
-----------------------------------------------------------------------------*/
static void APP_I2C_ResultIndicator ( void )
{
    uint8_t blinkCount;
    uint8_t index;

        if ( ( s_lcdInitResult == I2C_RESULT_OK ) &&
            ( s_lcdTextResult == I2C_RESULT_OK ) )
    {
        blinkCount = 1U;
    }
    else
    {
        blinkCount = 3U;
    }

    for ( index = 0U; index < blinkCount; index++ )
    {
        PORT_Write ( &LED17 , PORT_LEVEL_HIGH );
        APP_WaitLoop ( APP_LED_DELAY_LOOP );
        PORT_Write ( &LED17 , PORT_LEVEL_LOW );
        APP_WaitLoop ( APP_LED_DELAY_LOOP );
    }
}

/*-----------------------------------------------------------------------------
    main
-----------------------------------------------------------------------------*/
void main ( void )
{
    PORT_Constructor    ( &LED17, 8U, 5U );
    PORT_SetMode        ( &LED17, PORT_MODE_GPIO );
    PORT_SetDirection   ( &LED17, PORT_DIR_OUTPUT );
    PORT_SetPullup      ( &LED17, 0U );
    PORT_Write          ( &LED17, PORT_LEVEL_LOW );

    APP_LCD_Test        ( );
    APP_I2C_ResultIndicator ( );
    TAUD_Test           ( );

    while ( 1 )
    {
    }
}
