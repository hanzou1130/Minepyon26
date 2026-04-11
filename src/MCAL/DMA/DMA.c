/*-------------------------------------------------------------------------------------------------
    Layer       : MCAL
    Module      : DMA
    CPU         : R7F701684 RH850F1KMS-1
    Description : DMA Base Class
-------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------
    include
-------------------------------------------------------------------------------------------------*/
#include    "DMA.h"

/*-------------------------------------------------------------------------------------------------
    define
-------------------------------------------------------------------------------------------------*/
#define DMA_DEFAULT_TIMEOUT_LOOP 100000UL

/*-------------------------------------------------------------------------------------------------
    local
-------------------------------------------------------------------------------------------------*/
static DMA_Result DMA_Controller_Open      ( DMA * const dma );
static DMA_Result DMA_Controller_Close     ( DMA * const dma );
static DMA_Result DMA_Controller_Configure ( DMA * const dma ,
                                             uintptr_t sourceAddress ,
                                             uintptr_t destinationAddress ,
                                             uint16_t transferCount ,
                                             DMA_TransferDirection direction ,
                                             DMA_AddressIncrement sourceIncrement ,
                                             DMA_AddressIncrement destinationIncrement );
static DMA_Result DMA_Controller_Start     ( DMA * const dma );
static DMA_Result DMA_Controller_Wait      ( DMA * const dma , uint32_t timeoutLoop );
static DMA_Result DMA_Controller_Abort     ( DMA * const dma );

static const DMA_Ops s_dmaControllerOps =
{
    DMA_Controller_Open,
    DMA_Controller_Close,
    DMA_Controller_Configure,
    DMA_Controller_Start,
    DMA_Controller_Wait,
    DMA_Controller_Abort
};

static DMA_Controller* DMA_GetController ( DMA * const dma )
{
    return ( DMA_Controller* )dma->context;
}

static DMA_Result DMA_Controller_Open ( DMA * const dma )
{
    DMA_Controller *controller;

    controller = DMA_GetController( dma );
    if ( controller == NULL )
    {
        return DMA_RESULT_INVALID;
    }

    if ( controller->openHook == NULL )
    {
        return DMA_RESULT_UNSUPPORTED;
    }

    return controller->openHook( dma , controller );
}

static DMA_Result DMA_Controller_Close ( DMA * const dma )
{
    DMA_Controller *controller;

    controller = DMA_GetController( dma );
    if ( controller == NULL )
    {
        return DMA_RESULT_INVALID;
    }

    if ( controller->closeHook == NULL )
    {
        return DMA_RESULT_OK;
    }

    return controller->closeHook( dma , controller );
}

static DMA_Result DMA_Controller_Configure ( DMA * const dma ,
                                             uintptr_t sourceAddress ,
                                             uintptr_t destinationAddress ,
                                             uint16_t transferCount ,
                                             DMA_TransferDirection direction ,
                                             DMA_AddressIncrement sourceIncrement ,
                                             DMA_AddressIncrement destinationIncrement )
{
    DMA_Controller *controller;

    controller = DMA_GetController( dma );
    if ( controller == NULL )
    {
        return DMA_RESULT_INVALID;
    }

    if ( transferCount == 0U )
    {
        return DMA_RESULT_INVALID;
    }

    if ( ( controller->maxTransferCount != 0U ) && ( transferCount > controller->maxTransferCount ) )
    {
        return DMA_RESULT_INVALID;
    }

    dma->sourceAddress        = sourceAddress;
    dma->destinationAddress   = destinationAddress;
    dma->transferCount        = transferCount;
    dma->direction            = direction;
    dma->sourceIncrement      = sourceIncrement;
    dma->destinationIncrement = destinationIncrement;

    if ( controller->configureHook == NULL )
    {
        return DMA_RESULT_UNSUPPORTED;
    }

    return controller->configureHook( dma ,
                                      controller ,
                                      sourceAddress ,
                                      destinationAddress ,
                                      transferCount ,
                                      direction ,
                                      sourceIncrement ,
                                      destinationIncrement );
}

static DMA_Result DMA_Controller_Start ( DMA * const dma )
{
    DMA_Controller *controller;

    controller = DMA_GetController( dma );
    if ( controller == NULL )
    {
        return DMA_RESULT_INVALID;
    }

    if ( controller->startHook == NULL )
    {
        return DMA_RESULT_UNSUPPORTED;
    }

    return controller->startHook( dma , controller );
}

