/*-------------------------------------------------------------------------------------------------
* File Name     : CGC.h
* Device(s)     : R7F701684
* Description   : CGC interface and minimal register definitions
-------------------------------------------------------------------------------------------------*/
#ifndef CGC_H
#define CGC_H

/*-------------------------------------------------------------------------------------------------
    include
-------------------------------------------------------------------------------------------------*/
#include <stdint.h>

#define NOP()                       do { } while (0)
#define __syncp()                   do { } while (0)

/*-------------------------------------------------------------------------------------------------
    define
-------------------------------------------------------------------------------------------------*/
#define _WRITE_PROTECT_COMMAND              (0x000000A5UL)

#define _CGC_ROSCSTPM_DEFAULT_VALUE         (0x00000000UL)
#define _CGC_HSOSC_REQUEST_STOP             (0x00000001UL)
#define _CGC_MAINOSC_ACTIVE                 (0x00000001UL)
#define _CGC_MAINOSC_16MHZ                  (0x00000000UL)
#define _CGC_MOSCSTPM_DEFAULT_VALUE         (0x00000000UL)
#define _CGC_MAINOSC_OSC_MODE               (0x00000000UL)

#define _CGC_PPLLCLK_SOURCE_MAINOSC         (0x00000001UL)
#define _CGC_PPLLCLK_SOURCE_ACTIVE          (0x00000001UL)
#define _CGC_CPU_CLK_SOURCE_MAINOSC         (0x00000001UL)
#define _CGC_CPU_CLK_DIVIDER_1              (0x00000000UL)

#define _CGC_WDTA_CLK_SOURCE_LSOSC_128      (0x00000000UL)
#define _CGC_CKSC_AWDTAD_STPM_DEFAULT_VALUE (0x00000000UL)
#define _CGC_WDTA_CLK_REQUEST_STOP           (0x00000001UL)

#define _CGC_TAUJ_CLK_SOURCE_MAINOSC        (0x00000001UL)
#define _CGC_TAUJ_CLK_DIVIDER_1             (0x00000000UL)
#define _CGC_CKSC_ATAUJD_STPM_DEFAULT_VALUE (0x00000000UL)
#define _CGC_TAUJ_CLK_REQUEST_STOP          (0x00000001UL)

#define _CGC_RTCA_CLK_SOURCE_MAINOSC        (0x00000001UL)
#define _CGC_RTCA_CLK_DIVIDER_DISABLE       (0x00000000UL)

#define _CGC_ADCA0_CLK_SOURCE_MAINOSC       (0x00000001UL)
#define _CGC_ADCA0_CLK_DIVIDER_1            (0x00000000UL)
#define _CGC_CKSC_AADCAD_STPM_DEFAULT_VALUE (0x00000000UL)
#define _CGC_ADCA0_CLK_REQUEST_STOP         (0x00000001UL)

#define _CGC_RLIN_CLK_SOURCE_MAINOSC        (0x00000001UL)
#define _CGC_RLIN_CLK_DIVIDER_1             (0x00000000UL)
#define _CGC_CKSC_ILIND_STPM_DEFAULT_VALUE  (0x00000000UL)
#define _CGC_RLIN_CLK_REQUEST_STOP          (0x00000001UL)

#define _CGC_PERI1_CLK_SOURCE_PPLLCLK       (0x00000001UL)
#define _CGC_PERI2_CLK_SOURCE_PPLLCLK       (0x00000001UL)
#define _CGC_PERI2_CLK_SOURCE_PPLLCLK2      (0x00000002UL)

#define _CGC_RSCAN_CLK_SOURCE_MAINOSC       (0x00000001UL)
#define _CGC_CKSC_ICANS_STPM_DEFAULT_VALUE  (0x00000000UL)
#define _CGC_RSCAN_CLK_REQUEST_STOP         (0x00000001UL)
#define _CGC_RSCANOSC_CLK_SOURCE_DISABLE    (0x00000000UL)

#define _CGC_CSI_CLK_SOURCE_MAINOSC         (0x00000001UL)
#define _CGC_IIC_CLK_SOURCE_PPLLCLK         (0x00000001UL)
#define _CGC_IIC_CLK_SOURCE_PPLLCLK2        (0x00000002UL)

typedef struct
{
    volatile uint32_t PROTCMD0;
    volatile uint32_t PROTCMD1;
} CGC_WPROTR_Type;

