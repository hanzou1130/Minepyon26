/*-------------------------------------------------------------------------------------------------
    Layer       : MCAL
    Module      : PORT
    CPU         : R7F701684 RH850F1KMS-1
    Description : Port Driver
-------------------------------------------------------------------------------------------------*/
#ifndef PORT_H
#define PORT_H

/*-------------------------------------------------------------------------------------------------
    include
-------------------------------------------------------------------------------------------------*/
#include <stdint.h>

/*-------------------------------------------------------------------------------------------------
    define
-------------------------------------------------------------------------------------------------*/
#define PORT_PIN_MAX  16U

/*-------------------------------------------------------------------------------------------------
    type
-------------------------------------------------------------------------------------------------*/
typedef enum
{
    PORT_MODE_GPIO       = 0U,
    PORT_MODE_PERIPHERAL = 1U
} PORT_Mode;

typedef enum
{
    PORT_DIR_OUTPUT = 0U,
    PORT_DIR_INPUT  = 1U
} PORT_Direction;

typedef enum
{
    PORT_LEVEL_LOW  = 0U,
    PORT_LEVEL_HIGH = 1U
} PORT_Level;

typedef enum
{
    PORT_DRIVE_NORMAL = 0U,
    PORT_DRIVE_HIGH   = 1U
} PORT_DriveStrength;

typedef struct
{
    volatile uint16_t *P;
    volatile uint16_t *PPR;
    volatile uint16_t *PM;
    volatile uint16_t *PMC;
    volatile uint16_t *PU;
} PortRegisters;

typedef struct
{
    uint8_t            channel;
    uint8_t            pin;
    PortRegisters      regs;
} Port;

/*-------------------------------------------------------------------------------------------------
    signature
-------------------------------------------------------------------------------------------------*/
void       PORT_Constructor  ( Port * const this , uint8_t channel , uint8_t pin );
void       PORT_SetMode      ( const Port * const pin , PORT_Mode mode );
void       PORT_SetDirection ( const Port * const pin , PORT_Direction direction );
void       PORT_SetPullup    ( const Port * const pin , uint8_t enable );
void       PORT_SetDrive     ( uint8_t port , uint8_t pin , PORT_DriveStrength strength );
void       PORT_SetFunction  ( const Port * const pin , uint8_t functionNo );
void       PORT_SetInputBuffer ( const Port * const pin , uint8_t enable );
void       PORT_SetBidirection ( const Port * const pin , uint8_t enable );
void       PORT_SetPeripheralInput ( const Port * const pin , uint8_t enable );
void       PORT_SetOpenDrain ( const Port * const pin , uint8_t enable );
void       PORT_Write        ( const Port * const pin , PORT_Level level );
PORT_Level PORT_Read         ( const Port * const pin );
void       PORT_Toggle       ( const Port * const pin );

#endif
