/*-------------------------------------------------------------------------------------------------
    Layer       : IOD
    Module      : LCD2004
    CPU         : R7F701684 RH850F1KMS-1
    Description : I2C Character Display Driver
-------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------
    include
-------------------------------------------------------------------------------------------------*/
#include "LCD2004.h"

/*-------------------------------------------------------------------------------------------------
    define
-------------------------------------------------------------------------------------------------*/
#define LCD_DEFAULT_ADDRESS7      0x27U
#define LCD_DEFAULT_DELAY_LOOP    10UL
#define LCD_WIDTH                 16U

#define LCD_RS_BIT                ( 1U << 0 )
#define LCD_RW_BIT                ( 1U << 1 )
#define LCD_EN_BIT                ( 1U << 2 )
#define LCD_BL_BIT                ( 1U << 3 )

/*-------------------------------------------------------------------------------------------------
    signature
-------------------------------------------------------------------------------------------------*/
static void       LCD_WaitLoop         ( uint32_t loop );
static I2C_Result LCD_WriteRaw         ( LCD2004 * const this , uint8_t data );
static I2C_Result LCD_WriteBurst       ( LCD2004 * const this , const uint8_t *data , uint16_t size );
static I2C_Result LCD_PulseNibble      ( LCD2004 * const this , uint8_t nibble4 , uint8_t rs );
static I2C_Result LCD_WriteByte        ( LCD2004 * const this , uint8_t value , uint8_t rs );
static I2C_Result LCD_WriteCommand     ( LCD2004 * const this , uint8_t command );
static I2C_Result LCD_WriteData        ( LCD2004 * const this , uint8_t data );

/*-------------------------------------------------------------------------------------------------
    WaitLoop
-------------------------------------------------------------------------------------------------*/
static void LCD_WaitLoop               ( uint32_t loop )
{
    volatile uint32_t index;

    for ( index = 0U; index < loop; index++ )
    {
    }
}

/*-------------------------------------------------------------------------------------------------
    InitConfig
-------------------------------------------------------------------------------------------------*/
void LCD_InitConfig                    ( LCD2004 * const this )
{
    if ( this == NULL )
    {
        return;
    }

    this->i2c        = NULL;
    this->address7   = LCD_DEFAULT_ADDRESS7;
    this->resetPort  = 1U;
    this->resetPin   = 0U;
    this->backlightOn = 1U;
    this->delayLoop  = LCD_DEFAULT_DELAY_LOOP;
    this->lastResult = I2C_RESULT_NOT_READY;
}

/*-------------------------------------------------------------------------------------------------
    Connect
-------------------------------------------------------------------------------------------------*/
void LCD_Connect                       ( LCD2004 * const this , I2C * const i2c )
{
    this->i2c = i2c;
}

/*-------------------------------------------------------------------------------------------------
    WriteRaw
-------------------------------------------------------------------------------------------------*/
static I2C_Result LCD_WriteRaw         ( LCD2004 * const this , uint8_t data )
{
    I2C_Result result;

    I2C_SetAddress7 ( this->i2c , this->address7 );
    result = I2C_Write ( this->i2c , &data , 1U , 1U );
    this->lastResult = result;

    return result;
}

/*-------------------------------------------------------------------------------------------------
    WriteBurst
-------------------------------------------------------------------------------------------------*/
static I2C_Result LCD_WriteBurst       ( LCD2004 * const this , const uint8_t *data , uint16_t size )
{
    I2C_Result result;

    I2C_SetAddress7 ( this->i2c , this->address7 );
    result = I2C_Write ( this->i2c , data , size , 1U );
    this->lastResult = result;

    return result;
}

/*-------------------------------------------------------------------------------------------------
    PulseNibble
-------------------------------------------------------------------------------------------------*/
static I2C_Result LCD_PulseNibble      ( LCD2004 * const this , uint8_t nibble4 , uint8_t rs )
{
    uint8_t base;
    uint8_t seq[ 2 ];
    I2C_Result result;

    base = (uint8_t)( ( nibble4 & 0x0FU ) << 4 );

    if ( this->backlightOn != 0U )
    {
        base |= LCD_BL_BIT;
    }

    if ( rs != 0U )
    {
        base |= LCD_RS_BIT;
    }

    base &= (uint8_t)( ~LCD_RW_BIT );

    seq[ 0 ] = (uint8_t)( base | LCD_EN_BIT );
    seq[ 1 ] = (uint8_t)( base & (uint8_t)( ~LCD_EN_BIT ) );

    result = LCD_WriteBurst ( this , seq , 2U );
    if ( result != I2C_RESULT_OK )
    {
        return result;
    }

    LCD_WaitLoop ( this->delayLoop );
    return I2C_RESULT_OK;
}

