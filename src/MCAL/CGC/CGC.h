/*-------------------------------------------------------------------------------------------------
    Layer       : MCAL
    Module      : CGC
    CPU         : R7F701684 RH850F1KMS-1
    Description : Clock Generate Controller
-------------------------------------------------------------------------------------------------*/
#ifndef	CGC_H
#define CGC_H

/*-------------------------------------------------------------------------------------------------
    include
-------------------------------------------------------------------------------------------------*/
#include	<stdint.h>
#include	"Kernel.h"

/*-------------------------------------------------------------------------------------------------
    define
-------------------------------------------------------------------------------------------------*/
#define _WRITE_PROTECT_COMMAND         0x000000A5UL

#define ROSCSTPM_DEFAULT_VALUE         0x00000000UL
#define HSOSC_REQUEST_STOP             0x00000001UL
#define MAINOSC_ACTIVE                 0x00000001UL
#define MAINOSC_16MHZ                  0x00000000UL
#define MOSCSTPM_DEFAULT_VALUE         0x00000000UL
#define MAINOSC_OSC_MODE               0x00000000UL

#define PPLLCLK_SOURCE_MAINOSC         0x00000002UL
#define PPLLCLK_SOURCE_PPLLOUT         0x00000003UL
#define PPLLCLK_SOURCE_MASK            0x00000003UL
#define CPU_CLK_SOURCE_MAINOSC         0x00000002UL
#define CPU_CLK_SOURCE_CPLL1OUT        0x00000003UL
#define CPU_CLK_DIVIDER_1              0x00000001UL
#define CPU_CLK_DIVIDER_CPLL120        0x00000011UL

#define PLL1_CLKACT                    0x00000004UL
#define PLL1_INPUT_SOURCE_MAINOSC      0x00000001UL
#define PLL1_ENABLE_TRIGGER            0x00000001UL
#define PLL1C_SETTING_16MHZ_120MHZ     0x00010B3BUL

#define WDTA_CLK_SOURCE_LSOSC_128      0x00000001UL
#define CKSC_AWDTAD_STPM_DEFAULT_VALUE 0x00000002UL
#define WDTA_CLK_REQUEST_STOP          0x00000001UL

#define TAUJ_CLK_SOURCE_MAINOSC        0x00000002UL
#define TAUJ_CLK_DIVIDER_1             0x00000001UL
#define CKSC_ATAUJD_STPM_DEFAULT_VALUE 0x00000002UL
#define TAUJ_CLK_REQUEST_STOP          0x00000001UL

#define RTCA_CLK_SOURCE_MAINOSC        0x00000002UL
#define RTCA_CLK_DIVIDER_DISABLE       0x00000000UL

#define ADCA0_CLK_SOURCE_MAINOSC       0x00000002UL
#define ADCA0_CLK_DIVIDER_1            0x00000001UL
#define CKSC_AADCAD_STPM_DEFAULT_VALUE 0x00000002UL
#define ADCA0_CLK_REQUEST_STOP         0x00000001UL

#define RLIN_CLK_SOURCE_MAINOSC        0x00000002UL
#define RLIN_CLK_DIVIDER_1             0x00000001UL
#define CKSC_ILIND_STPM_DEFAULT_VALUE  0x00000002UL
#define RLIN_CLK_REQUEST_STOP          0x00000001UL

#define PERI1_CLK_SOURCE_PPLLCLK       0x00000001UL
#define PERI2_CLK_SOURCE_PPLLCLK2      0x00000001UL

#define RSCAN_CLK_SOURCE_MAINOSC       0x00000001UL
#define CKSC_ICANS_STPM_DEFAULT_VALUE  0x00000002UL
#define RSCAN_CLK_REQUEST_STOP         0x00000001UL
#define RSCANOSC_CLK_SOURCE_DISABLE    0x00000000UL

#define CSI_CLK_SOURCE_MAINOSC         0x00000003UL
#define IIC_CLK_SOURCE_PPLLCLK2        0x00000001UL

#define PROTCMD0						( *( volatile uint32_t * ) 0xFFF80000UL )
#define PROTS0							( *( volatile uint32_t * ) 0xFFF80004UL )
#define PROTCMD1						( *( volatile uint32_t * ) 0xFFF88000UL )
#define PROTS1							( *( volatile uint32_t * ) 0xFFF88004UL )

#define ROSCE							( *( volatile uint32_t * ) 0xFFF81000UL )
#define ROSCS							( *( volatile uint32_t * ) 0xFFF81004UL )
#define ROSCSTPM						( *( volatile uint32_t * ) 0xFFF81018UL )
#define ROSCUT							( *( volatile uint32_t * ) 0xFFF8101CUL )
#define MOSCE							( *( volatile uint32_t * ) 0xFFF81100UL )
#define MOSCS							( *( volatile uint32_t * ) 0xFFF81104UL )
#define MOSCC							( *( volatile uint32_t * ) 0xFFF81108UL )
#define MOSCST							( *( volatile uint32_t * ) 0xFFF8110CUL )
#define MOSCSTPM						( *( volatile uint32_t * ) 0xFFF81118UL )
#define MOSCM							( *( volatile uint32_t * ) 0xFFF8111CUL )

#define PLL1E							( *( volatile uint32_t * ) 0xFFF89000UL )
#define PLL1S							( *( volatile uint32_t * ) 0xFFF89004UL )
#define PLL1C							( *( volatile uint32_t * ) 0xFFF89008UL )

