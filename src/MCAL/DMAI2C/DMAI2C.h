/*-------------------------------------------------------------------------------------------------
    Layer       : MCAL
    Module      : DMAI2C
    CPU         : R7F701684 RH850F1KMS-1
    Description : DMA-enabled I2C backend (RIIC bridge)
-------------------------------------------------------------------------------------------------*/
#ifndef DMAI2C_H
#define DMAI2C_H

/*-------------------------------------------------------------------------------------------------
    include
-------------------------------------------------------------------------------------------------*/
#include    "I2C/I2C.h"
#include    "DMA/DMA.h"

/*-------------------------------------------------------------------------------------------------
    type
-------------------------------------------------------------------------------------------------*/
typedef struct
{
    uint8_t   channel;
    uint8_t   opened;
    uint8_t   txDmaReady;
    uint8_t   rxDmaReady;
    uint8_t   lastTxUsedDma;
    uint8_t   lastRxUsedDma;
    uint16_t  lastTxSize;
    uint16_t  lastRxSize;
    I2C       bridgeI2C;
    I2C_RIIC  bridgeRIIC;
    DMA      *txDma;
    DMA      *rxDma;
    uint8_t   txShadow[ 64U ];
    uint8_t   rxShadow[ 64U ];
} I2C_DMA;

/*-------------------------------------------------------------------------------------------------
    signature
-------------------------------------------------------------------------------------------------*/
void I2C_DMA_InitConfig  ( I2C_DMA * const this , uint8_t channel );
void I2C_DMA_AttachDma   ( I2C_DMA * const this , DMA * const txDma , DMA * const rxDma );
void I2C_DMA_Attach      ( I2C * const i2c , I2C_DMA * const dma );

#endif