/*-------------------------------------------------------------------------------------------------
    WriteByte
-------------------------------------------------------------------------------------------------*/
static I2C_Result LCD_WriteByte        ( LCD2004 * const this , uint8_t value , uint8_t rs )
{
    uint8_t highBase;
    uint8_t lowBase;
    uint8_t seq[ 4 ];
    I2C_Result result;

    highBase = (uint8_t)( ( (uint8_t)( value >> 4 ) & 0x0FU ) << 4 );
    lowBase  = (uint8_t)( ( value & 0x0FU ) << 4 );

    if ( this->backlightOn != 0U )
    {
        highBase |= LCD_BL_BIT;
        lowBase  |= LCD_BL_BIT;
    }

    if ( rs != 0U )
    {
        highBase |= LCD_RS_BIT;
        lowBase  |= LCD_RS_BIT;
    }

    highBase &= (uint8_t)( ~LCD_RW_BIT );
    lowBase  &= (uint8_t)( ~LCD_RW_BIT );

    seq[ 0 ] = (uint8_t)( highBase | LCD_EN_BIT );
    seq[ 1 ] = (uint8_t)( highBase & (uint8_t)( ~LCD_EN_BIT ) );
    seq[ 2 ] = (uint8_t)( lowBase | LCD_EN_BIT );
    seq[ 3 ] = (uint8_t)( lowBase & (uint8_t)( ~LCD_EN_BIT ) );

    result = LCD_WriteBurst ( this , seq , 4U );
    if ( result != I2C_RESULT_OK )
    {
        return result;
    }

    LCD_WaitLoop ( this->delayLoop );

    return I2C_RESULT_OK;
}

/*-------------------------------------------------------------------------------------------------
    WriteCommand
-------------------------------------------------------------------------------------------------*/
static I2C_Result LCD_WriteCommand     ( LCD2004 * const this , uint8_t command )
{
    I2C_Result result;

    result = LCD_WriteByte ( this , command , 0U );
    if ( result != I2C_RESULT_OK )
    {
        return result;
    }

    if ( ( command == 0x01U ) || ( command == 0x02U ) )
    {
        LCD_WaitLoop ( this->delayLoop * 20UL );
    }
    else
    {
        LCD_WaitLoop ( this->delayLoop * 2UL );
    }

    return I2C_RESULT_OK;
}

/*-------------------------------------------------------------------------------------------------
    WriteData
-------------------------------------------------------------------------------------------------*/
static I2C_Result LCD_WriteData        ( LCD2004 * const this , uint8_t data )
{
    I2C_Result result;

    result = LCD_WriteByte ( this , data , 1U );
    if ( result != I2C_RESULT_OK )
    {
        return result;
    }

    LCD_WaitLoop ( this->delayLoop );
    return I2C_RESULT_OK;
}

