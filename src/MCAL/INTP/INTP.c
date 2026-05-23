/*-------------------------------------------------------------------------------------------------
    Layer       : MCAL
    Module      : INTP
    CPU         : R7F701684 RH850F1KMS-1
    Description : Interrupt Port Driver (derived from Port)
-------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------
    include
-------------------------------------------------------------------------------------------------*/
#include <stddef.h>
#include "INTP.h"

#define INTP_PIN_FUNCTION_NO   3U

/*-------------------------------------------------------------------------------------------------
    InitConfig
-------------------------------------------------------------------------------------------------*/
void INTP_InitConfig   ( INTP * const this )
{
    if ( this == NULL )
    {
        return;
    }

    PORT_Constructor( &this->base , 0U , 0U , PORT_INPUT );
    this->intpChannel = 0U;
    this->icuChannel  = 0U;
    this->sense       = ICU_EXT_SENSE_DISABLE;
    this->callback    = TrapHandler;
}

/*-------------------------------------------------------------------------------------------------
    Constructor
-------------------------------------------------------------------------------------------------*/
void INTP_Constructor  ( INTP * const this , uint8_t port , uint8_t pin , uint8_t intpChannel , uint16_t icuChannel )
{
    if ( this == NULL )
    {
        return;
    }

    PORT_Constructor   ( &this->base , port , pin , PORT_INPUT );
    PORT_SetFunction   ( &this->base , INTP_PIN_FUNCTION_NO );
    PORT_SetMode       ( &this->base , PORT_MODE_PERIPHERAL );
    PORT_SetDirection  ( &this->base , PORT_INPUT );
    PORT_SetPullup     ( &this->base , 1U );
    PORT_SetInputBuffer( &this->base , 1U );
    PORT_SetPeripheralInput ( &this->base , 1U );

    this->intpChannel = intpChannel;
    this->icuChannel  = icuChannel;

    ICU_SetExternalSense( this->intpChannel , this->sense );
    ICU_SetCallback     ( this->icuChannel , this->callback );
}

/*-------------------------------------------------------------------------------------------------
    SetSense
-------------------------------------------------------------------------------------------------*/
void INTP_SetSense     ( INTP * const this , ICU_ExternalSense sense )
{
    if ( this == NULL )
    {
        return;
    }

    this->sense = sense;
    ICU_SetExternalSense( this->intpChannel , this->sense );
}

/*-------------------------------------------------------------------------------------------------
    SetCallback
-------------------------------------------------------------------------------------------------*/
void INTP_SetCallback  ( INTP * const this , Callback callback )
{
    if ( this == NULL )
    {
        return;
    }

    if ( callback == NULL )
    {
        this->callback = TrapHandler;
    }
    else
    {
        this->callback = callback;
    }

    ICU_SetCallback( this->icuChannel , this->callback );
}

/*-------------------------------------------------------------------------------------------------
    Enable
-------------------------------------------------------------------------------------------------*/
void INTP_Enable       ( INTP * const this )
{
    if ( this == NULL )
    {
        return;
    }

    ICU_ClrRF ( this->icuChannel );
    ICU_Enable( this->icuChannel );
}

/*-------------------------------------------------------------------------------------------------
    Disable
-------------------------------------------------------------------------------------------------*/
void INTP_Disable      ( INTP * const this )
{
    if ( this == NULL )
    {
        return;
    }

    ICU_Disable( this->icuChannel );
}