static DMA_Result DMA_Controller_Wait ( DMA * const dma , uint32_t timeoutLoop )
{
    DMA_Controller *controller;

    controller = DMA_GetController( dma );
    if ( controller == NULL )
    {
        return DMA_RESULT_INVALID;
    }

    if ( controller->waitHook == NULL )
    {
        return DMA_RESULT_UNSUPPORTED;
    }

    return controller->waitHook( dma , controller , timeoutLoop );
}

static DMA_Result DMA_Controller_Abort ( DMA * const dma )
{
    DMA_Controller *controller;

    controller = DMA_GetController( dma );
    if ( controller == NULL )
    {
        return DMA_RESULT_INVALID;
    }

    if ( controller->abortHook == NULL )
    {
        return DMA_RESULT_OK;
    }

    return controller->abortHook( dma , controller );
}

/*-------------------------------------------------------------------------------------------------
    Constructor
-------------------------------------------------------------------------------------------------*/
DMA_Result DMA_Constructor ( DMA * const dma )
{
    DMA_Result result;

    if ( dma == NULL )
    {
        return DMA_RESULT_INVALID;
    }

    dma->opened               = 0U;
    dma->busy                 = 0U;
    dma->sourceAddress        = 0UL;
    dma->destinationAddress   = 0UL;
    dma->transferCount        = 0U;
    dma->direction            = DMA_TRANSFER_MEMORY_TO_PERIPHERAL;
    dma->sourceIncrement      = DMA_ADDRESS_INCREMENTED;
    dma->destinationIncrement = DMA_ADDRESS_FIXED;
    if ( dma->timeoutLoop == 0UL )
    {
        dma->timeoutLoop = DMA_DEFAULT_TIMEOUT_LOOP;
    }

    if ( ( dma->ops != NULL ) && ( dma->ops->Open != NULL ) )
    {
        result = dma->ops->Open( dma );
        if ( result != DMA_RESULT_OK )
        {
            return result;
        }
    }

    dma->opened = 1U;
    return DMA_RESULT_OK;
}

/*-------------------------------------------------------------------------------------------------
    Destructor
-------------------------------------------------------------------------------------------------*/
DMA_Result DMA_Destructor ( DMA * const dma )
{
    DMA_Result result;

    if ( dma == NULL )
    {
        return DMA_RESULT_INVALID;
    }

    result = DMA_RESULT_OK;

    if ( ( dma->opened != 0U ) && ( dma->ops != NULL ) && ( dma->ops->Close != NULL ) )
    {
        result = dma->ops->Close( dma );
    }

    dma->opened = 0U;
    dma->busy   = 0U;

    return result;
}

/*-------------------------------------------------------------------------------------------------
    SetOps
-------------------------------------------------------------------------------------------------*/
void DMA_SetOps ( DMA * const dma , const DMA_Ops *ops , void *context )
{
    if ( dma == NULL )
    {
        return;
    }

    dma->ops     = ops;
    dma->context = context;
}

/*-------------------------------------------------------------------------------------------------
    SetCallback
-------------------------------------------------------------------------------------------------*/
void DMA_SetCallback ( DMA * const dma , DMA_Callback callback , void *context )
{
    if ( dma == NULL )
    {
        return;
    }

    dma->callback        = callback;
    dma->callbackContext = context;
}

/*-------------------------------------------------------------------------------------------------
    Configure
-------------------------------------------------------------------------------------------------*/
DMA_Result DMA_Configure ( DMA * const dma ,
                           uintptr_t sourceAddress ,
                           uintptr_t destinationAddress ,
                           uint16_t transferCount ,
                           DMA_TransferDirection direction ,
                           DMA_AddressIncrement sourceIncrement ,
                           DMA_AddressIncrement destinationIncrement )
{
    if ( dma == NULL )
    {
        return DMA_RESULT_INVALID;
    }

    if ( dma->opened == 0U )
    {
        return DMA_RESULT_NOT_READY;
    }

    if ( dma->busy != 0U )
    {
        return DMA_RESULT_BUSY;
    }

    if ( ( dma->ops == NULL ) || ( dma->ops->Configure == NULL ) )
    {
        return DMA_RESULT_UNSUPPORTED;
    }

    return dma->ops->Configure( dma ,
                                sourceAddress ,
                                destinationAddress ,
                                transferCount ,
                                direction ,
                                sourceIncrement ,
                                destinationIncrement );
}

