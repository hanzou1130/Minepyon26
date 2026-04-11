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
#include "OSTM.h"
#include "I2C/I2C.h"
#include "SPI/SPI.h"

/*-------------------------------------------------------------------------------------------------
    define
-------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------
    object
-------------------------------------------------------------------------------------------------*/
DMA DMA_SPI0_TX;
DMA DMA_SPI0_RX;
DMA_Controller DMA_SPI0_TX_CTRL;
DMA_Controller DMA_SPI0_RX_CTRL;
OSTM OS_TMR;
I2C  I2C0;
I2C_RIIC I2C_RIIC_0;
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

    I2C_RIIC_InitConfig ( &I2C_RIIC_0 , I2C_RIIC0_CHANNEL );   /* SCL=P10_3, SDA=P10_2 */
    I2C_RIIC_Attach     ( &I2C0 , &I2C_RIIC_0 );

    I2C_Constructor ( &I2C0 );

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
    SPI_Destructor  ( &SPI0 );
    DMA_Destructor  ( &DMA_SPI0_TX );
    DMA_Destructor  ( &DMA_SPI0_RX );
    I2C_Destructor  ( &I2C0 );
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
