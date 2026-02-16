/*-------------------------------------------------------------------------------------------------
    Layer       : MCAL
    Module      : I2C_Config
    CPU         : R7F701684 RH850F1KMS-1
    Description : I2C backend selection and board configuration
-------------------------------------------------------------------------------------------------*/
#ifndef I2C_CONFIG_H
#define I2C_CONFIG_H

/*-----------------------------------------------------------------------------
    backend select
-----------------------------------------------------------------------------*/
#define I2C_BACKEND_SW    0U
#define I2C_BACKEND_RIIC  1U

#ifndef I2C_BACKEND_SELECT
#define I2C_BACKEND_SELECT I2C_BACKEND_RIIC
#endif

/*-----------------------------------------------------------------------------
    software I2C pin mapping
-----------------------------------------------------------------------------*/
#define I2C_SW0_SCL_PORT  10U
#define I2C_SW0_SCL_PIN    3U
#define I2C_SW0_SDA_PORT  10U
#define I2C_SW0_SDA_PIN    2U

/*-----------------------------------------------------------------------------
    RIIC mapping
-----------------------------------------------------------------------------*/
#define I2C_RIIC0_CHANNEL  0U

#ifndef I2C_RIIC_USE_SW_FALLBACK
#define I2C_RIIC_USE_SW_FALLBACK 0U
#endif

#ifndef I2C_RIIC_INTERNAL_CLOCK_HZ
#define I2C_RIIC_INTERNAL_CLOCK_HZ 40000000UL
#endif

#define I2C_RIIC0_SCL_PORT 10U
#define I2C_RIIC0_SCL_PIN   3U
#define I2C_RIIC0_SDA_PORT 10U
#define I2C_RIIC0_SDA_PIN   2U

#define I2C_RIIC1_SCL_PORT  8U
#define I2C_RIIC1_SCL_PIN   1U
#define I2C_RIIC1_SDA_PORT  8U
#define I2C_RIIC1_SDA_PIN   0U

#ifndef RIIC0_BASE_ADDR
#define RIIC0_BASE_ADDR 0xFFCA0000UL
#endif

#ifndef RIIC1_BASE_ADDR
#define RIIC1_BASE_ADDR 0xFFCA0080UL
#endif

#endif
