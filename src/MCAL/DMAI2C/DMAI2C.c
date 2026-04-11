/*-------------------------------------------------------------------------------------------------
    Layer       : MCAL
    Module      : DMAI2C
    CPU         : R7F701684 RH850F1KMS-1
    Description : DMA-enabled I2C backend (RIIC bridge)
-------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------
    include
-------------------------------------------------------------------------------------------------*/
#include    "DMAI2C.h"

/*-------------------------------------------------------------------------------------------------
    signature
-------------------------------------------------------------------------------------------------*/
static I2C_Result I2C_DMA_Open           ( I2C * const this );
static I2C_Result I2C_DMA_Close          ( I2C * const this );
static I2C_Result I2C_DMA_SetClock       ( I2C * const this , uint32_t clockHz );
static I2C_Result I2C_DMA_Write          ( I2C * const this , const uint8_t *txData , uint16_t txSize , uint8_t issueStop );
static I2C_Result I2C_DMA_Read           ( I2C * const this , uint8_t *rxData , uint16_t rxSize , uint8_t issueStop );
static I2C_Result I2C_DMA_WriteRead      ( I2C * const this , const uint8_t *txData , uint16_t txSize , uint8_t *rxData , uint16_t rxSize );
static uint16_t   I2C_DMA_CopyToTxShadow ( I2C_DMA * const dma , const uint8_t *src , uint16_t size );
static uint16_t   I2C_DMA_CopyFromRxShadow ( I2C_DMA * const dma , uint8_t *dst , uint16_t size );
static DMA_Result I2C_DMA_MemoryCopy     ( DMA * const dmaObj , uintptr_t src , uintptr_t dst , uint16_t size );

static const I2C_Ops s_dmaOps =
{
    I2C_DMA_Open,
    I2C_DMA_Close,
    I2C_DMA_SetClock,
    I2C_DMA_Write,
    I2C_DMA_Read,
    I2C_DMA_WriteRead
};

/*-------------------------------------------------------------------------------------------------
    InitConfig
-------------------------------------------------------------------------------------------------*/
void I2C_DMA_InitConfig               ( I2C_DMA * const this , uint8_t channel )
{
    if ( this == NULL )
    {
        return;
    }

    this->channel = channel;
    this->opened  = 0U;
    this->txDmaReady = 0U;
    this->rxDmaReady = 0U;
    this->lastTxUsedDma = 0U;
    this->lastRxUsedDma = 0U;
    this->lastTxSize    = 0U;
    this->lastRxSize    = 0U;
    this->txDma   = NULL;
    this->rxDma   = NULL;

    I2C_RIIC_InitConfig( &this->bridgeRIIC , channel );
    I2C_RIIC_Attach    ( &this->bridgeI2C , &this->bridgeRIIC );
}

/*-------------------------------------------------------------------------------------------------
    AttachDma
-------------------------------------------------------------------------------------------------*/
void I2C_DMA_AttachDma                ( I2C_DMA * const this , DMA * const txDma , DMA * const rxDma )
{
    if ( this == NULL )
    {
        return;
    }

    this->txDma = txDma;
    this->rxDma = rxDma;
}

/*-------------------------------------------------------------------------------------------------
    Attach
-------------------------------------------------------------------------------------------------*/
void I2C_DMA_Attach                   ( I2C * const i2c , I2C_DMA * const dma )
{
    if ( ( i2c == NULL ) || ( dma == NULL ) )
    {
        return;
    }

    i2c->channel = dma->channel;
    I2C_SetOps( i2c , &s_dmaOps , dma );
}

