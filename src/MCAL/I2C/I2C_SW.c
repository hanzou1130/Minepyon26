/*-------------------------------------------------------------------------------------------------
    Layer       : MCAL
    Module      : I2C_SW
    CPU         : R7F701684 RH850F1KMS-1
    Description : Software I2C backend for I2C class
-------------------------------------------------------------------------------------------------*/

/*-----------------------------------------------------------------------------
    include
-----------------------------------------------------------------------------*/
#include    "I2C_SW.h"

/*-----------------------------------------------------------------------------
    define
-----------------------------------------------------------------------------*/
#define I2C_SW_DEFAULT_DELAY_LOOP  32U

/*-----------------------------------------------------------------------------
    signature
-----------------------------------------------------------------------------*/
static I2C_Result I2C_SW_Open       ( I2C * const this );
static I2C_Result I2C_SW_Close      ( I2C * const this );
static I2C_Result I2C_SW_SetClock   ( I2C * const this , uint32_t clockHz );
static I2C_Result I2C_SW_Write      ( I2C * const this , const uint8_t *txData , uint16_t txSize , uint8_t issueStop );
static I2C_Result I2C_SW_Read       ( I2C * const this , uint8_t *rxData , uint16_t rxSize , uint8_t issueStop );
static I2C_Result I2C_SW_WriteRead  ( I2C * const this , const uint8_t *txData , uint16_t txSize , uint8_t *rxData , uint16_t rxSize );

static void       I2C_SW_Delay      ( I2C_SW * const sw );
static void       I2C_SW_SCL_Low    ( I2C_SW * const sw );
static void       I2C_SW_SCL_Release( I2C_SW * const sw );
static void       I2C_SW_SDA_Low    ( I2C_SW * const sw );
static void       I2C_SW_SDA_Release( I2C_SW * const sw );
static uint8_t    I2C_SW_SDA_Read   ( I2C_SW * const sw );
static void       I2C_SW_Start      ( I2C_SW * const sw );
static void       I2C_SW_Stop       ( I2C_SW * const sw );
static uint8_t    I2C_SW_WriteByte  ( I2C_SW * const sw , uint8_t value );
static uint8_t    I2C_SW_ReadByte   ( I2C_SW * const sw , uint8_t ack );

static const I2C_Ops s_swOps =
{
    I2C_SW_Open,
    I2C_SW_Close,
    I2C_SW_SetClock,
    I2C_SW_Write,
    I2C_SW_Read,
    I2C_SW_WriteRead
};

/*-----------------------------------------------------------------------------
    InitConfig
-----------------------------------------------------------------------------*/
void I2C_SW_InitConfig               ( I2C_SW * const this ,
                                       uint8_t sclPort , uint8_t sclPin ,
                                       uint8_t sdaPort , uint8_t sdaPin )
{
    PORT_Constructor( &this->scl , sclPort , sclPin );
    PORT_Constructor( &this->sda , sdaPort , sdaPin );

    this->delayLoop = I2C_SW_DEFAULT_DELAY_LOOP;
    this->opened = 0U;
}

/*-----------------------------------------------------------------------------
    Attach
-----------------------------------------------------------------------------*/
void I2C_SW_Attach                   ( I2C * const i2c , I2C_SW * const sw )
{
    if ( ( i2c == NULL ) || ( sw == NULL ) )
    {
        return;
    }

    I2C_SetOps( i2c , &s_swOps , sw );
}

