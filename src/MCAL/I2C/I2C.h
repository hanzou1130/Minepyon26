/*-------------------------------------------------------------------------------------------------
    Layer       : MCAL
    Module      : I2C
    CPU         : R7F701684 RH850F1KMS-1
    Description : I2C Base Class
-------------------------------------------------------------------------------------------------*/
#ifndef I2C_H
#define I2C_H

/*-------------------------------------------------------------------------------------------------
    include
-------------------------------------------------------------------------------------------------*/
#include    <stdint.h>
#include    <stddef.h>
#include    "PORT.h"
#include    "DMA/DMA.h"

/*-------------------------------------------------------------------------------------------------
    define
-------------------------------------------------------------------------------------------------*/
#define I2C_DEFAULT_CLOCK_HZ     100000UL
#define I2C_DEFAULT_TIMEOUT_LOOP 100000UL

typedef enum
{
    I2C_RESULT_OK = 0,
    I2C_RESULT_INVALID,
    I2C_RESULT_NOT_READY,
    I2C_RESULT_BUSY,
    I2C_RESULT_NACK,
    I2C_RESULT_TIMEOUT,
    I2C_RESULT_UNSUPPORTED,
    I2C_RESULT_ERROR
} I2C_Result;

/*-------------------------------------------------------------------------------------------------
    software I2C pin mapping
-------------------------------------------------------------------------------------------------*/
#define I2C_SW0_SCL_PORT   9U
#define I2C_SW0_SCL_PIN    1U
#define I2C_SW0_SDA_PORT   9U
#define I2C_SW0_SDA_PIN    0U

/*-------------------------------------------------------------------------------------------------
    RIIC mapping
-------------------------------------------------------------------------------------------------*/
#define I2C_RIIC0_CHANNEL  0U
#define I2C_RIIC1_CHANNEL  1U

#ifndef I2C_RIIC_USE_SW_FALLBACK
#define I2C_RIIC_USE_SW_FALLBACK 1U
#endif

#ifndef I2C_RIIC_INTERNAL_CLOCK_HZ
#define I2C_RIIC_INTERNAL_CLOCK_HZ 40000000UL
#endif

#define I2C_RIIC0_SCL_PORT 10U
#define I2C_RIIC0_SCL_PIN   3U
#define I2C_RIIC0_SDA_PORT 10U
#define I2C_RIIC0_SDA_PIN   2U

#define I2C_RIIC1_SCL_PORT  9U
#define I2C_RIIC1_SCL_PIN   1U
#define I2C_RIIC1_SDA_PORT  9U
#define I2C_RIIC1_SDA_PIN   0U

#ifndef RIIC0_BASE_ADDR
#define RIIC0_BASE_ADDR 0xFFCA0000UL
#endif

#ifndef RIIC1_BASE_ADDR
#define RIIC1_BASE_ADDR 0xFFCA0080UL
#endif

/*-------------------------------------------------------------------------------------------------
    VMT
-------------------------------------------------------------------------------------------------*/
typedef struct _I2C I2C;

typedef struct
{
    I2C_Result ( * Open )      ( I2C * const this );
    I2C_Result ( * Close )     ( I2C * const this );
    I2C_Result ( * SetClock )  ( I2C * const this , uint32_t clockHz );
    I2C_Result ( * Write )     ( I2C * const this , const uint8_t *txData , uint16_t txSize , uint8_t issueStop );
    I2C_Result ( * Read )      ( I2C * const this , uint8_t *rxData , uint16_t rxSize , uint8_t issueStop );
    I2C_Result ( * WriteRead ) ( I2C * const this ,
                                 const uint8_t *txData , uint16_t txSize ,
                                 uint8_t *rxData , uint16_t rxSize );
} I2C_Ops;

struct _I2C
{
    uint8_t             channel;
    uint8_t             slaveAddress7;
    uint32_t            clockHz;
    uint32_t            timeoutLoop;
    const I2C_Ops      *ops;
    void               *context;
    uint8_t             opened;
};

/*-------------------------------------------------------------------------------------------------
    backend class
-------------------------------------------------------------------------------------------------*/
typedef struct
{
    uint8_t   channel;
    uintptr_t baseAddress;
    uint16_t  irqTi;
    uint16_t  irqEe;
    uint16_t  irqRi;
    uint16_t  irqTei;
    Port      scl;
    Port      sda;
    uint16_t  delayLoop;
    uint8_t   useSoftwareFallback;
    uint8_t   opened;
} I2C_RIIC;

typedef struct
{
    Port     scl;
    Port     sda;
    uint16_t delayLoop;
    uint8_t  opened;
} I2C_SW;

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
I2C_Result I2C_Constructor    ( I2C * const this );
I2C_Result I2C_Destructor     ( I2C * const this );
void       I2C_SetOps         ( I2C * const this , const I2C_Ops *ops , void *context );
void       I2C_SetAddress7    ( I2C * const this , uint8_t address7 );
I2C_Result I2C_SetClock       ( I2C * const this , uint32_t clockHz );
void       I2C_SetTimeoutLoop ( I2C * const this , uint32_t timeoutLoop );
I2C_Result I2C_Write          ( I2C * const this , const uint8_t *txData , uint16_t txSize , uint8_t issueStop );
I2C_Result I2C_Read           ( I2C * const this , uint8_t *rxData , uint16_t rxSize , uint8_t issueStop );
I2C_Result I2C_WriteRead      ( I2C * const this ,
                                const uint8_t *txData , uint16_t txSize ,
                                uint8_t *rxData , uint16_t rxSize );

void I2C_RIIC_InitConfig ( I2C_RIIC * const this , uint8_t channel );
void I2C_RIIC_Attach     ( I2C * const i2c , I2C_RIIC * const riic );

void I2C_SW_InitConfig   ( I2C_SW * const this ,
                           uint8_t sclPort , uint8_t sclPin ,
                           uint8_t sdaPort , uint8_t sdaPin );
void I2C_SW_Attach       ( I2C * const i2c , I2C_SW * const sw );

void I2C_DMA_InitConfig  ( I2C_DMA * const this , uint8_t channel );
void I2C_DMA_AttachDma   ( I2C_DMA * const this , DMA * const txDma , DMA * const rxDma );
void I2C_DMA_Attach      ( I2C * const i2c , I2C_DMA * const dma );

#endif
