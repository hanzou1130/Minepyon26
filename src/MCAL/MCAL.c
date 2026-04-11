/*-------------------------------------------------------------------------------------------------
    Layer       : MCAL
    Module      : MCAL
    CPU         : R7F701684 RH850F1KMS-1
    Description : MCAL Controller
-------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------
    pragma
-------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------
    include
-------------------------------------------------------------------------------------------------*/
#include "MCAL.h"
#include "CGC.h"
#include "DMA/DMA.h"
#include "DMAI2C/DMAI2C.h"
#include "OSTM.h"
#include "I2C/I2C.h"
#include "SPI/SPI.h"

/*-------------------------------------------------------------------------------------------------
    define
-------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------
    local
-------------------------------------------------------------------------------------------------*/
static DMA_Result MCAL_SoftDma_Open      ( DMA * const dma , DMA_Controller * const controller );
static DMA_Result MCAL_SoftDma_Close     ( DMA * const dma , DMA_Controller * const controller );
static DMA_Result MCAL_SoftDma_Configure ( DMA * const dma ,
                                           DMA_Controller * const controller ,
                                           uintptr_t sourceAddress ,
                                           uintptr_t destinationAddress ,
                                           uint16_t transferCount ,
                                           DMA_TransferDirection direction ,
                                           DMA_AddressIncrement sourceIncrement ,
                                           DMA_AddressIncrement destinationIncrement );
static DMA_Result MCAL_SoftDma_Start     ( DMA * const dma , DMA_Controller * const controller );
static DMA_Result MCAL_SoftDma_Wait      ( DMA * const dma , DMA_Controller * const controller , uint32_t timeoutLoop );
static DMA_Result MCAL_SoftDma_Abort     ( DMA * const dma , DMA_Controller * const controller );

/*-------------------------------------------------------------------------------------------------
    object
-------------------------------------------------------------------------------------------------*/
DMA DMA_SPI0_TX;
DMA DMA_SPI0_RX;
DMA_Controller DMA_SPI0_TX_CTRL;
DMA_Controller DMA_SPI0_RX_CTRL;
DMA DMA_I2C0_TX;
DMA DMA_I2C0_RX;
DMA_Controller DMA_I2C0_TX_CTRL;
DMA_Controller DMA_I2C0_RX_CTRL;
OSTM OS_TMR;
I2C  I2C0;
I2C  I2C0_DMA;
I2C_RIIC I2C_RIIC_0;
I2C_DMA I2C_DMA_0;
SPI SPI0;
SPI_DMA SPI0_DMA_IF;

/*-------------------------------------------------------------------------------------------------
    Constructor
-------------------------------------------------------------------------------------------------*/
void MCAL_Constructor ( void )
{
    CGC_Constructor ( );
    ICU_Constructor ( );

    DMA_Controller_InitConfig ( &DMA_SPI0_TX_CTRL , 0U );
    DMA_Controller_InitConfig ( &DMA_SPI0_RX_CTRL , 1U );
    DMA_Attach                ( &DMA_SPI0_TX , &DMA_SPI0_TX_CTRL );
    DMA_Attach                ( &DMA_SPI0_RX , &DMA_SPI0_RX_CTRL );

    DMA_Controller_InitConfig ( &DMA_I2C0_TX_CTRL , 2U );
    DMA_Controller_InitConfig ( &DMA_I2C0_RX_CTRL , 3U );

    DMA_I2C0_TX_CTRL.openHook      = MCAL_SoftDma_Open;
    DMA_I2C0_TX_CTRL.closeHook     = MCAL_SoftDma_Close;
    DMA_I2C0_TX_CTRL.configureHook = MCAL_SoftDma_Configure;
    DMA_I2C0_TX_CTRL.startHook     = MCAL_SoftDma_Start;
    DMA_I2C0_TX_CTRL.waitHook      = MCAL_SoftDma_Wait;
    DMA_I2C0_TX_CTRL.abortHook     = MCAL_SoftDma_Abort;

    DMA_I2C0_RX_CTRL.openHook      = MCAL_SoftDma_Open;
    DMA_I2C0_RX_CTRL.closeHook     = MCAL_SoftDma_Close;
    DMA_I2C0_RX_CTRL.configureHook = MCAL_SoftDma_Configure;
    DMA_I2C0_RX_CTRL.startHook     = MCAL_SoftDma_Start;
    DMA_I2C0_RX_CTRL.waitHook      = MCAL_SoftDma_Wait;
    DMA_I2C0_RX_CTRL.abortHook     = MCAL_SoftDma_Abort;

    DMA_Attach                ( &DMA_I2C0_TX , &DMA_I2C0_TX_CTRL );
    DMA_Attach                ( &DMA_I2C0_RX , &DMA_I2C0_RX_CTRL );

    I2C_RIIC_InitConfig       ( &I2C_RIIC_0 , I2C_RIIC0_CHANNEL );   /* SCL=P10_3, SDA=P10_2 */
    I2C_RIIC_Attach           ( &I2C0 , &I2C_RIIC_0 );
    I2C_Constructor           ( &I2C0 );

    /*  SPI0 -> CSIH2 (100-pin board connector J2: MCLK/MOSI/MISO = P11_3/P11_2/P11_4)  */
    SPI_DMA_InitConfig        ( &SPI0_DMA_IF , 2U );   /* channel = CSIH2 */
    SPI_DMA_SetPins           ( &SPI0_DMA_IF ,
                                CSIH2_SCK_PORT ,  CSIH2_SCK_PIN ,
                                CSIH2_MOSI_PORT , CSIH2_MOSI_PIN ,
                                CSIH2_MISO_PORT , CSIH2_MISO_PIN );
    SPI_DMA_SetPinFunctions   ( &SPI0_DMA_IF ,
                                CSIH2_SCK_FUNC ,
                                CSIH2_MOSI_FUNC ,
                                CSIH2_MISO_FUNC );
    SPI_DMA_SetRegisterMap    ( &SPI0_DMA_IF ,
                                CSIH2_TX0H_ADDR ,
                                CSIH2_RX0H_ADDR );
    SPI_DMA_AttachDma         ( &SPI0_DMA_IF , &DMA_SPI0_TX , &DMA_SPI0_RX );
    SPI_AttachDma             ( &SPI0 , &SPI0_DMA_IF );

    I2C_DMA_InitConfig  ( &I2C_DMA_0 , I2C_RIIC0_CHANNEL );   /* SCL=P10_3, SDA=P10_2 */
    I2C_DMA_AttachDma   ( &I2C_DMA_0 , &DMA_I2C0_TX , &DMA_I2C0_RX );
    I2C_DMA_Attach      ( &I2C0_DMA , &I2C_DMA_0 );
    I2C_Constructor     ( &I2C0_DMA );

    //  OS Timer Setup
    OSTM_Setup      ( &OS_TMR );
    OSTM_SetFreerun ( &OS_TMR );
    OSTM_Start      ( &OS_TMR );
}

