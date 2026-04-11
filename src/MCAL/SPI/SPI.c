/*-------------------------------------------------------------------------------------------------
    Layer       : MCAL
    Module      : SPI
    CPU         : R7F701684 RH850F1KMS-1
    Description : SPI Base Class with DMA Binding
-------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------
    include
-------------------------------------------------------------------------------------------------*/
#include    "SPI.h"

/*-------------------------------------------------------------------------------------------------
    local
-------------------------------------------------------------------------------------------------*/
static SPI_Result SPI_DMA_Open      ( SPI * const spi );
static SPI_Result SPI_DMA_Close     ( SPI * const spi );
static SPI_Result SPI_DMA_SetBitRate( SPI * const spi , uint32_t bitRate );
static SPI_Result SPI_DMA_Transfer  ( SPI * const spi , const uint8_t *txData , uint8_t *rxData , uint16_t size );

static const SPI_Ops s_spiDmaOps =
{
    SPI_DMA_Open,
    SPI_DMA_Close,
    SPI_DMA_SetBitRate,
    SPI_DMA_Transfer
};

static SPI_Result SPI_FromDMAResult ( DMA_Result result )
{
    switch ( result )
    {
        case DMA_RESULT_OK:
            return SPI_RESULT_OK;

        case DMA_RESULT_INVALID:
            return SPI_RESULT_INVALID;

        case DMA_RESULT_NOT_READY:
            return SPI_RESULT_NOT_READY;

        case DMA_RESULT_BUSY:
            return SPI_RESULT_BUSY;

        case DMA_RESULT_TIMEOUT:
            return SPI_RESULT_TIMEOUT;

        case DMA_RESULT_UNSUPPORTED:
            return SPI_RESULT_UNSUPPORTED;

        default:
            return SPI_RESULT_ERROR;
    }
}

static SPI_DMA* SPI_GetDmaContext ( SPI * const spi )
{
    return ( SPI_DMA* )spi->context;
}

static void SPI_DMA_ConfigureOutputPin ( const Port * const pin , uint8_t functionNo )
{
    PORT_SetDirection( pin , PORT_DIR_OUTPUT );
    PORT_SetFunction( pin , functionNo );
    PORT_SetMode( pin , PORT_MODE_PERIPHERAL );
}

static void SPI_DMA_ConfigureInputPin ( const Port * const pin , uint8_t functionNo )
{
    PORT_SetDirection( pin , PORT_DIR_INPUT );
    PORT_SetInputBuffer( pin , 1U );
    PORT_SetPeripheralInput( pin , 1U );
    PORT_SetFunction( pin , functionNo );
    PORT_SetMode( pin , PORT_MODE_PERIPHERAL );
}

static SPI_Result SPI_DMA_Open ( SPI * const spi )
{
    SPI_DMA *context;

    context = SPI_GetDmaContext( spi );
    if ( context == NULL )
    {
        return SPI_RESULT_INVALID;
    }

    SPI_DMA_ConfigureOutputPin( &context->sck , context->sckFunction );
    SPI_DMA_ConfigureOutputPin( &context->mosi , context->mosiFunction );

    if ( context->hasMiso != 0U )
    {
        SPI_DMA_ConfigureInputPin( &context->miso , context->misoFunction );
    }

    if ( context->openHook != NULL )
    {
        return context->openHook( spi , context );
    }

    return SPI_RESULT_OK;
}

static SPI_Result SPI_DMA_Close ( SPI * const spi )
{
    SPI_DMA *context;

    context = SPI_GetDmaContext( spi );
    if ( context == NULL )
    {
        return SPI_RESULT_INVALID;
    }

    if ( context->closeHook != NULL )
    {
        return context->closeHook( spi , context );
    }

    return SPI_RESULT_OK;
}

static SPI_Result SPI_DMA_SetBitRate ( SPI * const spi , uint32_t bitRate )
{
    spi->bitRate = bitRate;
    return SPI_RESULT_OK;
}