/*-------------------------------------------------------------------------------------------------
    Constructor
-------------------------------------------------------------------------------------------------*/
void LCD_Constructor                   ( LCD2004 * const this , I2C * const i2c , uint8_t address7 )
{
    I2C_Result result;

    LCD_Connect      ( this , i2c );
    this->address7  = (uint8_t)( address7 & 0x7FU );

    PORT_Constructor    ( &this->resetPinObj , this->resetPort , this->resetPin );
    PORT_SetMode        ( &this->resetPinObj , PORT_MODE_GPIO );
    PORT_SetDirection   ( &this->resetPinObj , PORT_DIR_OUTPUT );
    PORT_SetPullup      ( &this->resetPinObj , 0U );

    PORT_Write          ( &this->resetPinObj , PORT_LEVEL_LOW );
    LCD_WaitLoop        ( this->delayLoop * 20UL );
    PORT_Write          ( &this->resetPinObj , PORT_LEVEL_HIGH );
    LCD_WaitLoop        ( this->delayLoop * 40UL );

    result = I2C_SetClock ( this->i2c , 100000UL );
    if ( result != I2C_RESULT_OK )
    {
        this->lastResult = result;
        return;
    }

    result = LCD_PulseNibble ( this , 0x03U , 0U );
    if ( result != I2C_RESULT_OK )
    {
        this->lastResult = result;
        return;
    }
    LCD_WaitLoop        ( this->delayLoop * 20UL );

    result = LCD_PulseNibble ( this , 0x03U , 0U );
    if ( result != I2C_RESULT_OK )
    {
        this->lastResult = result;
        return;
    }
    LCD_WaitLoop ( this->delayLoop * 20UL );

    result = LCD_PulseNibble ( this , 0x03U , 0U );
    if ( result != I2C_RESULT_OK )
    {
        this->lastResult = result;
        return;
    }
    LCD_WaitLoop ( this->delayLoop * 10UL );

    result = LCD_PulseNibble ( this , 0x02U , 0U );
    if ( result != I2C_RESULT_OK )
    {
        this->lastResult = result;
        return;
    }

    result = LCD_WriteCommand ( this , 0x28U );
    if ( result != I2C_RESULT_OK )
    {
        this->lastResult = result;
        return;
    }

    result = LCD_WriteCommand ( this , 0x08U );
    if ( result != I2C_RESULT_OK )
    {
        this->lastResult = result;
        return;
    }

    result = LCD_Clear ( this );
    if ( result != I2C_RESULT_OK )
    {
        this->lastResult = result;
        return;
    }

    result = LCD_WriteCommand ( this , 0x06U );
    if ( result != I2C_RESULT_OK )
    {
        this->lastResult = result;
        return;
    }

    this->lastResult = LCD_WriteCommand ( this , 0x0CU );
}

/*-------------------------------------------------------------------------------------------------
    Clear
-------------------------------------------------------------------------------------------------*/
I2C_Result LCD_Clear                   ( LCD2004 * const this )
{
    if ( this == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    return LCD_WriteCommand ( this , 0x01U );
}

/*-------------------------------------------------------------------------------------------------
    SetCursor
-------------------------------------------------------------------------------------------------*/
I2C_Result LCD_SetCursor               ( LCD2004 * const this , uint8_t row , uint8_t col )
{
    uint8_t ddramAddress;

    if ( this == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    if ( col >= LCD_WIDTH )
    {
        col = LCD_WIDTH - 1U;
    }

    if ( row == 0U )
    {
        ddramAddress = col;
    }
    else
    {
        ddramAddress = (uint8_t)( 0x40U + col );
    }

    return LCD_WriteCommand ( this , (uint8_t)( 0x80U | ddramAddress ) );
}

/*-------------------------------------------------------------------------------------------------
    WriteString
-------------------------------------------------------------------------------------------------*/
I2C_Result LCD_WriteString             ( LCD2004 * const this , const char *text )
{
    I2C_Result result;
    uint8_t index;

    for ( index = 0U; text[index] != '\0'; index++ )
    {
        result = LCD_WriteData ( this , (uint8_t)text[index] );
        if ( result != I2C_RESULT_OK )
        {
            return result;
        }
    }

    return I2C_RESULT_OK;
}

/*-------------------------------------------------------------------------------------------------
    WriteLine16
-------------------------------------------------------------------------------------------------*/
I2C_Result LCD_WriteLine16             ( LCD2004 * const this , uint8_t row , const char *text )
{
    I2C_Result result;
    uint8_t index;

    if ( ( this == NULL ) || ( text == NULL ) )
    {
        return I2C_RESULT_INVALID;
    }

    result = LCD_SetCursor ( this , row , 0U );
    if ( result != I2C_RESULT_OK )
    {
        return result;
    }

    for ( index = 0U; index < LCD_WIDTH; index++ )
    {
        if ( text[index] == '\0' )
        {
            break;
        }

        result = LCD_WriteData ( this , (uint8_t)text[index] );
        if ( result != I2C_RESULT_OK )
        {
            return result;
        }
    }

    for ( ; index < LCD_WIDTH; index++ )
    {
        result = LCD_WriteData ( this , (uint8_t)' ' );
        if ( result != I2C_RESULT_OK )
        {
            return result;
        }
    }

    return I2C_RESULT_OK;
}
