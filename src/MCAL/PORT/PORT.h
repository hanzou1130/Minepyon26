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
#include    <stdint.h>

/*-------------------------------------------------------------------------------------------------
    define
-------------------------------------------------------------------------------------------------*/
#define PORT_PIN_MAX  16U

#define L               0
#define H               1

#define PORT_GPIO       0

#define PORT_OUTPUT     0
#define PORT_INPUT      1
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
    PORT_LEVEL_LOW  = 0U,
    PORT_LEVEL_HIGH = 1U
} PORT_Level;

typedef enum
{
    PORT_DRIVE_NORMAL = 0U,
    PORT_DRIVE_HIGH   = 1U
} PORT_DriveStrength;

/*-------------------------------------------------------------------------------------------------
    VMT
-------------------------------------------------------------------------------------------------*/
typedef struct _PORT    PORT;
typedef struct _PORT_VMT PORT_VMT;

struct _PORT_VMT
{
    void       ( * SetMode )            ( PORT * const , PORT_Mode mode );
    void       ( * SetDirection )       ( PORT * const , uint8_t dir );
    void       ( * SetPullup )          ( PORT * const , uint8_t enable );
    void       ( * SetFunction )        ( PORT * const , uint8_t functionNo );
    void       ( * SetInputBuffer )     ( PORT * const , uint8_t enable );
    void       ( * SetBidirection )     ( PORT * const , uint8_t enable );
    void       ( * SetPeripheralInput ) ( PORT * const , uint8_t enable );
    void       ( * SetOpenDrain )       ( PORT * const , uint8_t enable );
    void       ( * Write )              ( PORT * const , PORT_Level level );
    PORT_Level ( * Read )               ( PORT * const );
    void       ( * Toggle )             ( PORT * const );
};

/*-------------------------------------------------------------------------------------------------
    class
-------------------------------------------------------------------------------------------------*/
struct _PORT
{
    const PORT_VMT     *vmt;
    uint8_t            channel;
    uint8_t            pin;
    uint8_t             dir;
};

/*-------------------------------------------------------------------------------------------------
    signature
-------------------------------------------------------------------------------------------------*/
PORT    *GetPORT        ( uint8_t unit , uint8_t ch );
void       PORT_Constructor  ( PORT * const this , uint8_t channel , uint8_t pin ,uint8_t dir );
void       PORT_SetMode      ( PORT * const pin , PORT_Mode mode );
void       PORT_SetDirection ( PORT * const pin , uint8_t dir );
void       PORT_SetPullup    ( PORT * const pin , uint8_t enable );
void       PORT_SetDrive     ( uint8_t PORT , uint8_t pin , PORT_DriveStrength strength );
void       PORT_SetFunction  ( PORT * const pin , uint8_t functionNo );
void       PORT_SetInputBuffer ( PORT * const pin , uint8_t enable );
void       PORT_SetBidirection ( PORT * const pin , uint8_t enable );
void       PORT_SetPeripheralInput ( PORT * const pin , uint8_t enable );
void       PORT_SetOpenDrain ( PORT * const pin , uint8_t enable );
void       PORT_Write        ( PORT * const pin , PORT_Level level );
PORT_Level PORT_Read         ( PORT * const pin );
void       PORT_Toggle       ( PORT * const pin );

#endif
