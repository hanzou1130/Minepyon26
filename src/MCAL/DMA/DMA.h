/*-------------------------------------------------------------------------------------------------
    Layer       : MCAL
    Module      : DMA
    CPU         : R7F701684 RH850F1KMS-1
    Description : DMA Base Class
-------------------------------------------------------------------------------------------------*/
#ifndef DMA_H
#define DMA_H

/*-------------------------------------------------------------------------------------------------
    include
-------------------------------------------------------------------------------------------------*/
#include    <stdint.h>
#include    <stddef.h>

/*-------------------------------------------------------------------------------------------------
    type
-------------------------------------------------------------------------------------------------*/
typedef enum
{
    DMA_RESULT_OK = 0,
    DMA_RESULT_INVALID,
    DMA_RESULT_NOT_READY,
    DMA_RESULT_BUSY,
    DMA_RESULT_TIMEOUT,
    DMA_RESULT_UNSUPPORTED,
    DMA_RESULT_ERROR
} DMA_Result;

typedef enum
{
    DMA_TRANSFER_MEMORY_TO_PERIPHERAL = 0U,
    DMA_TRANSFER_PERIPHERAL_TO_MEMORY = 1U
} DMA_TransferDirection;

typedef enum
{
    DMA_ADDRESS_FIXED = 0U,
    DMA_ADDRESS_INCREMENTED = 1U
} DMA_AddressIncrement;

typedef struct _DMA DMA;
typedef struct _DMA_Controller DMA_Controller;

typedef void ( * DMA_Callback ) ( void *context );

typedef DMA_Result ( * DMA_ControllerOpen )
(
    DMA * const dma,
    DMA_Controller * const controller
);

typedef DMA_Result ( * DMA_ControllerClose )
(
    DMA * const dma,
    DMA_Controller * const controller
);

typedef DMA_Result ( * DMA_ControllerConfigure )
(
    DMA * const dma,
    DMA_Controller * const controller,
    uintptr_t sourceAddress,
    uintptr_t destinationAddress,
    uint16_t transferCount,
    DMA_TransferDirection direction,
    DMA_AddressIncrement sourceIncrement,
    DMA_AddressIncrement destinationIncrement
);

typedef DMA_Result ( * DMA_ControllerStart )
(
    DMA * const dma,
    DMA_Controller * const controller
);

typedef DMA_Result ( * DMA_ControllerWait )
(
    DMA * const dma,
    DMA_Controller * const controller,
    uint32_t timeoutLoop
);

typedef DMA_Result ( * DMA_ControllerAbort )
(
    DMA * const dma,
    DMA_Controller * const controller
);

typedef struct
{
    DMA_Result ( * Open )
    (
        DMA * const dma
    );
    DMA_Result ( * Close )
    (
        DMA * const dma
    );
    DMA_Result ( * Configure )
    (
        DMA * const dma,
        uintptr_t sourceAddress,
        uintptr_t destinationAddress,
        uint16_t transferCount,
        DMA_TransferDirection direction,
        DMA_AddressIncrement sourceIncrement,
        DMA_AddressIncrement destinationIncrement
    );
    DMA_Result ( * Start )
    (
        DMA * const dma
    );
    DMA_Result ( * Wait )
    (
        DMA * const dma,
        uint32_t timeoutLoop
    );
    DMA_Result ( * Abort )
    (
        DMA * const dma
    );
} DMA_Ops;

struct _DMA
{
    uint8_t                channel;
    uint16_t               activationSource;
    uint8_t                opened;
    uint8_t                busy;
    uintptr_t              sourceAddress;
    uintptr_t              destinationAddress;
    uint16_t               transferCount;
    DMA_TransferDirection  direction;
    DMA_AddressIncrement   sourceIncrement;
    DMA_AddressIncrement   destinationIncrement;
    uint32_t               timeoutLoop;
    DMA_Callback           callback;
    void                  *callbackContext;
    const DMA_Ops         *ops;
    void                  *context;
};

struct _DMA_Controller
{
    uint8_t                channel;
    uintptr_t              baseAddress;
    uint16_t               activationSource;
    uint16_t               maxTransferCount;
    uint32_t               defaultTimeoutLoop;
    DMA_ControllerOpen     openHook;
    DMA_ControllerClose    closeHook;
    DMA_ControllerConfigure configureHook;
    DMA_ControllerStart    startHook;
    DMA_ControllerWait     waitHook;
    DMA_ControllerAbort    abortHook;
};

/*-------------------------------------------------------------------------------------------------
    signature
-------------------------------------------------------------------------------------------------*/
void       DMA_Constructor ( DMA * const dma );
DMA_Result DMA_Destructor  ( DMA * const dma );
void       DMA_SetOps      ( DMA * const dma , const DMA_Ops *ops , void *context );
void       DMA_SetCallback ( DMA * const dma , DMA_Callback callback , void *context );
DMA_Result DMA_Configure   ( DMA * const dma ,
                             uintptr_t sourceAddress ,
                             uintptr_t destinationAddress ,
                             uint16_t transferCount ,
                             DMA_TransferDirection direction ,
                             DMA_AddressIncrement sourceIncrement ,
                             DMA_AddressIncrement destinationIncrement );
DMA_Result DMA_Start       ( DMA * const dma );
DMA_Result DMA_Wait        ( DMA * const dma , uint32_t timeoutLoop );
DMA_Result DMA_Abort       ( DMA * const dma );
void       DMA_HandleInterrupt ( DMA * const dma );

void DMA_Controller_InitConfig ( DMA_Controller * const controller , uint8_t channel );
void DMA_Attach                ( DMA * const dma , DMA_Controller * const controller );

#endif