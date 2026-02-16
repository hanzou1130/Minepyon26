/*-------------------------------------------------------------------------------------------------
    Layer       : IOD
    Module      : I2C_CharDisplay
    CPU         : R7F701684 RH850F1KMS-1
    Description : I2C Character Display Driver
-------------------------------------------------------------------------------------------------*/

/*-----------------------------------------------------------------------------
    include
-----------------------------------------------------------------------------*/
#include "I2C_CharDisplay.h"

/*-----------------------------------------------------------------------------
    define
-----------------------------------------------------------------------------*/
#define IOD_LCD_DEFAULT_ADDRESS7      0x27U
#define IOD_LCD_DEFAULT_DELAY_LOOP    3000UL
#define IOD_LCD_WIDTH                 16U

#define IOD_LCD_RS_BIT                ( 1U << 0 )
#define IOD_LCD_RW_BIT                ( 1U << 1 )
#define IOD_LCD_EN_BIT                ( 1U << 2 )
#define IOD_LCD_BL_BIT                ( 1U << 3 )

/*-----------------------------------------------------------------------------
    signature
-----------------------------------------------------------------------------*/
static void       IOD_LCD_WaitLoop         ( uint32_t loop );
static I2C_Result IOD_LCD_WriteRaw         ( IOD_I2C_CharDisplay * const this , uint8_t data );
static I2C_Result IOD_LCD_PulseNibble      ( IOD_I2C_CharDisplay * const this , uint8_t nibble4 , uint8_t rs );
static I2C_Result IOD_LCD_WriteByte        ( IOD_I2C_CharDisplay * const this , uint8_t value , uint8_t rs );
static I2C_Result IOD_LCD_WriteCommand     ( IOD_I2C_CharDisplay * const this , uint8_t command );
static I2C_Result IOD_LCD_WriteData        ( IOD_I2C_CharDisplay * const this , uint8_t data );

/*-----------------------------------------------------------------------------
    WaitLoop
-----------------------------------------------------------------------------*/
static void IOD_LCD_WaitLoop               ( uint32_t loop )
{
    volatile uint32_t index;

    for ( index = 0U; index < loop; index++ )
    {
    }
}

/*-----------------------------------------------------------------------------
    InitConfig
-----------------------------------------------------------------------------*/
void IOD_I2C_CharDisplay_InitConfig        ( IOD_I2C_CharDisplay * const this )
{
    if ( this == NULL )
    {
        return;
    }

    this->i2c        = NULL;
    this->address7   = IOD_LCD_DEFAULT_ADDRESS7;
    this->resetPort  = 1U;
    this->resetPin   = 0U;
    this->backlightOn = 1U;
    this->delayLoop  = IOD_LCD_DEFAULT_DELAY_LOOP;
    this->lastResult = I2C_RESULT_NOT_READY;
}

/*-----------------------------------------------------------------------------
    WriteRaw
-----------------------------------------------------------------------------*/
static I2C_Result IOD_LCD_WriteRaw         ( IOD_I2C_CharDisplay * const this , uint8_t data )
{
    I2C_Result result;

    I2C_SetAddress7 ( this->i2c , this->address7 );
    result = I2C_Write ( this->i2c , &data , 1U , 1U );
    this->lastResult = result;

    return result;
}

/*-----------------------------------------------------------------------------
    PulseNibble
-----------------------------------------------------------------------------*/
static I2C_Result IOD_LCD_PulseNibble      ( IOD_I2C_CharDisplay * const this , uint8_t nibble4 , uint8_t rs )
{
    uint8_t base;
    I2C_Result result;

    base = (uint8_t)( ( nibble4 & 0x0FU ) << 4 );

    if ( this->backlightOn != 0U )
    {
        base |= IOD_LCD_BL_BIT;
    }

    if ( rs != 0U )
    {
        base |= IOD_LCD_RS_BIT;
    }

    base &= (uint8_t)( ~IOD_LCD_RW_BIT );

    result = IOD_LCD_WriteRaw ( this , (uint8_t)( base | IOD_LCD_EN_BIT ) );
    if ( result != I2C_RESULT_OK )
    {
        return result;
    }

    IOD_LCD_WaitLoop ( this->delayLoop );

    result = IOD_LCD_WriteRaw ( this , (uint8_t)( base & (uint8_t)( ~IOD_LCD_EN_BIT ) ) );
    if ( result != I2C_RESULT_OK )
    {
        return result;
    }

    IOD_LCD_WaitLoop ( this->delayLoop );
    return I2C_RESULT_OK;
}

