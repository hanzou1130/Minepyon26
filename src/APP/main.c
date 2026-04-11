/*-------------------------------------------------------------------------------------------------
    AI Platform Project Minepyon Ver0.0.0
    Renesas RH850/F1KM-S1 Starter Kit V3
-------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------
    include
-------------------------------------------------------------------------------------------------*/
#include "MCAL.h"
#include "LCD2004.h"

/*-------------------------------------------------------------------------------------------------
    define
-------------------------------------------------------------------------------------------------*/
#define APP_LCD_I2C_ADDRESS      0x27U
#define APP_LCD_RESET_PORT       1U
#define APP_LCD_RESET_PIN        0U

/*-------------------------------------------------------------------------------------------------
    object
-------------------------------------------------------------------------------------------------*/
static LCD2004 LCD;
static volatile I2C_Result lcdInitResult;
static volatile I2C_Result lcdWriteResult;
static volatile uint8_t i2cDmaTxReady;
static volatile uint8_t i2cDmaRxReady;
static volatile uint8_t i2cLastTxUsedDma;
static volatile uint8_t i2cLastRxUsedDma;
static volatile uint16_t i2cLastTxSize;
static volatile uint16_t i2cLastRxSize;
static char lcdDmaLine[ 17 ];

/*-------------------------------------------------------------------------------------------------
    main
-------------------------------------------------------------------------------------------------*/
void main ( void )
{
    MCAL_Constructor ( );

    i2cDmaTxReady = I2C_DMA_0.txDmaReady;
    i2cDmaRxReady = I2C_DMA_0.rxDmaReady;

    LCD_InitConfig  ( &LCD );
    LCD_Connect     ( &LCD , &I2C0 );
    lcdInitResult = LCD_Constructor ( &LCD , APP_LCD_I2C_ADDRESS , APP_LCD_RESET_PORT , APP_LCD_RESET_PIN );
    lcdWriteResult = LCD_WriteLine16 ( &LCD , 0U , "Minepyonn" );

    i2cLastTxUsedDma = I2C_DMA_0.lastTxUsedDma;
    i2cLastRxUsedDma = I2C_DMA_0.lastRxUsedDma;
    i2cLastTxSize    = I2C_DMA_0.lastTxSize;
    i2cLastRxSize    = I2C_DMA_0.lastRxSize;

    lcdDmaLine[ 0 ]  = 'R';
    lcdDmaLine[ 1 ]  = 'D';
    lcdDmaLine[ 2 ]  = ( i2cDmaTxReady != 0U ) ? '1' : '0';
    lcdDmaLine[ 3 ]  = ( i2cDmaRxReady != 0U ) ? '1' : '0';
    lcdDmaLine[ 4 ]  = ' ';
    lcdDmaLine[ 5 ]  = 'U';
    lcdDmaLine[ 6 ]  = 'D';
    lcdDmaLine[ 7 ]  = ( i2cLastTxUsedDma != 0U ) ? '1' : '0';
    lcdDmaLine[ 8 ]  = ( i2cLastRxUsedDma != 0U ) ? '1' : '0';
    lcdDmaLine[ 9 ]  = ' ';
    lcdDmaLine[ 10 ] = 'T';
    lcdDmaLine[ 11 ] = ( char )( '0' + ( ( i2cLastTxSize / 10U ) % 10U ) );
    lcdDmaLine[ 12 ] = ( char )( '0' + ( i2cLastTxSize % 10U ) );
    lcdDmaLine[ 13 ] = 'R';
    lcdDmaLine[ 14 ] = ( char )( '0' + ( ( i2cLastRxSize / 10U ) % 10U ) );
    lcdDmaLine[ 15 ] = ( char )( '0' + ( i2cLastRxSize % 10U ) );
    lcdDmaLine[ 16 ] = '\0';

    ( void )LCD_WriteLine16 ( &LCD , 1U , lcdDmaLine );

    while ( 1 )
    {
    }
}