/*-----------------------------------------------------------------------------
    Open
-----------------------------------------------------------------------------*/
static I2C_Result I2C_SW_Open        ( I2C * const this )
{
    I2C_SW *sw;

    sw = ( I2C_SW * )this->context;

    if ( sw == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    PORT_SetMode      ( &sw->scl , PORT_MODE_GPIO );
    PORT_SetMode      ( &sw->sda , PORT_MODE_GPIO );
    PORT_SetPullup    ( &sw->scl , 1U );
    PORT_SetPullup    ( &sw->sda , 1U );

    I2C_SW_SCL_Release( sw );
    I2C_SW_SDA_Release( sw );

    sw->opened = 1U;

    return I2C_RESULT_OK;
}

/*-----------------------------------------------------------------------------
    Close
-----------------------------------------------------------------------------*/
static I2C_Result I2C_SW_Close       ( I2C * const this )
{
    I2C_SW *sw;

    sw = ( I2C_SW * )this->context;

    if ( sw == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    I2C_SW_SCL_Release( sw );
    I2C_SW_SDA_Release( sw );
    sw->opened = 0U;

    return I2C_RESULT_OK;
}

/*-----------------------------------------------------------------------------
    SetClock
-----------------------------------------------------------------------------*/
static I2C_Result I2C_SW_SetClock    ( I2C * const this , uint32_t clockHz )
{
    I2C_SW *sw;
    uint32_t delayLoop;

    sw = ( I2C_SW * )this->context;

    if ( sw == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    if ( clockHz == 0UL )
    {
        return I2C_RESULT_INVALID;
    }

    delayLoop = ( 1000000UL / clockHz ) + 1UL;

    if ( delayLoop > 65535UL )
    {
        delayLoop = 65535UL;
    }

    if ( delayLoop < 2UL )
    {
        delayLoop = 2UL;
    }

    sw->delayLoop = ( uint16_t )delayLoop;

    return I2C_RESULT_OK;
}

/*-----------------------------------------------------------------------------
    Write
-----------------------------------------------------------------------------*/
static I2C_Result I2C_SW_Write       ( I2C * const this , const uint8_t *txData , uint16_t txSize , uint8_t issueStop )
{
    I2C_SW *sw;
    uint16_t i;
    uint8_t addressByte;

    sw = ( I2C_SW * )this->context;

    if ( ( sw == NULL ) || ( sw->opened == 0U ) )
    {
        return I2C_RESULT_NOT_READY;
    }

    addressByte = ( uint8_t )( ( this->slaveAddress7 << 1U ) | 0U );

    I2C_SW_Start( sw );

    if ( I2C_SW_WriteByte( sw , addressByte ) == 0U )
    {
        I2C_SW_Stop( sw );
        return I2C_RESULT_NACK;
    }

    for ( i = 0U ; i < txSize ; i++ )
    {
        if ( I2C_SW_WriteByte( sw , txData[ i ] ) == 0U )
        {
            I2C_SW_Stop( sw );
            return I2C_RESULT_NACK;
        }
    }

    if ( issueStop != 0U )
    {
        I2C_SW_Stop( sw );
    }

    return I2C_RESULT_OK;
}

/*-----------------------------------------------------------------------------
    Read
-----------------------------------------------------------------------------*/
static I2C_Result I2C_SW_Read        ( I2C * const this , uint8_t *rxData , uint16_t rxSize , uint8_t issueStop )
{
    I2C_SW *sw;
    uint16_t i;
    uint8_t addressByte;

    sw = ( I2C_SW * )this->context;

    if ( ( sw == NULL ) || ( sw->opened == 0U ) )
    {
        return I2C_RESULT_NOT_READY;
    }

    addressByte = ( uint8_t )( ( this->slaveAddress7 << 1U ) | 1U );

    I2C_SW_Start( sw );

    if ( I2C_SW_WriteByte( sw , addressByte ) == 0U )
    {
        I2C_SW_Stop( sw );
        return I2C_RESULT_NACK;
    }

    for ( i = 0U ; i < rxSize ; i++ )
    {
        rxData[ i ] = I2C_SW_ReadByte( sw , ( i < ( uint16_t )( rxSize - 1U ) ) ? 1U : 0U );
    }

    if ( issueStop != 0U )
    {
        I2C_SW_Stop( sw );
    }

    return I2C_RESULT_OK;
}

/*-----------------------------------------------------------------------------
    WriteRead
-----------------------------------------------------------------------------*/
static I2C_Result I2C_SW_WriteRead   ( I2C * const this , const uint8_t *txData , uint16_t txSize , uint8_t *rxData , uint16_t rxSize )
{
    I2C_SW *sw;
    uint16_t i;
    uint8_t addressWrite;
    uint8_t addressRead;

    sw = ( I2C_SW * )this->context;

    if ( ( sw == NULL ) || ( sw->opened == 0U ) )
    {
        return I2C_RESULT_NOT_READY;
    }

    addressWrite = ( uint8_t )( ( this->slaveAddress7 << 1U ) | 0U );
    addressRead  = ( uint8_t )( ( this->slaveAddress7 << 1U ) | 1U );

    I2C_SW_Start( sw );

    if ( I2C_SW_WriteByte( sw , addressWrite ) == 0U )
    {
        I2C_SW_Stop( sw );
        return I2C_RESULT_NACK;
    }

    for ( i = 0U ; i < txSize ; i++ )
    {
        if ( I2C_SW_WriteByte( sw , txData[ i ] ) == 0U )
        {
            I2C_SW_Stop( sw );
            return I2C_RESULT_NACK;
        }
    }

    I2C_SW_Start( sw );

    if ( I2C_SW_WriteByte( sw , addressRead ) == 0U )
    {
        I2C_SW_Stop( sw );
        return I2C_RESULT_NACK;
    }

    for ( i = 0U ; i < rxSize ; i++ )
    {
        rxData[ i ] = I2C_SW_ReadByte( sw , ( i < ( uint16_t )( rxSize - 1U ) ) ? 1U : 0U );
    }

    I2C_SW_Stop( sw );

    return I2C_RESULT_OK;
}

/*-----------------------------------------------------------------------------
    Delay
-----------------------------------------------------------------------------*/
static void I2C_SW_Delay             ( I2C_SW * const sw )
{
    volatile uint16_t i;

    for ( i = 0U ; i < sw->delayLoop ; i++ )
    {
    }
}

/*-----------------------------------------------------------------------------
    Line Control
-----------------------------------------------------------------------------*/
static void I2C_SW_SCL_Low           ( I2C_SW * const sw )
{
    PORT_Write        ( &sw->scl , PORT_LEVEL_LOW );
    PORT_SetDirection ( &sw->scl , PORT_DIR_OUTPUT );
}

static void I2C_SW_SCL_Release       ( I2C_SW * const sw )
{
    PORT_SetDirection ( &sw->scl , PORT_DIR_INPUT );
}

static void I2C_SW_SDA_Low           ( I2C_SW * const sw )
{
    PORT_Write        ( &sw->sda , PORT_LEVEL_LOW );
    PORT_SetDirection ( &sw->sda , PORT_DIR_OUTPUT );
}

static void I2C_SW_SDA_Release       ( I2C_SW * const sw )
{
    PORT_SetDirection ( &sw->sda , PORT_DIR_INPUT );
}

static uint8_t I2C_SW_SDA_Read       ( I2C_SW * const sw )
{
    return ( PORT_Read( &sw->sda ) == PORT_LEVEL_HIGH ) ? 1U : 0U;
}

/*-----------------------------------------------------------------------------
    Start Stop
-----------------------------------------------------------------------------*/
static void I2C_SW_Start             ( I2C_SW * const sw )
{
    I2C_SW_SDA_Release( sw );
    I2C_SW_SCL_Release( sw );
    I2C_SW_Delay      ( sw );
    I2C_SW_SDA_Low    ( sw );
    I2C_SW_Delay      ( sw );
    I2C_SW_SCL_Low    ( sw );
    I2C_SW_Delay      ( sw );
}

static void I2C_SW_Stop              ( I2C_SW * const sw )
{
    I2C_SW_SDA_Low    ( sw );
    I2C_SW_Delay      ( sw );
    I2C_SW_SCL_Release( sw );
    I2C_SW_Delay      ( sw );
    I2C_SW_SDA_Release( sw );
    I2C_SW_Delay      ( sw );
}

/*-----------------------------------------------------------------------------
    Byte Access
-----------------------------------------------------------------------------*/
static uint8_t I2C_SW_WriteByte      ( I2C_SW * const sw , uint8_t value )
{
    uint8_t bit;
    uint8_t ack;

    for ( bit = 0U ; bit < 8U ; bit++ )
    {
        if ( ( value & 0x80U ) == 0U )
        {
            I2C_SW_SDA_Low( sw );
        }
        else
        {
            I2C_SW_SDA_Release( sw );
        }

        I2C_SW_Delay      ( sw );
        I2C_SW_SCL_Release( sw );
        I2C_SW_Delay      ( sw );
        I2C_SW_SCL_Low    ( sw );
        I2C_SW_Delay      ( sw );

        value <<= 1U;
    }

    I2C_SW_SDA_Release( sw );
    I2C_SW_Delay      ( sw );
    I2C_SW_SCL_Release( sw );
    I2C_SW_Delay      ( sw );
    ack = ( I2C_SW_SDA_Read( sw ) == 0U ) ? 1U : 0U;
    I2C_SW_SCL_Low    ( sw );
    I2C_SW_Delay      ( sw );

    return ack;
}

static uint8_t I2C_SW_ReadByte       ( I2C_SW * const sw , uint8_t ack )
{
    uint8_t bit;
    uint8_t value;

    value = 0U;
    I2C_SW_SDA_Release( sw );

    for ( bit = 0U ; bit < 8U ; bit++ )
    {
        value <<= 1U;
        I2C_SW_Delay      ( sw );
        I2C_SW_SCL_Release( sw );
        I2C_SW_Delay      ( sw );

        if ( I2C_SW_SDA_Read( sw ) != 0U )
        {
            value |= 1U;
        }

        I2C_SW_SCL_Low( sw );
        I2C_SW_Delay  ( sw );
    }

    if ( ack != 0U )
    {
        I2C_SW_SDA_Low( sw );
    }
    else
    {
        I2C_SW_SDA_Release( sw );
    }

    I2C_SW_Delay      ( sw );
    I2C_SW_SCL_Release( sw );
    I2C_SW_Delay      ( sw );
    I2C_SW_SCL_Low    ( sw );
    I2C_SW_Delay      ( sw );
    I2C_SW_SDA_Release( sw );

    return value;
}