/*-----------------------------------------------------------------------------
    WriteByte
-----------------------------------------------------------------------------*/
static I2C_Result IOD_LCD_WriteByte        ( IOD_I2C_CharDisplay * const this , uint8_t value , uint8_t rs )
{
    I2C_Result result;

    result = IOD_LCD_PulseNibble ( this , (uint8_t)( value >> 4 ) , rs );
    if ( result != I2C_RESULT_OK )
    {
        return result;
    }

    return IOD_LCD_PulseNibble ( this , (uint8_t)( value & 0x0FU ) , rs );
}

/*-----------------------------------------------------------------------------
    WriteCommand
-----------------------------------------------------------------------------*/
static I2C_Result IOD_LCD_WriteCommand     ( IOD_I2C_CharDisplay * const this , uint8_t command )
{
    I2C_Result result;

    result = IOD_LCD_WriteByte ( this , command , 0U );
    if ( result != I2C_RESULT_OK )
    {
        return result;
    }

    if ( ( command == 0x01U ) || ( command == 0x02U ) )
    {
        IOD_LCD_WaitLoop ( this->delayLoop * 20UL );
    }
    else
    {
        IOD_LCD_WaitLoop ( this->delayLoop * 2UL );
    }

    return I2C_RESULT_OK;
}

/*-----------------------------------------------------------------------------
    WriteData
-----------------------------------------------------------------------------*/
static I2C_Result IOD_LCD_WriteData        ( IOD_I2C_CharDisplay * const this , uint8_t data )
{
    I2C_Result result;

    result = IOD_LCD_WriteByte ( this , data , 1U );
    if ( result != I2C_RESULT_OK )
    {
        return result;
    }

    IOD_LCD_WaitLoop ( this->delayLoop );
    return I2C_RESULT_OK;
}

/*-----------------------------------------------------------------------------
    Constructor
-----------------------------------------------------------------------------*/
I2C_Result IOD_I2C_CharDisplay_Constructor ( IOD_I2C_CharDisplay * const this ,
                                              I2C * const i2c ,
                                              uint8_t address7 ,
                                              uint8_t resetPort ,
                                              uint8_t resetPin )
{
    I2C_Result result;

    if ( ( this == NULL ) || ( i2c == NULL ) )
    {
        return I2C_RESULT_INVALID;
    }

    this->i2c       = i2c;
    this->address7  = (uint8_t)( address7 & 0x7FU );
    this->resetPort = resetPort;
    this->resetPin  = resetPin;

    PORT_Constructor  ( &this->resetPinObj , this->resetPort , this->resetPin );
    PORT_SetMode      ( &this->resetPinObj , PORT_MODE_GPIO );
    PORT_SetDirection ( &this->resetPinObj , PORT_DIR_OUTPUT );
    PORT_SetPullup    ( &this->resetPinObj , 0U );

    PORT_Write        ( &this->resetPinObj , PORT_LEVEL_LOW );
    IOD_LCD_WaitLoop  ( this->delayLoop * 20UL );
    PORT_Write        ( &this->resetPinObj , PORT_LEVEL_HIGH );
    IOD_LCD_WaitLoop  ( this->delayLoop * 40UL );

    I2C_SetClock      ( this->i2c , 100000UL );

    result = IOD_LCD_PulseNibble ( this , 0x03U , 0U );
    if ( result != I2C_RESULT_OK )
    {
        return result;
    }
    IOD_LCD_WaitLoop ( this->delayLoop * 20UL );

    result = IOD_LCD_PulseNibble ( this , 0x03U , 0U );
    if ( result != I2C_RESULT_OK )
    {
        return result;
    }
    IOD_LCD_WaitLoop ( this->delayLoop * 20UL );

    result = IOD_LCD_PulseNibble ( this , 0x03U , 0U );
    if ( result != I2C_RESULT_OK )
    {
        return result;
    }
    IOD_LCD_WaitLoop ( this->delayLoop * 10UL );

    result = IOD_LCD_PulseNibble ( this , 0x02U , 0U );
    if ( result != I2C_RESULT_OK )
    {
        return result;
    }

    result = IOD_LCD_WriteCommand ( this , 0x28U );
    if ( result != I2C_RESULT_OK )
    {
        return result;
    }

    result = IOD_LCD_WriteCommand ( this , 0x08U );
    if ( result != I2C_RESULT_OK )
    {
        return result;
    }

    result = IOD_I2C_CharDisplay_Clear ( this );
    if ( result != I2C_RESULT_OK )
    {
        return result;
    }

    result = IOD_LCD_WriteCommand ( this , 0x06U );
    if ( result != I2C_RESULT_OK )
    {
        return result;
    }

    return IOD_LCD_WriteCommand ( this , 0x0CU );
}