typedef struct
{
    volatile uint32_t ROSCSTPM;
    volatile uint32_t MOSCE;
    volatile uint32_t MOSCS;
    volatile uint32_t MOSCC;
    volatile uint32_t MOSCST;
    volatile uint32_t MOSCSTPM;
    volatile uint32_t MOSCM;
    volatile uint32_t CKSC_PPLLCLKS_CTL;
    volatile uint32_t CKSC_PPLLCLKS_ACT;
    volatile uint32_t CKSC_CPUCLKS_CTL;
    volatile uint32_t CKSC_CPUCLKS_ACT;
    volatile uint32_t CKSC_CPUCLKD_CTL;
    volatile uint32_t CKSC_CPUCLKD_ACT;
    volatile uint32_t CKSC_AWDTAD_CTL;
    volatile uint32_t CKSC_AWDTAD_ACT;
    volatile uint32_t CKSC_AWDTAD_STPM;
    volatile uint32_t CKSC_ATAUJS_CTL;
    volatile uint32_t CKSC_ATAUJS_ACT;
    volatile uint32_t CKSC_ATAUJD_CTL;
    volatile uint32_t CKSC_ATAUJD_ACT;
    volatile uint32_t CKSC_ATAUJD_STPM;
    volatile uint32_t CKSC_ARTCAS_CTL;
    volatile uint32_t CKSC_ARTCAS_ACT;
    volatile uint32_t CKSC_ARTCAD_CTL;
    volatile uint32_t CKSC_ARTCAD_ACT;
    volatile uint32_t CKSC_AADCAS_CTL;
    volatile uint32_t CKSC_AADCAS_ACT;
    volatile uint32_t CKSC_AADCAD_CTL;
    volatile uint32_t CKSC_AADCAD_ACT;
    volatile uint32_t CKSC_AADCAD_STPM;
    volatile uint32_t CKSC_ILINS_CTL;
    volatile uint32_t CKSC_ILINS_ACT;
    volatile uint32_t CKSC_ILIND_CTL;
    volatile uint32_t CKSC_ILIND_ACT;
    volatile uint32_t CKSC_ILIND_STPM;
    volatile uint32_t CKSC_IPERI1S_CTL;
    volatile uint32_t CKSC_IPERI1S_ACT;
    volatile uint32_t CKSC_IPERI2S_CTL;
    volatile uint32_t CKSC_IPERI2S_ACT;
    volatile uint32_t CKSC_ICANS_CTL;
    volatile uint32_t CKSC_ICANS_ACT;
    volatile uint32_t CKSC_ICANS_STPM;
    volatile uint32_t CKSC_ICANOSCD_CTL;
    volatile uint32_t CKSC_ICANOSCD_ACT;
    volatile uint32_t CKSC_ICSIS_CTL;
    volatile uint32_t CKSC_ICSIS_ACT;
    volatile uint32_t CKSC_IIICS_CTL;
    volatile uint32_t CKSC_IIICS_ACT;
} CGC_CLKCTL_Type;

#define WPROTR      (*(volatile CGC_WPROTR_Type *)0xFFF80000UL)
#define CLKCTL      (*(volatile CGC_CLKCTL_Type *)0xFFF81000UL)

#define CGC_REG_PROTCMD0   (WPROTR.PROTCMD0)
#define CGC_REG_PROTCMD1   (WPROTR.PROTCMD1)

#define CGC_REG_ROSCSTPM   (*(volatile uint32_t *)0xFFF81018UL)
#define CGC_REG_MOSCE      (*(volatile uint32_t *)0xFFF81100UL)
#define CGC_REG_MOSCS      (*(volatile uint32_t *)0xFFF81104UL)
#define CGC_REG_MOSCC      (*(volatile uint32_t *)0xFFF81108UL)
#define CGC_REG_MOSCST     (*(volatile uint32_t *)0xFFF8110CUL)
#define CGC_REG_MOSCSTPM   (*(volatile uint32_t *)0xFFF81118UL)
#define CGC_REG_MOSCM      (*(volatile uint32_t *)0xFFF8111CUL)

#define CGC_REG_CKSC_CPUCLKS_CTL    (*(volatile uint32_t *)0xFFF8A000UL)
#define CGC_REG_CKSC_CPUCLKS_ACT    (*(volatile uint32_t *)0xFFF8A008UL)
#define CGC_REG_CKSC_PPLLCLKS_CTL   (*(volatile uint32_t *)0xFFF8A010UL)
#define CGC_REG_CKSC_PPLLCLKS_ACT   (*(volatile uint32_t *)0xFFF8A018UL)

#define CGC_REG_CKSC_CPUCLKD_CTL    (*(volatile uint32_t *)0xFFF8A100UL)
#define CGC_REG_CKSC_CPUCLKD_ACT    (*(volatile uint32_t *)0xFFF8A108UL)

