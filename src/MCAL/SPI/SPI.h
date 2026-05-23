/*-------------------------------------------------------------------------------------------------
    Layer       : MCAL
    Module      : SPI
    CPU         : R7F701684 RH850F1KMS-1
    Description : SPI Base Class with DMA Binding
-------------------------------------------------------------------------------------------------*/
#ifndef SPI_H
#define SPI_H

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
#define SPI_DEFAULT_BIT_RATE_HZ     1000000UL
#define SPI_DEFAULT_TIMEOUT_LOOP    100000UL

/*-------------------------------------------------------------------------------------------------
    CSIH2 hardware constants (Board: RH850/F1KM-S1 Starter Kit V3)
    Pin mapping (W-AS K-RH850F1KM-S1-V3 J2 connector):
      MCLK  -> P11_3  CSIH2SC  (alt-func 1)
      MOSI  -> P11_2  CSIH2SO  (alt-func 1)
      MISO  -> P11_4  CSIH2SI  (alt-func 1)
      LAT   -> P8_10  (GPIO output, chip-select)
      BLNK  -> P8_11  (GPIO output)
    Register base:
      Group-A (CTL0/STR0 etc.) : 0xFFD84000
      Group-B (TX0W/RX0W etc.) : 0xFFD85000
    Offsets (same as all CSIHn):
      CSIHnTX0H : +0x100C
      CSIHnRX0H : +0x1014
-------------------------------------------------------------------------------------------------*/
#define CSIH2_BASE_A         0xFFD84000UL  /* CTL0-2, STR0, STCR0, EMU                */
#define CSIH2_BASE_B         0xFFD85000UL  /* TX0W/H, RX0W/H, CFGx, BRSy, MCTL, MRWP */
#define CSIH2_TX0H_ADDR      ( CSIH2_BASE_B + 0x100CUL )   /* 0xFFD8_600C */
#define CSIH2_RX0H_ADDR      ( CSIH2_BASE_B + 0x1014UL )   /* 0xFFD8_6014 */

#define CSIH2_SCK_PORT       11U
#define CSIH2_SCK_PIN         3U
#define CSIH2_SCK_FUNC        1U   /* CSIH2SC */

#define CSIH2_MOSI_PORT      11U
#define CSIH2_MOSI_PIN        2U
#define CSIH2_MOSI_FUNC       1U   /* CSIH2SO */

#define CSIH2_MISO_PORT      11U
#define CSIH2_MISO_PIN        4U
#define CSIH2_MISO_FUNC       1U   /* CSIH2SI */

#define CSIH2_LAT_PORT        8U
#define CSIH2_LAT_PIN        10U   /* GPIO output: latch strobe for TLC5925 */

#define CSIH2_BLNK_PORT       8U
#define CSIH2_BLNK_PIN       11U   /* GPIO output: blank control for TLC5925 */

/*-------------------------------------------------------------------------------------------------
    type
-------------------------------------------------------------------------------------------------*/
typedef enum
{
    SPI_RESULT_OK = 0,
    SPI_RESULT_INVALID,
    SPI_RESULT_NOT_READY,
    SPI_RESULT_BUSY,
    SPI_RESULT_TIMEOUT,
    SPI_RESULT_UNSUPPORTED,
    SPI_RESULT_ERROR
} SPI_Result;

typedef enum
{
    SPI_MODE_0 = 0U,
    SPI_MODE_1 = 1U,
    SPI_MODE_2 = 2U,
    SPI_MODE_3 = 3U
} SPI_Mode;

typedef enum
{
    SPI_BIT_ORDER_MSB_FIRST = 0U,
    SPI_BIT_ORDER_LSB_FIRST = 1U
} SPI_BitOrder;

typedef struct _SPI SPI;
typedef struct _SPI_DMA SPI_DMA;

typedef SPI_Result ( * SPI_DmaOpenHook ) ( SPI * const spi , SPI_DMA * const context );
typedef SPI_Result ( * SPI_DmaCloseHook ) ( SPI * const spi , SPI_DMA * const context );
typedef void       ( * SPI_DmaChipSelectHook ) ( SPI_DMA * const context , uint8_t active );

typedef struct
{
    SPI_Result ( * Open )      ( SPI * const spi );
    SPI_Result ( * Close )     ( SPI * const spi );
    SPI_Result ( * SetBitRate )( SPI * const spi , uint32_t bitRate );
    SPI_Result ( * Transfer )  ( SPI * const spi , const uint8_t *txData , uint8_t *rxData , uint16_t size );
} SPI_Ops;

struct _SPI
{
    uint8_t             channel;
    SPI_Mode            mode;
    SPI_BitOrder        bitOrder;
    uint8_t             dataBits;
    uint32_t            bitRate;
    uint8_t             opened;
    const SPI_Ops      *ops;
    void               *context;
};

struct _SPI_DMA
{
    uint8_t                 channel;
    PORT                    sck;
    PORT                    mosi;
    PORT                    miso;
    uint8_t                 sckFunction;
    uint8_t                 mosiFunction;
    uint8_t                 misoFunction;
    uint8_t                 hasMiso;
    uintptr_t               txRegisterAddress;
    uintptr_t               rxRegisterAddress;
    DMA                    *txDma;
    DMA                    *rxDma;
    uint32_t                timeoutLoop;
    uint8_t                 dummyTxData;
    SPI_DmaOpenHook         openHook;
    SPI_DmaCloseHook        closeHook;
    SPI_DmaChipSelectHook   chipSelectHook;
};

/*-------------------------------------------------------------------------------------------------
    signature
-------------------------------------------------------------------------------------------------*/
void       SPI_Constructor ( SPI * const spi );
SPI_Result SPI_Destructor  ( SPI * const spi );
void       SPI_SetOps      ( SPI * const spi , const SPI_Ops *ops , void *context );
SPI_Result SPI_SetBitRate  ( SPI * const spi , uint32_t bitRate );
SPI_Result SPI_Transfer    ( SPI * const spi , const uint8_t *txData , uint8_t *rxData , uint16_t size );

void SPI_DMA_InitConfig     ( SPI_DMA * const context , uint8_t channel );
void SPI_DMA_SetPins        ( SPI_DMA * const context ,
                              uint8_t sckPort , uint8_t sckPin ,
                              uint8_t mosiPort , uint8_t mosiPin ,
                              uint8_t misoPort , uint8_t misoPin );
void SPI_DMA_SetPinFunctions ( SPI_DMA * const context ,
                               uint8_t sckFunction ,
                               uint8_t mosiFunction ,
                               uint8_t misoFunction );
void SPI_DMA_SetRegisterMap ( SPI_DMA * const context , uintptr_t txRegisterAddress , uintptr_t rxRegisterAddress );
void SPI_DMA_AttachDma      ( SPI_DMA * const context , DMA *txDma , DMA *rxDma );
void SPI_AttachDma          ( SPI * const spi , SPI_DMA * const context );

#endif