/*-----------------------------------------------------------------------------
    Clear
-----------------------------------------------------------------------------*/
I2C_Result IOD_I2C_CharDisplay_Clear       ( IOD_I2C_CharDisplay * const this )
{
    if ( this == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    return IOD_LCD_WriteCommand ( this , 0x01U );
}

/*-----------------------------------------------------------------------------
    SetCursor
-----------------------------------------------------------------------------*/
I2C_Result IOD_I2C_CharDisplay_SetCursor   ( IOD_I2C_CharDisplay * const this , uint8_t row , uint8_t col )
{
    uint8_t ddramAddress;

    if ( this == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    if ( col >= IOD_LCD_WIDTH )
    {
        col = IOD_LCD_WIDTH - 1U;
    }

    if ( row == 0U )
    {
        ddramAddress = col;
    }
    else
    {
        ddramAddress = (uint8_t)( 0x40U + col );
    }

    return IOD_LCD_WriteCommand ( this , (uint8_t)( 0x80U | ddramAddress ) );
}

/*-----------------------------------------------------------------------------
    WriteString
-----------------------------------------------------------------------------*/
I2C_Result IOD_I2C_CharDisplay_WriteString ( IOD_I2C_CharDisplay * const this , const char *text )
{
    I2C_Result result;
    uint8_t index;

    if ( ( this == NULL ) || ( text == NULL ) )
    {
        return I2C_RESULT_INVALID;
    }

    for ( index = 0U; text[index] != '\0'; index++ )
    {
        result = IOD_LCD_WriteData ( this , (uint8_t)text[index] );
        if ( result != I2C_RESULT_OK )
        {
            return result;
        }
    }

    return I2C_RESULT_OK;
}

/*-----------------------------------------------------------------------------
    WriteLine16
-----------------------------------------------------------------------------*/
I2C_Result IOD_I2C_CharDisplay_WriteLine16 ( IOD_I2C_CharDisplay * const this , uint8_t row , const char *text )
{
    I2C_Result result;
    uint8_t index;

    if ( ( this == NULL ) || ( text == NULL ) )
    {
        return I2C_RESULT_INVALID;
    }

    result = IOD_I2C_CharDisplay_SetCursor ( this , row , 0U );
    if ( result != I2C_RESULT_OK )
    {
        return result;
    }

    for ( index = 0U; index < IOD_LCD_WIDTH; index++ )
    {
        if ( text[index] == '\0' )
        {
            break;
        }

        result = IOD_LCD_WriteData ( this , (uint8_t)text[index] );
        if ( result != I2C_RESULT_OK )
        {
            return result;
        }
    }

    for ( ; index < IOD_LCD_WIDTH; index++ )
    {
        result = IOD_LCD_WriteData ( this , (uint8_t)' ' );
        if ( result != I2C_RESULT_OK )
        {
            return result;
        }
    }

    return I2C_RESULT_OK;
}