#define CGC_REG_CKSC_AWDTAD_CTL     (*(volatile uint32_t *)0xFFF82000UL)
#define CGC_REG_CKSC_AWDTAD_ACT     (*(volatile uint32_t *)0xFFF82008UL)
#define CGC_REG_CKSC_AWDTAD_STPM    (*(volatile uint32_t *)0xFFF82018UL)

#define CGC_REG_CKSC_ATAUJS_CTL     (*(volatile uint32_t *)0xFFF82100UL)
#define CGC_REG_CKSC_ATAUJS_ACT     (*(volatile uint32_t *)0xFFF82108UL)
#define CGC_REG_CKSC_ATAUJD_CTL     (*(volatile uint32_t *)0xFFF82200UL)
#define CGC_REG_CKSC_ATAUJD_ACT     (*(volatile uint32_t *)0xFFF82208UL)
#define CGC_REG_CKSC_ATAUJD_STPM    (*(volatile uint32_t *)0xFFF82218UL)

#define CGC_REG_CKSC_ARTCAS_CTL     (*(volatile uint32_t *)0xFFF82300UL)
#define CGC_REG_CKSC_ARTCAS_ACT     (*(volatile uint32_t *)0xFFF82308UL)
#define CGC_REG_CKSC_ARTCAD_CTL     (*(volatile uint32_t *)0xFFF82400UL)
#define CGC_REG_CKSC_ARTCAD_ACT     (*(volatile uint32_t *)0xFFF82408UL)

#define CGC_REG_CKSC_AADCAS_CTL     (*(volatile uint32_t *)0xFFF82500UL)
#define CGC_REG_CKSC_AADCAS_ACT     (*(volatile uint32_t *)0xFFF82508UL)
#define CGC_REG_CKSC_AADCAD_CTL     (*(volatile uint32_t *)0xFFF82600UL)
#define CGC_REG_CKSC_AADCAD_ACT     (*(volatile uint32_t *)0xFFF82608UL)
#define CGC_REG_CKSC_AADCAD_STPM    (*(volatile uint32_t *)0xFFF82618UL)

#define CGC_REG_CKSC_IPERI1S_CTL    (*(volatile uint32_t *)0xFFF8A200UL)
#define CGC_REG_CKSC_IPERI1S_ACT    (*(volatile uint32_t *)0xFFF8A208UL)
#define CGC_REG_CKSC_IPERI2S_CTL    (*(volatile uint32_t *)0xFFF8A300UL)
#define CGC_REG_CKSC_IPERI2S_ACT    (*(volatile uint32_t *)0xFFF8A308UL)

#define CGC_REG_CKSC_ILINS_CTL      (*(volatile uint32_t *)0xFFF8A400UL)
#define CGC_REG_CKSC_ILINS_ACT      (*(volatile uint32_t *)0xFFF8A408UL)

#define CGC_REG_CKSC_ILIND_CTL      (*(volatile uint32_t *)0xFFF8A800UL)
#define CGC_REG_CKSC_ILIND_ACT      (*(volatile uint32_t *)0xFFF8A808UL)
#define CGC_REG_CKSC_ILIND_STPM     (*(volatile uint32_t *)0xFFF8A818UL)

#define CGC_REG_CKSC_ICANS_CTL      (*(volatile uint32_t *)0xFFF8A900UL)
#define CGC_REG_CKSC_ICANS_ACT      (*(volatile uint32_t *)0xFFF8A908UL)
#define CGC_REG_CKSC_ICANS_STPM     (*(volatile uint32_t *)0xFFF8A918UL)

#define CGC_REG_CKSC_ICANOSCD_CTL   (*(volatile uint32_t *)0xFFF8AA00UL)
#define CGC_REG_CKSC_ICANOSCD_ACT   (*(volatile uint32_t *)0xFFF8AA08UL)

#define CGC_REG_CKSC_ICSIS_CTL      (*(volatile uint32_t *)0xFFF8AB00UL)
#define CGC_REG_CKSC_ICSIS_ACT      (*(volatile uint32_t *)0xFFF8AB08UL)

#define CGC_REG_CKSC_IIICS_CTL      (*(volatile uint32_t *)0xFFF8AC00UL)
#define CGC_REG_CKSC_IIICS_ACT      (*(volatile uint32_t *)0xFFF8AC08UL)

extern uint32_t g_cg_sync_read;

/*-------------------------------------------------------------------------------------------------
    include
-------------------------------------------------------------------------------------------------*/
void    CGC_SetHSIntOSC     ( void );
void    CGC_SetMainOSC      ( void );
void    CGC_MainOSC_Start   ( void );
void    CGC_Constructor     ( void );

#endif