/*-------------------------------------------------------------------------------------------------
    Start
-------------------------------------------------------------------------------------------------*/
DMA_Result DMA_Start ( DMA * const dma )
{
    DMA_Result result;

    if ( dma == NULL )
    {
        return DMA_RESULT_INVALID;
    }

    if ( dma->opened == 0U )
    {
        return DMA_RESULT_NOT_READY;
    }

    if ( dma->busy != 0U )
    {
        return DMA_RESULT_BUSY;
    }

    if ( ( dma->ops == NULL ) || ( dma->ops->Start == NULL ) )
    {
        return DMA_RESULT_UNSUPPORTED;
    }

    result = dma->ops->Start( dma );
    if ( result == DMA_RESULT_OK )
    {
        dma->busy = 1U;
    }

    return result;
}

/*-------------------------------------------------------------------------------------------------
    Wait
-------------------------------------------------------------------------------------------------*/
DMA_Result DMA_Wait ( DMA * const dma , uint32_t timeoutLoop )
{
    DMA_Result result;

    if ( dma == NULL )
    {
        return DMA_RESULT_INVALID;
    }

    if ( dma->opened == 0U )
    {
        return DMA_RESULT_NOT_READY;
    }

    if ( dma->busy == 0U )
    {
        return DMA_RESULT_OK;
    }

    if ( timeoutLoop == 0UL )
    {
        timeoutLoop = dma->timeoutLoop;
    }

    if ( ( dma->ops == NULL ) || ( dma->ops->Wait == NULL ) )
    {
        return DMA_RESULT_UNSUPPORTED;
    }

    result = dma->ops->Wait( dma , timeoutLoop );
    if ( result == DMA_RESULT_OK )
    {
        dma->busy = 0U;
    }

    return result;
}

/*-------------------------------------------------------------------------------------------------
    Abort
-------------------------------------------------------------------------------------------------*/
DMA_Result DMA_Abort ( DMA * const dma )
{
    DMA_Result result;

    if ( dma == NULL )
    {
        return DMA_RESULT_INVALID;
    }

    if ( dma->opened == 0U )
    {
        return DMA_RESULT_NOT_READY;
    }

    result = DMA_RESULT_OK;

    if ( ( dma->ops != NULL ) && ( dma->ops->Abort != NULL ) )
    {
        result = dma->ops->Abort( dma );
    }

    dma->busy = 0U;
    return result;
}

/*-------------------------------------------------------------------------------------------------
    HandleInterrupt
-------------------------------------------------------------------------------------------------*/
void DMA_HandleInterrupt ( DMA * const dma )
{
    if ( dma == NULL )
    {
        return;
    }

    dma->busy = 0U;

    if ( dma->callback != NULL )
    {
        dma->callback( dma->callbackContext );
    }
}

/*-------------------------------------------------------------------------------------------------
    InitConfig
-------------------------------------------------------------------------------------------------*/
void DMA_Controller_InitConfig ( DMA_Controller * const controller , uint8_t channel )
{
    if ( controller == NULL )
    {
        return;
    }

    controller->channel            = channel;
    controller->baseAddress        = 0UL;
    controller->activationSource   = 0U;
    controller->maxTransferCount   = 0U;
    controller->defaultTimeoutLoop = DMA_DEFAULT_TIMEOUT_LOOP;
    controller->openHook           = NULL;
    controller->closeHook          = NULL;
    controller->configureHook      = NULL;
    controller->startHook          = NULL;
    controller->waitHook           = NULL;
    controller->abortHook          = NULL;
}

/*-------------------------------------------------------------------------------------------------
    Attach
-------------------------------------------------------------------------------------------------*/
void DMA_Attach ( DMA * const dma , DMA_Controller * const controller )
{
    if ( ( dma == NULL ) || ( controller == NULL ) )
    {
        return;
    }

    dma->channel          = controller->channel;
    dma->activationSource = controller->activationSource;
    dma->timeoutLoop      = controller->defaultTimeoutLoop;
    DMA_SetOps( dma , &s_dmaControllerOps , controller );
}