/*-------------------------------------------------------------------------------------------------
    MCAL_Destructor
-------------------------------------------------------------------------------------------------*/
void MCAL_Destructor  ( void )
{
    I2C_Destructor  ( &I2C0_DMA );
    I2C_Destructor  ( &I2C0 );
    SPI_Destructor  ( &SPI0 );
    DMA_Destructor  ( &DMA_SPI0_TX );
    DMA_Destructor  ( &DMA_SPI0_RX );
}

/*-------------------------------------------------------------------------------------------------
    MCAL_Sleep
-------------------------------------------------------------------------------------------------*/
void MCAL_Sleep       ( void )
{
}

/*-------------------------------------------------------------------------------------------------
    MCAL_Wakeup
-------------------------------------------------------------------------------------------------*/
void MCAL_Wakeup      ( void )
{
}

/*-------------------------------------------------------------------------------------------------
    Soft DMA hooks for I2C shadow transfer path
-------------------------------------------------------------------------------------------------*/
static DMA_Result MCAL_SoftDma_Open      ( DMA * const dma , DMA_Controller * const controller )
{
    ( void )dma;
    ( void )controller;
    return DMA_RESULT_OK;
}

static DMA_Result MCAL_SoftDma_Close     ( DMA * const dma , DMA_Controller * const controller )
{
    ( void )dma;
    ( void )controller;
    return DMA_RESULT_OK;
}

static DMA_Result MCAL_SoftDma_Configure ( DMA * const dma ,
                                           DMA_Controller * const controller ,
                                           uintptr_t sourceAddress ,
                                           uintptr_t destinationAddress ,
                                           uint16_t transferCount ,
                                           DMA_TransferDirection direction ,
                                           DMA_AddressIncrement sourceIncrement ,
                                           DMA_AddressIncrement destinationIncrement )
{
    ( void )controller;
    ( void )sourceAddress;
    ( void )destinationAddress;
    ( void )transferCount;
    ( void )direction;
    ( void )sourceIncrement;
    ( void )destinationIncrement;

    if ( dma == NULL )
    {
        return DMA_RESULT_INVALID;
    }

    return DMA_RESULT_OK;
}

static DMA_Result MCAL_SoftDma_Start     ( DMA * const dma , DMA_Controller * const controller )
{
    uint16_t i;
    uint8_t *dst;
    const uint8_t *src;
    uintptr_t srcAddress;
    uintptr_t dstAddress;

    ( void )controller;

    if ( dma == NULL )
    {
        return DMA_RESULT_INVALID;
    }

    srcAddress = dma->sourceAddress;
    dstAddress = dma->destinationAddress;

    src = ( const uint8_t * )srcAddress;
    dst = ( uint8_t * )dstAddress;

    for ( i = 0U ; i < dma->transferCount ; i++ )
    {
        *dst = *src;

        if ( dma->sourceIncrement == DMA_ADDRESS_INCREMENTED )
        {
            src++;
        }

        if ( dma->destinationIncrement == DMA_ADDRESS_INCREMENTED )
        {
            dst++;
        }
    }

    return DMA_RESULT_OK;
}

static DMA_Result MCAL_SoftDma_Wait      ( DMA * const dma , DMA_Controller * const controller , uint32_t timeoutLoop )
{
    ( void )dma;
    ( void )controller;
    ( void )timeoutLoop;
    return DMA_RESULT_OK;
}

static DMA_Result MCAL_SoftDma_Abort     ( DMA * const dma , DMA_Controller * const controller )
{
    ( void )dma;
    ( void )controller;
    return DMA_RESULT_OK;
}