static SPI_Result SPI_DMA_Transfer ( SPI * const spi , const uint8_t *txData , uint8_t *rxData , uint16_t size )
{
    SPI_DMA *context;
    DMA_Result result;
    const uint8_t *effectiveTxData;
    uint8_t *effectiveRxData;
    uint8_t dummyRxData;

    context = SPI_GetDmaContext( spi );
    if ( context == NULL )
    {
        return SPI_RESULT_INVALID;
    }

    if ( size == 0U )
    {
        return SPI_RESULT_INVALID;
    }

    if ( ( txData == NULL ) && ( rxData == NULL ) )
    {
        return SPI_RESULT_INVALID;
    }

    if ( ( context->txDma == NULL ) || ( context->rxDma == NULL ) )
    {
        return SPI_RESULT_INVALID;
    }

    if ( ( context->txRegisterAddress == 0UL ) || ( context->rxRegisterAddress == 0UL ) )
    {
        return SPI_RESULT_INVALID;
    }

    effectiveTxData = txData;
    if ( effectiveTxData == NULL )
    {
        effectiveTxData = &context->dummyTxData;
    }

    dummyRxData = 0U;
    effectiveRxData = rxData;
    if ( effectiveRxData == NULL )
    {
        effectiveRxData = &dummyRxData;
    }

    result = DMA_Configure( context->rxDma ,
                            context->rxRegisterAddress ,
                            ( uintptr_t )effectiveRxData ,
                            size ,
                            DMA_TRANSFER_PERIPHERAL_TO_MEMORY ,
                            DMA_ADDRESS_FIXED ,
                            ( rxData == NULL ) ? DMA_ADDRESS_FIXED : DMA_ADDRESS_INCREMENTED );
    if ( result != DMA_RESULT_OK )
    {
        return SPI_FromDMAResult( result );
    }

    result = DMA_Configure( context->txDma ,
                            ( uintptr_t )effectiveTxData ,
                            context->txRegisterAddress ,
                            size ,
                            DMA_TRANSFER_MEMORY_TO_PERIPHERAL ,
                            ( txData == NULL ) ? DMA_ADDRESS_FIXED : DMA_ADDRESS_INCREMENTED ,
                            DMA_ADDRESS_FIXED );
    if ( result != DMA_RESULT_OK )
    {
        return SPI_FromDMAResult( result );
    }

    if ( context->chipSelectHook != NULL )
    {
        context->chipSelectHook( context , 1U );
    }

    result = DMA_Start( context->rxDma );
    if ( result != DMA_RESULT_OK )
    {
        if ( context->chipSelectHook != NULL )
        {
            context->chipSelectHook( context , 0U );
        }
        return SPI_FromDMAResult( result );
    }

    result = DMA_Start( context->txDma );
    if ( result != DMA_RESULT_OK )
    {
        DMA_Abort( context->rxDma );
        if ( context->chipSelectHook != NULL )
        {
            context->chipSelectHook( context , 0U );
        }
        return SPI_FromDMAResult( result );
    }

    result = DMA_Wait( context->txDma , context->timeoutLoop );
    if ( result == DMA_RESULT_OK )
    {
        result = DMA_Wait( context->rxDma , context->timeoutLoop );
    }
    else
    {
        DMA_Abort( context->rxDma );
    }

    if ( context->chipSelectHook != NULL )
    {
        context->chipSelectHook( context , 0U );
    }

    return SPI_FromDMAResult( result );
}

/*-------------------------------------------------------------------------------------------------
    Constructor
-------------------------------------------------------------------------------------------------*/
SPI_Result SPI_Constructor ( SPI * const spi )
{
    SPI_Result result;

    if ( spi == NULL )
    {
        return SPI_RESULT_INVALID;
    }

    spi->mode     = SPI_MODE_0;
    spi->bitOrder = SPI_BIT_ORDER_MSB_FIRST;
    spi->dataBits = 8U;
    if ( spi->bitRate == 0UL )
    {
        spi->bitRate = SPI_DEFAULT_BIT_RATE_HZ;
    }
    spi->opened = 0U;

    if ( ( spi->ops != NULL ) && ( spi->ops->Open != NULL ) )
    {
        result = spi->ops->Open( spi );
        if ( result != SPI_RESULT_OK )
        {
            return result;
        }
    }

    spi->opened = 1U;
    return SPI_RESULT_OK;
}

/*-------------------------------------------------------------------------------------------------
    Destructor
-------------------------------------------------------------------------------------------------*/
SPI_Result SPI_Destructor ( SPI * const spi )
{
    SPI_Result result;

    if ( spi == NULL )
    {
        return SPI_RESULT_INVALID;
    }

    result = SPI_RESULT_OK;

    if ( ( spi->opened != 0U ) && ( spi->ops != NULL ) && ( spi->ops->Close != NULL ) )
    {
        result = spi->ops->Close( spi );
    }

    spi->opened = 0U;
    return result;
}

/*-------------------------------------------------------------------------------------------------
    SetOps
-------------------------------------------------------------------------------------------------*/
void SPI_SetOps ( SPI * const spi , const SPI_Ops *ops , void *context )
{
    if ( spi == NULL )
    {
        return;
    }

    spi->ops     = ops;
    spi->context = context;
}