/*-------------------------------------------------------------------------------------------------
    Open
-------------------------------------------------------------------------------------------------*/
static I2C_Result I2C_DMA_Open        ( I2C * const this )
{
    I2C_DMA *dma;

    if ( this == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    dma = ( I2C_DMA * )this->context;

    if ( dma == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    I2C_RIIC_InitConfig( &dma->bridgeRIIC , dma->channel );
    I2C_RIIC_Attach    ( &dma->bridgeI2C , &dma->bridgeRIIC );

    I2C_Constructor( &dma->bridgeI2C );

    if ( dma->bridgeI2C.opened == 0U )
    {
        return I2C_RESULT_NOT_READY;
    }

    dma->opened = 1U;

    dma->txDmaReady = 0U;
    dma->rxDmaReady = 0U;

    if ( dma->txDma != NULL )
    {
        DMA_Constructor( dma->txDma );

        if ( dma->txDma->opened != 0U )
        {
            dma->txDmaReady = 1U;
        }
    }

    if ( dma->rxDma != NULL )
    {
        DMA_Constructor( dma->rxDma );

        if ( dma->rxDma->opened != 0U )
        {
            dma->rxDmaReady = 1U;
        }
    }

    return I2C_SetClock( &dma->bridgeI2C , this->clockHz );
}

/*-------------------------------------------------------------------------------------------------
    Close
-------------------------------------------------------------------------------------------------*/
static I2C_Result I2C_DMA_Close       ( I2C * const this )
{
    I2C_DMA *dma;
    I2C_Result result;

    if ( this == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    dma = ( I2C_DMA * )this->context;

    if ( dma == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    result = I2C_Destructor( &dma->bridgeI2C );

    if ( dma->txDmaReady != 0U )
    {
        ( void )DMA_Destructor( dma->txDma );
    }

    if ( dma->rxDmaReady != 0U )
    {
        ( void )DMA_Destructor( dma->rxDma );
    }

    dma->txDmaReady = 0U;
    dma->rxDmaReady = 0U;
    dma->opened = 0U;

    return result;
}

/*-------------------------------------------------------------------------------------------------
    SetClock
-------------------------------------------------------------------------------------------------*/
static I2C_Result I2C_DMA_SetClock    ( I2C * const this , uint32_t clockHz )
{
    I2C_DMA *dma;

    if ( this == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    dma = ( I2C_DMA * )this->context;

    if ( ( dma == NULL ) || ( dma->opened == 0U ) )
    {
        return I2C_RESULT_NOT_READY;
    }

    return I2C_SetClock( &dma->bridgeI2C , clockHz );
}

/*-------------------------------------------------------------------------------------------------
    Write
-------------------------------------------------------------------------------------------------*/
static I2C_Result I2C_DMA_Write       ( I2C * const this , const uint8_t *txData , uint16_t txSize , uint8_t issueStop )
{
    I2C_DMA *dma;
    const uint8_t *txPtr;
    uint16_t useSize;

    if ( this == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    dma = ( I2C_DMA * )this->context;

    if ( ( dma == NULL ) || ( dma->opened == 0U ) )
    {
        return I2C_RESULT_NOT_READY;
    }

    I2C_SetAddress7( &dma->bridgeI2C , this->slaveAddress7 );

    dma->lastTxUsedDma = 0U;
    dma->lastTxSize    = txSize;

    txPtr = txData;
    useSize = txSize;

    if ( ( txData != NULL ) && ( txSize > 0U ) && ( txSize <= ( uint16_t )sizeof( dma->txShadow ) ) )
    {
        useSize = I2C_DMA_CopyToTxShadow( dma , txData , txSize );
        txPtr   = dma->txShadow;

        if ( dma->txDmaReady != 0U )
        {
            dma->lastTxUsedDma = 1U;
        }
    }

    return I2C_Write( &dma->bridgeI2C , txPtr , useSize , issueStop );
}

/*-------------------------------------------------------------------------------------------------
    Read
-------------------------------------------------------------------------------------------------*/
static I2C_Result I2C_DMA_Read        ( I2C * const this , uint8_t *rxData , uint16_t rxSize , uint8_t issueStop )
{
    I2C_DMA *dma;
    I2C_Result result;
    uint16_t useSize;

    if ( this == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    dma = ( I2C_DMA * )this->context;

    if ( ( dma == NULL ) || ( dma->opened == 0U ) )
    {
        return I2C_RESULT_NOT_READY;
    }

    I2C_SetAddress7( &dma->bridgeI2C , this->slaveAddress7 );

    dma->lastRxUsedDma = 0U;
    dma->lastRxSize    = rxSize;

    if ( ( rxData == NULL ) || ( rxSize == 0U ) )
    {
        return I2C_Read( &dma->bridgeI2C , rxData , rxSize , issueStop );
    }

    if ( rxSize > ( uint16_t )sizeof( dma->rxShadow ) )
    {
        return I2C_Read( &dma->bridgeI2C , rxData , rxSize , issueStop );
    }

    useSize = ( rxSize <= ( uint16_t )sizeof( dma->rxShadow ) ) ? rxSize : ( uint16_t )sizeof( dma->rxShadow );
    result = I2C_Read( &dma->bridgeI2C , dma->rxShadow , useSize , issueStop );

    if ( result != I2C_RESULT_OK )
    {
        return result;
    }

    ( void )I2C_DMA_CopyFromRxShadow( dma , rxData , useSize );

    if ( dma->rxDmaReady != 0U )
    {
        dma->lastRxUsedDma = 1U;
    }

    return I2C_RESULT_OK;
}

/*-------------------------------------------------------------------------------------------------
    WriteRead
-------------------------------------------------------------------------------------------------*/
static I2C_Result I2C_DMA_WriteRead   ( I2C * const this , const uint8_t *txData , uint16_t txSize , uint8_t *rxData , uint16_t rxSize )
{
    I2C_DMA *dma;
    I2C_Result result;
    const uint8_t *txPtr;
    uint16_t txUseSize;
    uint16_t rxUseSize;

    if ( this == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    dma = ( I2C_DMA * )this->context;

    if ( ( dma == NULL ) || ( dma->opened == 0U ) )
    {
        return I2C_RESULT_NOT_READY;
    }

    I2C_SetAddress7( &dma->bridgeI2C , this->slaveAddress7 );

    dma->lastTxUsedDma = 0U;
    dma->lastRxUsedDma = 0U;
    dma->lastTxSize    = txSize;
    dma->lastRxSize    = rxSize;

    if ( ( txSize > ( uint16_t )sizeof( dma->txShadow ) ) ||
         ( rxSize > ( uint16_t )sizeof( dma->rxShadow ) ) )
    {
        return I2C_WriteRead( &dma->bridgeI2C , txData , txSize , rxData , rxSize );
    }

    txPtr = txData;
    txUseSize = txSize;

    if ( ( txData != NULL ) && ( txSize > 0U ) )
    {
        txUseSize = I2C_DMA_CopyToTxShadow( dma , txData , txSize );
        txPtr     = dma->txShadow;

        if ( dma->txDmaReady != 0U )
        {
            dma->lastTxUsedDma = 1U;
        }
    }

    if ( ( rxData == NULL ) || ( rxSize == 0U ) )
    {
        return I2C_WriteRead( &dma->bridgeI2C , txPtr , txUseSize , rxData , rxSize );
    }

    rxUseSize = ( rxSize <= ( uint16_t )sizeof( dma->rxShadow ) ) ? rxSize : ( uint16_t )sizeof( dma->rxShadow );
    result = I2C_WriteRead( &dma->bridgeI2C , txPtr , txUseSize , dma->rxShadow , rxUseSize );

    if ( result != I2C_RESULT_OK )
    {
        return result;
    }

    ( void )I2C_DMA_CopyFromRxShadow( dma , rxData , rxUseSize );

    if ( dma->rxDmaReady != 0U )
    {
        dma->lastRxUsedDma = 1U;
    }

    return I2C_RESULT_OK;
}

static uint16_t I2C_DMA_CopyToTxShadow ( I2C_DMA * const dma , const uint8_t *src , uint16_t size )
{
    uint16_t copySize;
    uint16_t i;

    copySize = ( size <= ( uint16_t )sizeof( dma->txShadow ) ) ? size : ( uint16_t )sizeof( dma->txShadow );

    if ( ( dma->txDmaReady != 0U ) && ( src != NULL ) && ( copySize > 0U ) )
    {
        if ( I2C_DMA_MemoryCopy( dma->txDma , ( uintptr_t )src , ( uintptr_t )dma->txShadow , copySize ) == DMA_RESULT_OK )
        {
            return copySize;
        }
    }

    for ( i = 0U ; i < copySize ; i++ )
    {
        dma->txShadow[ i ] = src[ i ];
    }

    return copySize;
}

static uint16_t I2C_DMA_CopyFromRxShadow ( I2C_DMA * const dma , uint8_t *dst , uint16_t size )
{
    uint16_t copySize;
    uint16_t i;

    copySize = ( size <= ( uint16_t )sizeof( dma->rxShadow ) ) ? size : ( uint16_t )sizeof( dma->rxShadow );

    if ( ( dma->rxDmaReady != 0U ) && ( dst != NULL ) && ( copySize > 0U ) )
    {
        if ( I2C_DMA_MemoryCopy( dma->rxDma , ( uintptr_t )dma->rxShadow , ( uintptr_t )dst , copySize ) == DMA_RESULT_OK )
        {
            return copySize;
        }
    }

    for ( i = 0U ; i < copySize ; i++ )
    {
        dst[ i ] = dma->rxShadow[ i ];
    }

    return copySize;
}

static DMA_Result I2C_DMA_MemoryCopy ( DMA * const dmaObj , uintptr_t src , uintptr_t dst , uint16_t size )
{
    DMA_Result result;

    result = DMA_Configure( dmaObj ,
                            src ,
                            dst ,
                            size ,
                            DMA_TRANSFER_MEMORY_TO_PERIPHERAL ,
                            DMA_ADDRESS_INCREMENTED ,
                            DMA_ADDRESS_INCREMENTED );

    if ( result != DMA_RESULT_OK )
    {
        return result;
    }

    result = DMA_Start( dmaObj );

    if ( result != DMA_RESULT_OK )
    {
        return result;
    }

    return DMA_Wait( dmaObj , dmaObj->timeoutLoop );
}