#define CKSC_CPUCLKS_CTL				( *( volatile uint32_t * ) 0xFFF8A000UL )
#define CKSC_CPUCLKS_ACT				( *( volatile uint32_t * ) 0xFFF8A008UL )
#define CKSC_PPLLCLKS_CTL				( *( volatile uint32_t * ) 0xFFF8A010UL )
#define CKSC_PPLLCLKS_ACT				( *( volatile uint32_t * ) 0xFFF8A018UL )

#define CKSC_PLL1IS_CTL					( *( volatile uint32_t * ) 0xFFF8A700UL )
#define CKSC_PLL1IS_ACT					( *( volatile uint32_t * ) 0xFFF8A708UL )

#define CKSC_CPUCLKD_CTL				( *( volatile uint32_t * ) 0xFFF8A100UL )
#define CKSC_CPUCLKD_ACT				( *( volatile uint32_t * ) 0xFFF8A108UL )

#define CKSC_AWDTAD_CTL					( *( volatile uint32_t * ) 0xFFF82000UL )
#define CKSC_AWDTAD_ACT					( *( volatile uint32_t * ) 0xFFF82008UL )
#define CKSC_AWDTAD_STPM				( *( volatile uint32_t * ) 0xFFF82018UL )

#define CKSC_ATAUJS_CTL					( *( volatile uint32_t * ) 0xFFF82100UL )
#define CKSC_ATAUJS_ACT					( *( volatile uint32_t * ) 0xFFF82108UL )
#define CKSC_ATAUJD_CTL					( *( volatile uint32_t * ) 0xFFF82200UL )
#define CKSC_ATAUJD_ACT					( *( volatile uint32_t * ) 0xFFF82208UL )
#define CKSC_ATAUJD_STPM				( *( volatile uint32_t * ) 0xFFF82218UL )

#define CKSC_ARTCAS_CTL					( *( volatile uint32_t * ) 0xFFF82300UL )
#define CKSC_ARTCAS_ACT					( *( volatile uint32_t * ) 0xFFF82308UL )
#define CKSC_ARTCAD_CTL					( *( volatile uint32_t * ) 0xFFF82400UL )
#define CKSC_ARTCAD_ACT					( *( volatile uint32_t * ) 0xFFF82408UL )
#define CKSC_ARTCAD_STPM				( *( volatile uint32_t * ) 0xFFF82418UL )

#define CKSC_AADCAS_CTL					( *( volatile uint32_t * ) 0xFFF82500UL )
#define CKSC_AADCAS_ACT					( *( volatile uint32_t * ) 0xFFF82508UL )
#define CKSC_AADCAD_CTL					( *( volatile uint32_t * ) 0xFFF82600UL )
#define CKSC_AADCAD_ACT					( *( volatile uint32_t * ) 0xFFF82608UL )
#define CKSC_AADCAD_STPM				( *( volatile uint32_t * ) 0xFFF82618UL )

#define CKSC_AFOUTS_CTL					( *( volatile uint32_t * ) 0xFFF82700UL )
#define CKSC_AFOUTS_ACT					( *( volatile uint32_t * ) 0xFFF82708UL )
#define CKSC_AFOUTS_STPM				( *( volatile uint32_t * ) 0xFFF82718UL )

#define CKSC_IPERI1S_CTL				( *( volatile uint32_t * ) 0xFFF8A200UL )
#define CKSC_IPERI1S_ACT				( *( volatile uint32_t * ) 0xFFF8A208UL )
#define CKSC_IPERI2S_CTL				( *( volatile uint32_t * ) 0xFFF8A300UL )
#define CKSC_IPERI2S_ACT				( *( volatile uint32_t * ) 0xFFF8A308UL )

#define CKSC_ILINS_CTL					( *( volatile uint32_t * ) 0xFFF8A400UL )
#define CKSC_ILINS_ACT					( *( volatile uint32_t * ) 0xFFF8A408UL )

#define CKSC_ILIND_CTL					( *( volatile uint32_t * ) 0xFFF8A800UL )
#define CKSC_ILIND_ACT					( *( volatile uint32_t * ) 0xFFF8A808UL )
#define CKSC_ILIND_STPM					( *( volatile uint32_t * ) 0xFFF8A818UL )

#define CKSC_ICANS_CTL					( *( volatile uint32_t * ) 0xFFF8A900UL )
#define CKSC_ICANS_ACT					( *( volatile uint32_t * ) 0xFFF8A908UL )
#define CKSC_ICANS_STPM					( *( volatile uint32_t * ) 0xFFF8A918UL )

#define CKSC_ICANOSCD_CTL				( *( volatile uint32_t * ) 0xFFF8AA00UL )
#define CKSC_ICANOSCD_ACT				( *( volatile uint32_t * ) 0xFFF8AA08UL )
#define CKSC_ICANOSCD_STPM				( *( volatile uint32_t * ) 0xFFF8AA18UL )

#define CKSC_ICSIS_CTL					( *( volatile uint32_t * ) 0xFFF8AB00UL )
#define CKSC_ICSIS_ACT					( *( volatile uint32_t * ) 0xFFF8AB08UL )

#define CKSC_IIICS_CTL					( *( volatile uint32_t * ) 0xFFF8AC00UL )
#define CKSC_IIICS_ACT					( *( volatile uint32_t * ) 0xFFF8AC08UL )

/*-------------------------------------------------------------------------------------------------
    signature
-------------------------------------------------------------------------------------------------*/
void    CGC_SetHSIntOSC     ( void );
void    CGC_SetMainOSC      ( void );
void    CGC_MainOSC_Start   ( void );
void    CGC_Constructor     ( void );

#endif