/*-------------------------------------------------------------------------------------------------
    SetBitRate
-------------------------------------------------------------------------------------------------*/
SPI_Result SPI_SetBitRate ( SPI * const spi , uint32_t bitRate )
{
    if ( spi == NULL )
    {
        return SPI_RESULT_INVALID;
    }

    spi->bitRate = bitRate;

    if ( ( spi->ops != NULL ) && ( spi->ops->SetBitRate != NULL ) )
    {
        return spi->ops->SetBitRate( spi , bitRate );
    }

    return SPI_RESULT_OK;
}

/*-------------------------------------------------------------------------------------------------
    Transfer
-------------------------------------------------------------------------------------------------*/
SPI_Result SPI_Transfer ( SPI * const spi , const uint8_t *txData , uint8_t *rxData , uint16_t size )
{
    if ( spi == NULL )
    {
        return SPI_RESULT_INVALID;
    }

    if ( spi->opened == 0U )
    {
        return SPI_RESULT_NOT_READY;
    }

    if ( ( spi->ops == NULL ) || ( spi->ops->Transfer == NULL ) )
    {
        return SPI_RESULT_UNSUPPORTED;
    }

    return spi->ops->Transfer( spi , txData , rxData , size );
}

/*-------------------------------------------------------------------------------------------------
    InitConfig
-------------------------------------------------------------------------------------------------*/
void SPI_DMA_InitConfig ( SPI_DMA * const context , uint8_t channel )
{
    if ( context == NULL )
    {
        return;
    }

    context->channel           = channel;
    PORT_Constructor( &context->sck , 0U , 0U );
    PORT_Constructor( &context->mosi , 0U , 0U );
    PORT_Constructor( &context->miso , 0U , 0U );
    context->sckFunction       = 1U;
    context->mosiFunction      = 1U;
    context->misoFunction      = 1U;
    context->hasMiso           = 0U;
    context->txRegisterAddress = 0UL;
    context->rxRegisterAddress = 0UL;
    context->txDma             = NULL;
    context->rxDma             = NULL;
    context->timeoutLoop       = SPI_DEFAULT_TIMEOUT_LOOP;
    context->dummyTxData       = 0xFFU;
    context->openHook          = NULL;
    context->closeHook         = NULL;
    context->chipSelectHook    = NULL;
}

/*-------------------------------------------------------------------------------------------------
    SetPins
-------------------------------------------------------------------------------------------------*/
void SPI_DMA_SetPins ( SPI_DMA * const context ,
                       uint8_t sckPort , uint8_t sckPin ,
                       uint8_t mosiPort , uint8_t mosiPin ,
                       uint8_t misoPort , uint8_t misoPin )
{
    if ( context == NULL )
    {
        return;
    }

    PORT_Constructor( &context->sck , sckPort , sckPin );
    PORT_Constructor( &context->mosi , mosiPort , mosiPin );
    PORT_Constructor( &context->miso , misoPort , misoPin );
    context->hasMiso = 1U;
}

/*-------------------------------------------------------------------------------------------------
    SetPinFunctions
-------------------------------------------------------------------------------------------------*/
void SPI_DMA_SetPinFunctions ( SPI_DMA * const context ,
                               uint8_t sckFunction ,
                               uint8_t mosiFunction ,
                               uint8_t misoFunction )
{
    if ( context == NULL )
    {
        return;
    }

    context->sckFunction  = sckFunction;
    context->mosiFunction = mosiFunction;
    context->misoFunction = misoFunction;
}

/*-------------------------------------------------------------------------------------------------
    SetRegisterMap
-------------------------------------------------------------------------------------------------*/
void SPI_DMA_SetRegisterMap ( SPI_DMA * const context , uintptr_t txRegisterAddress , uintptr_t rxRegisterAddress )
{
    if ( context == NULL )
    {
        return;
    }

    context->txRegisterAddress = txRegisterAddress;
    context->rxRegisterAddress = rxRegisterAddress;
}

/*-------------------------------------------------------------------------------------------------
    AttachDma
-------------------------------------------------------------------------------------------------*/
void SPI_DMA_AttachDma ( SPI_DMA * const context , DMA *txDma , DMA *rxDma )
{
    if ( context == NULL )
    {
        return;
    }

    context->txDma = txDma;
    context->rxDma = rxDma;
}

/*-------------------------------------------------------------------------------------------------
    AttachDma
-------------------------------------------------------------------------------------------------*/
void SPI_AttachDma ( SPI * const spi , SPI_DMA * const context )
{
    if ( ( spi == NULL ) || ( context == NULL ) )
    {
        return;
    }

    spi->channel = context->channel;
    spi->bitRate = SPI_DEFAULT_BIT_RATE_HZ;
    SPI_SetOps( spi , &s_spiDmaOps , context );
}