/*-------------------------------------------------------------------------------------------------
    Layer       : MCAL
    Module      : I2C
    CPU         : R7F701684 RH850F1KMS-1
    Description : I2C Base Class
-------------------------------------------------------------------------------------------------*/

/*-----------------------------------------------------------------------------
    include
-----------------------------------------------------------------------------*/
#include    "I2C.h"

/*-----------------------------------------------------------------------------
    define
-----------------------------------------------------------------------------*/
#define I2C_DEFAULT_CLOCK_HZ      100000UL
#define I2C_DEFAULT_TIMEOUT_LOOP  100000UL

/*-----------------------------------------------------------------------------
    signature
-----------------------------------------------------------------------------*/
static I2C_Result I2C_CheckTxArgs ( const uint8_t *txData , uint16_t txSize );
static I2C_Result I2C_CheckRxArgs ( uint8_t *rxData , uint16_t rxSize );

/*-----------------------------------------------------------------------------
    InitConfig
-----------------------------------------------------------------------------*/
void       I2C_InitConfig          ( I2C * const this )
{
    this->channel       = 0U;
    this->slaveAddress7 = 0x50U;
    this->clockHz       = I2C_DEFAULT_CLOCK_HZ;
    this->timeoutLoop   = I2C_DEFAULT_TIMEOUT_LOOP;
    this->ops           = NULL;
    this->context       = NULL;
    this->opened        = 0U;
}

/*-----------------------------------------------------------------------------
    Constructor
-----------------------------------------------------------------------------*/
I2C_Result I2C_Constructor         ( I2C * const this )
{
    I2C_Result result;

    if ( this == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    this->opened = 0U;

    if ( ( this->ops != NULL ) && ( this->ops->Open != NULL ) )
    {
        result = this->ops->Open( this );

        if ( result != I2C_RESULT_OK )
        {
            return result;
        }

        this->opened = 1U;
    }

    return I2C_RESULT_OK;
}

/*-----------------------------------------------------------------------------
    Destructor
-----------------------------------------------------------------------------*/
I2C_Result I2C_Destructor          ( I2C * const this )
{
    I2C_Result result;

    if ( this == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    result = I2C_RESULT_OK;

    if ( ( this->opened != 0U ) && ( this->ops != NULL ) && ( this->ops->Close != NULL ) )
    {
        result = this->ops->Close( this );
    }

    this->opened = 0U;

    return result;
}

/*-----------------------------------------------------------------------------
    SetOps
-----------------------------------------------------------------------------*/
void       I2C_SetOps              ( I2C * const this , const I2C_Ops *ops , void *context )
{
    if ( this == NULL )
    {
        return;
    }

    this->ops     = ops;
    this->context = context;
}

/*-----------------------------------------------------------------------------
    SetAddress7
-----------------------------------------------------------------------------*/
void       I2C_SetAddress7         ( I2C * const this , uint8_t address7 )
{
    if ( this == NULL )
    {
        return;
    }

    this->slaveAddress7 = ( uint8_t )( address7 & 0x7FU );
}

/*-----------------------------------------------------------------------------
    SetClock
-----------------------------------------------------------------------------*/
I2C_Result I2C_SetClock            ( I2C * const this , uint32_t clockHz )
{
    if ( this == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    this->clockHz = clockHz;

    if ( ( this->ops != NULL ) && ( this->ops->SetClock != NULL ) )
    {
        return this->ops->SetClock( this , clockHz );
    }

    return I2C_RESULT_OK;
}

/*-----------------------------------------------------------------------------
    SetTimeoutLoop
-----------------------------------------------------------------------------*/
void       I2C_SetTimeoutLoop      ( I2C * const this , uint32_t timeoutLoop )
{
    if ( this == NULL )
    {
        return;
    }

    this->timeoutLoop = timeoutLoop;
}

/*-----------------------------------------------------------------------------
    Write
-----------------------------------------------------------------------------*/
I2C_Result I2C_Write               ( I2C * const this , const uint8_t *txData , uint16_t txSize , uint8_t issueStop )
{
    I2C_Result result;

    ( void )issueStop;

    if ( this == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    result = I2C_CheckTxArgs( txData , txSize );

    if ( result != I2C_RESULT_OK )
    {
        return result;
    }

    if ( this->opened == 0U )
    {
        return I2C_RESULT_NOT_READY;
    }

    if ( ( this->ops == NULL ) || ( this->ops->Write == NULL ) )
    {
        return I2C_RESULT_UNSUPPORTED;
    }

    return this->ops->Write( this , txData , txSize , issueStop );
}

/*-----------------------------------------------------------------------------
    Read
-----------------------------------------------------------------------------*/
I2C_Result I2C_Read                ( I2C * const this , uint8_t *rxData , uint16_t rxSize , uint8_t issueStop )
{
    I2C_Result result;

    ( void )issueStop;

    if ( this == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    result = I2C_CheckRxArgs( rxData , rxSize );

    if ( result != I2C_RESULT_OK )
    {
        return result;
    }

    if ( this->opened == 0U )
    {
        return I2C_RESULT_NOT_READY;
    }

    if ( ( this->ops == NULL ) || ( this->ops->Read == NULL ) )
    {
        return I2C_RESULT_UNSUPPORTED;
    }

    return this->ops->Read( this , rxData , rxSize , issueStop );
}

/*-----------------------------------------------------------------------------
    WriteRead
-----------------------------------------------------------------------------*/
I2C_Result I2C_WriteRead           ( I2C * const this ,
                                     const uint8_t *txData , uint16_t txSize ,
                                     uint8_t *rxData , uint16_t rxSize )
{
    I2C_Result result;

    if ( this == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    result = I2C_CheckTxArgs( txData , txSize );

    if ( result != I2C_RESULT_OK )
    {
        return result;
    }

    result = I2C_CheckRxArgs( rxData , rxSize );

    if ( result != I2C_RESULT_OK )
    {
        return result;
    }

    if ( this->opened == 0U )
    {
        return I2C_RESULT_NOT_READY;
    }

    if ( ( this->ops == NULL ) || ( this->ops->WriteRead == NULL ) )
    {
        return I2C_RESULT_UNSUPPORTED;
    }

    return this->ops->WriteRead( this , txData , txSize , rxData , rxSize );
}

/*-----------------------------------------------------------------------------
    CheckTxArgs
-----------------------------------------------------------------------------*/
static I2C_Result I2C_CheckTxArgs  ( const uint8_t *txData , uint16_t txSize )
{
    if ( txSize == 0U )
    {
        return I2C_RESULT_INVALID;
    }

    if ( txData == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    return I2C_RESULT_OK;
}

/*-----------------------------------------------------------------------------
    CheckRxArgs
-----------------------------------------------------------------------------*/
static I2C_Result I2C_CheckRxArgs  ( uint8_t *rxData , uint16_t rxSize )
{
    if ( rxSize == 0U )
    {
        return I2C_RESULT_INVALID;
    }

    if ( rxData == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    return I2C_RESULT_OK;
}
