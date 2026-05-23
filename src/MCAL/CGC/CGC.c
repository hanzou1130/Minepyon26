/*-------------------------------------------------------------------------------------------------
    Layer       : MCAL
    Module      : CGC
    CPU         : R7F701684 RH850F1KMS-1
    Description : Clock Generate Controller
-------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------
    pragma
-------------------------------------------------------------------------------------------------*/
#pragma diag_suppress 177

/*-------------------------------------------------------------------------------------------------
    include
-------------------------------------------------------------------------------------------------*/
#include    <stdint.h>
#include    "CGC.h"

/*-------------------------------------------------------------------------------------------------
    define
-------------------------------------------------------------------------------------------------*/
#define MOSCDISTRG                  0x00000002UL
#define MOSCENTRG                   0x00000001UL

#define MAINOSC_24MGAIN             0x00000000UL
#define MAINOSC_20MGAIN             0x00000001UL
#define MAINOSC_16MGAIN             0x00000002UL
#define MAINOSC_8MGAIN              0x00000003UL

#define MAINOSC_OSC                 0x00000000UL
#define MAINOSC_EXCLK               0x00000001UL

#define MOSCCLKACT                  0x00000004UL

#define MAINOSC_STOP                0x00000002UL
#define MAINOSC_CONTINUE            0x00000003UL

#define CGC_CLK_SOURCE_MASK         0x00000007UL
#define CGC_CLK_DIVIDER_MASK        0x00000007UL
#define CGC_CPU_CLK_SOURCE_MASK     0x00000003UL

/*-------------------------------------------------------------------------------------------------
    signature
-------------------------------------------------------------------------------------------------*/
static void MainOSC_WaitOperation   ( void );
static void MainOSC_Disable         ( void );
static void MainOSC_Enable          ( void );
static void MainOSC_SetGain         ( uint32_t gain );
static void MainOSC_SetMode         ( uint32_t mode );
static void MainOSC_Stabilizer      ( void );
static void CGC_SetPLL1             ( void );
static void CGC_WaitUntilMasked     ( volatile uint32_t *reg, uint32_t mask, uint32_t value );

/*-------------------------------------------------------------------------------------------------
    CGC_WaitUntilMasked
-------------------------------------------------------------------------------------------------*/
static void CGC_WaitUntilMasked     ( volatile uint32_t *reg, uint32_t mask, uint32_t value )
{
    while ( ( ( *reg ) & mask ) != value )
    {
    }
}

/*-------------------------------------------------------------------------------------------------
    HSIntOSC
-------------------------------------------------------------------------------------------------*/
void CGC_SetHSIntOSC ( void )
{
    /* HS IntOSC setting */
    ROSCSTPM = ROSCSTPM_DEFAULT_VALUE | HSOSC_REQUEST_STOP;
}

/*-------------------------------------------------------------------------------------------------
    MainOSC
-------------------------------------------------------------------------------------------------*/
static void MainOSC_WaitOperation   ( void )
{
    while ( ( ( MOSCE & MOSCDISTRG ) == MOSCDISTRG )
         || ( ( MOSCE & MOSCENTRG  ) == MOSCENTRG  ) )
    {
    }
}

static void MainOSC_Disable         ( void )
{
    PROTCMD0 =  _WRITE_PROTECT_COMMAND;
    MOSCE    =  MOSCDISTRG;
    MOSCE    = ~MOSCDISTRG;
    MOSCE    =  MOSCDISTRG;

    while ( ( MOSCS & MOSCCLKACT ) == MOSCCLKACT )
    {
    }
}

static void MainOSC_Enable          ( void )
{
    PROTCMD0 =  _WRITE_PROTECT_COMMAND;
    MOSCE    =  MOSCENTRG;
    MOSCE    = ~MOSCENTRG;
    MOSCE    =  MOSCENTRG;

    while ( ( MOSCS & MOSCCLKACT ) != MOSCCLKACT )
    {
    }
}

static void MainOSC_SetGain         ( uint32_t gain )
{
    PROTCMD0 =  _WRITE_PROTECT_COMMAND;
    MOSCC    =  gain;
    MOSCC    = ~gain;
    MOSCC    =  gain;
}

static void MainOSC_SetMode         ( uint32_t mode )
{
    PROTCMD0 =  _WRITE_PROTECT_COMMAND;
    MOSCM    =  mode;
    MOSCM    = ~mode;
    MOSCM    =  mode;
}

static void MainOSC_Stabilizer      ( void )
{
    PROTCMD0 =  _WRITE_PROTECT_COMMAND;
    MOSCST   =  0x44C0UL;
    MOSCST   = ~0x44C0UL;
    MOSCST   =  0x44C0UL;

    MainOSC_WaitOperation   ( );
}

/*-------------------------------------------------------------------------------------------------
    CGC_SetMainOSC
-------------------------------------------------------------------------------------------------*/
void CGC_SetMainOSC ( void )
{
    MOSCSTPM = MAINOSC_STOP;
    if ( ( MOSCS & MOSCCLKACT ) == MOSCCLKACT )
    {
        MainOSC_WaitOperation   ( );
        MainOSC_Disable         ( );
    }
    MainOSC_SetMode     ( MAINOSC_OSC       );
    MainOSC_SetGain     ( MAINOSC_16MGAIN   );
    MainOSC_Stabilizer  ( );
    MainOSC_Enable      ( );
}

/*-------------------------------------------------------------------------------------------------
    CGC_MainOSC_Start
-------------------------------------------------------------------------------------------------*/
void CGC_MainOSC_Start ( void )
{
    CGC_SetMainOSC();
}


/*-------------------------------------------------------------------------------------------------
    CGC_SetPPLLCLK
-------------------------------------------------------------------------------------------------*/
static void CGC_SetPPLLCLK ( void )
{
    /* PPLLCLK setting */
    PROTCMD1          =  _WRITE_PROTECT_COMMAND;
    CKSC_PPLLCLKS_CTL =  PPLLCLK_SOURCE_PPLLOUT;
    CKSC_PPLLCLKS_CTL = ~PPLLCLK_SOURCE_PPLLOUT;
    CKSC_PPLLCLKS_CTL =  PPLLCLK_SOURCE_PPLLOUT;

    while ( ( CKSC_PPLLCLKS_ACT & PPLLCLK_SOURCE_MASK ) != PPLLCLK_SOURCE_PPLLOUT )
    {
        NOP();
    }
}

/*-------------------------------------------------------------------------------------------------
    CGC_SetPLL1
-------------------------------------------------------------------------------------------------*/
static void CGC_SetPLL1 ( void )
{
    /* Program PLL1 parameters for MainOSC 16MHz operation. */
    PROTCMD1 =  _WRITE_PROTECT_COMMAND;
    PLL1C    =  PLL1C_SETTING_16MHZ_120MHZ;
    PLL1C    = ~PLL1C_SETTING_16MHZ_120MHZ;
    PLL1C    =  PLL1C_SETTING_16MHZ_120MHZ;

    /* Select MainOSC as PLL1 input clock. */
    PROTCMD1         =  _WRITE_PROTECT_COMMAND;
    CKSC_PLL1IS_CTL  =  PLL1_INPUT_SOURCE_MAINOSC;
    CKSC_PLL1IS_CTL  = ~PLL1_INPUT_SOURCE_MAINOSC;
    CKSC_PLL1IS_CTL  =  PLL1_INPUT_SOURCE_MAINOSC;

    while ( ( CKSC_PLL1IS_ACT & PPLLCLK_SOURCE_MASK ) != PLL1_INPUT_SOURCE_MAINOSC )
    {
        NOP();
    }

    if ( ( PLL1S & PLL1_CLKACT ) != PLL1_CLKACT )
    {
        PROTCMD1 =  _WRITE_PROTECT_COMMAND;
        PLL1E    =  PLL1_ENABLE_TRIGGER;
        PLL1E    = ~PLL1_ENABLE_TRIGGER;
        PLL1E    =  PLL1_ENABLE_TRIGGER;

        while ( ( PLL1S & PLL1_CLKACT ) != PLL1_CLKACT )
        {
            NOP();
        }
    }
}

/*-------------------------------------------------------------------------------------------------
    CGC_SetCPUClock
-------------------------------------------------------------------------------------------------*/
static void CGC_SetCPUClock ( void )
{
    /* CPU clock setting */
    PROTCMD1         =  _WRITE_PROTECT_COMMAND;
    CKSC_CPUCLKS_CTL =  CPU_CLK_SOURCE_CPLL1OUT;
    CKSC_CPUCLKS_CTL = ~CPU_CLK_SOURCE_CPLL1OUT;
    CKSC_CPUCLKS_CTL =  CPU_CLK_SOURCE_CPLL1OUT;

    while ( ( CKSC_CPUCLKS_ACT & CGC_CPU_CLK_SOURCE_MASK ) != CPU_CLK_SOURCE_CPLL1OUT )
    {
        NOP();
    }

    PROTCMD1         =  _WRITE_PROTECT_COMMAND;
    CKSC_CPUCLKD_CTL =  CPU_CLK_DIVIDER_CPLL120;
    CKSC_CPUCLKD_CTL = ~CPU_CLK_DIVIDER_CPLL120;
    CKSC_CPUCLKD_CTL =  CPU_CLK_DIVIDER_CPLL120;

    while ( CKSC_CPUCLKD_ACT != CPU_CLK_DIVIDER_CPLL120 )
    {
        NOP();
    }
}

/*-------------------------------------------------------------------------------------------------
    CGC_SetWDTA0Clock
-------------------------------------------------------------------------------------------------*/
static void CGC_SetWDTA0Clock ( void )
{
    /* WDTA0 clock domain setting */
    PROTCMD0        =  _WRITE_PROTECT_COMMAND;
    CKSC_AWDTAD_CTL =  WDTA_CLK_SOURCE_LSOSC_128;
    CKSC_AWDTAD_CTL = ~WDTA_CLK_SOURCE_LSOSC_128;
    CKSC_AWDTAD_CTL =  WDTA_CLK_SOURCE_LSOSC_128;

    while ( CKSC_AWDTAD_ACT != WDTA_CLK_SOURCE_LSOSC_128 )
    {
        NOP();
    }
    CKSC_AWDTAD_STPM = CKSC_AWDTAD_STPM_DEFAULT_VALUE | WDTA_CLK_REQUEST_STOP;
}


/*-------------------------------------------------------------------------------------------------
    CGC_SetTAUJ0Clock
-------------------------------------------------------------------------------------------------*/
static void CGC_SetTAUJ0Clock ( void )
{
    /* TAUJ0 clock domain setting */
    PROTCMD0        =  _WRITE_PROTECT_COMMAND;
    CKSC_ATAUJS_CTL =  TAUJ_CLK_SOURCE_MAINOSC;
    CKSC_ATAUJS_CTL = ~TAUJ_CLK_SOURCE_MAINOSC;
    CKSC_ATAUJS_CTL =  TAUJ_CLK_SOURCE_MAINOSC;

    while ( CKSC_ATAUJS_ACT != TAUJ_CLK_SOURCE_MAINOSC )
    {
        NOP();
    }

    PROTCMD0        =  _WRITE_PROTECT_COMMAND;
    CKSC_ATAUJD_CTL =  TAUJ_CLK_DIVIDER_1;
    CKSC_ATAUJD_CTL = ~TAUJ_CLK_DIVIDER_1;
    CKSC_ATAUJD_CTL =  TAUJ_CLK_DIVIDER_1;

    while ( ( CKSC_ATAUJD_ACT & CGC_CLK_DIVIDER_MASK ) != TAUJ_CLK_DIVIDER_1 )
    {
        NOP();
    }
    CKSC_ATAUJD_STPM = CKSC_ATAUJD_STPM_DEFAULT_VALUE | TAUJ_CLK_REQUEST_STOP;
}

/*-------------------------------------------------------------------------------------------------
    CGC_SetRTCA0Clock
-------------------------------------------------------------------------------------------------*/
static void CGC_SetRTCA0Clock ( void )
{
    /* RTCA0 clock domain setting */
    PROTCMD0        =  _WRITE_PROTECT_COMMAND;
    CKSC_ARTCAS_CTL =  RTCA_CLK_SOURCE_MAINOSC;
    CKSC_ARTCAS_CTL = ~RTCA_CLK_SOURCE_MAINOSC;
    CKSC_ARTCAS_CTL =  RTCA_CLK_SOURCE_MAINOSC;

    while ( CKSC_ARTCAS_ACT != RTCA_CLK_SOURCE_MAINOSC )
    {
        NOP();
    }

    PROTCMD0        =  _WRITE_PROTECT_COMMAND;
    CKSC_ARTCAD_CTL =  RTCA_CLK_DIVIDER_DISABLE;
    CKSC_ARTCAD_CTL = ~RTCA_CLK_DIVIDER_DISABLE;
    CKSC_ARTCAD_CTL =  RTCA_CLK_DIVIDER_DISABLE;

    while ( ( CKSC_ARTCAD_ACT & CGC_CLK_DIVIDER_MASK ) != RTCA_CLK_DIVIDER_DISABLE )
    {
        NOP();
    }
}

/*-------------------------------------------------------------------------------------------------
    CGC_SetADCA0Clock
-------------------------------------------------------------------------------------------------*/
static void CGC_SetADCA0Clock ( void )
{
    /* ADCA0 clock domain setting */
    PROTCMD0        =  _WRITE_PROTECT_COMMAND;
    CKSC_AADCAS_CTL =  ADCA0_CLK_SOURCE_MAINOSC;
    CKSC_AADCAS_CTL = ~ADCA0_CLK_SOURCE_MAINOSC;
    CKSC_AADCAS_CTL =  ADCA0_CLK_SOURCE_MAINOSC;

    while ( CKSC_AADCAS_ACT != ADCA0_CLK_SOURCE_MAINOSC )
    {
        NOP();
    }

    PROTCMD0        =  _WRITE_PROTECT_COMMAND;
    CKSC_AADCAD_CTL =  ADCA0_CLK_DIVIDER_1;
    CKSC_AADCAD_CTL = ~ADCA0_CLK_DIVIDER_1;
    CKSC_AADCAD_CTL =  ADCA0_CLK_DIVIDER_1;

    while ( ( CKSC_AADCAD_ACT & CGC_CLK_DIVIDER_MASK ) != ADCA0_CLK_DIVIDER_1 )
    {
        NOP();
    }
    CKSC_AADCAD_STPM = CKSC_AADCAD_STPM_DEFAULT_VALUE | ADCA0_CLK_REQUEST_STOP;
}

/*-------------------------------------------------------------------------------------------------
    CGC_SetRLINClock
-------------------------------------------------------------------------------------------------*/
static void CGC_SetRLINClock ( void )
{
    /* RLIN clock domain setting */
    PROTCMD1       =  _WRITE_PROTECT_COMMAND;
    CKSC_ILINS_CTL =  RLIN_CLK_SOURCE_MAINOSC;
    CKSC_ILINS_CTL = ~RLIN_CLK_SOURCE_MAINOSC;
    CKSC_ILINS_CTL =  RLIN_CLK_SOURCE_MAINOSC;

    while ( CKSC_ILINS_ACT != RLIN_CLK_SOURCE_MAINOSC )
    {
        NOP();
    }

    PROTCMD1       =  _WRITE_PROTECT_COMMAND;
    CKSC_ILIND_CTL =  RLIN_CLK_DIVIDER_1;
    CKSC_ILIND_CTL = ~RLIN_CLK_DIVIDER_1;
    CKSC_ILIND_CTL =  RLIN_CLK_DIVIDER_1;

    while ( ( CKSC_ILIND_ACT & CGC_CLK_DIVIDER_MASK ) != RLIN_CLK_DIVIDER_1 )
    {
        NOP();
    }
    CKSC_ILIND_STPM = CKSC_ILIND_STPM_DEFAULT_VALUE | RLIN_CLK_REQUEST_STOP;
}

/*-------------------------------------------------------------------------------------------------
    CGC_SetPeripheralClock
-------------------------------------------------------------------------------------------------*/
static void CGC_SetPeripheralClock ( void )
{
    uint32_t expectedPeri2Source;

    /* Peripheral clock domain setting */
    PROTCMD1         =  _WRITE_PROTECT_COMMAND;
    CKSC_IPERI1S_CTL =  PERI1_CLK_SOURCE_PPLLCLK;
    CKSC_IPERI1S_CTL = ~PERI1_CLK_SOURCE_PPLLCLK;
    CKSC_IPERI1S_CTL =  PERI1_CLK_SOURCE_PPLLCLK;

    while ( CKSC_IPERI1S_ACT != PERI1_CLK_SOURCE_PPLLCLK )
    {
        NOP();
    }

    PROTCMD1         =  _WRITE_PROTECT_COMMAND;
    CKSC_IPERI2S_CTL =  PERI2_CLK_SOURCE_PPLLCLK2;
    CKSC_IPERI2S_CTL = ~PERI2_CLK_SOURCE_PPLLCLK2;
    CKSC_IPERI2S_CTL =  PERI2_CLK_SOURCE_PPLLCLK2;

    expectedPeri2Source =  CKSC_IPERI2S_CTL & CGC_CLK_SOURCE_MASK;
    while ( ( CKSC_IPERI2S_ACT & CGC_CLK_SOURCE_MASK ) != expectedPeri2Source )
    {
        NOP();
    }
}

/*-------------------------------------------------------------------------------------------------
    CGC_SetRSCANClock
-------------------------------------------------------------------------------------------------*/
static void CGC_SetRSCANClock ( void )
{
    /* RS-CANn clock domains setting */
    PROTCMD1       =  _WRITE_PROTECT_COMMAND;
    CKSC_ICANS_CTL =  RSCAN_CLK_SOURCE_MAINOSC;
    CKSC_ICANS_CTL = ~RSCAN_CLK_SOURCE_MAINOSC;
    CKSC_ICANS_CTL =  RSCAN_CLK_SOURCE_MAINOSC;

    while ( CKSC_ICANS_ACT != RSCAN_CLK_SOURCE_MAINOSC )
    {
        NOP();
    }
    CKSC_ICANS_STPM     =  CKSC_ICANS_STPM_DEFAULT_VALUE | RSCAN_CLK_REQUEST_STOP;

    PROTCMD1          =  _WRITE_PROTECT_COMMAND;
    CKSC_ICANOSCD_CTL =  RSCANOSC_CLK_SOURCE_DISABLE;
    CKSC_ICANOSCD_CTL = ~RSCANOSC_CLK_SOURCE_DISABLE;
    CKSC_ICANOSCD_CTL =  RSCANOSC_CLK_SOURCE_DISABLE;

    while ( CKSC_ICANOSCD_ACT != RSCANOSC_CLK_SOURCE_DISABLE )
    {
        NOP();
    }
}

/*-------------------------------------------------------------------------------------------------
    CGC_SetCSIClock
-------------------------------------------------------------------------------------------------*/
static void CGC_SetCSIClock ( void )
{
    /* CSI clock domain setting */
    PROTCMD1       =  _WRITE_PROTECT_COMMAND;
    CKSC_ICSIS_CTL =  CSI_CLK_SOURCE_MAINOSC;
    CKSC_ICSIS_CTL = ~CSI_CLK_SOURCE_MAINOSC;
    CKSC_ICSIS_CTL =  CSI_CLK_SOURCE_MAINOSC;

    while ( CKSC_ICSIS_ACT != CSI_CLK_SOURCE_MAINOSC )
    {
        NOP();
    }
}

/*-------------------------------------------------------------------------------------------------
    CGC_SetIICClock
-------------------------------------------------------------------------------------------------*/
static void CGC_SetIICClock ( void )
{
    /* IIC clock domain setting */
    PROTCMD1       =  _WRITE_PROTECT_COMMAND;
    CKSC_IIICS_CTL =  IIC_CLK_SOURCE_PPLLCLK2;
    CKSC_IIICS_CTL = ~IIC_CLK_SOURCE_PPLLCLK2;
    CKSC_IIICS_CTL =  IIC_CLK_SOURCE_PPLLCLK2;

    CGC_WaitUntilMasked ( &CKSC_IIICS_ACT,
                          CGC_CLK_SOURCE_MASK,
                          CKSC_IIICS_CTL & CGC_CLK_SOURCE_MASK );
}

/*-------------------------------------------------------------------------------------------------
    CGC_Constructor
-------------------------------------------------------------------------------------------------*/
void CGC_Constructor ( void )
{
    CGC_SetMainOSC          ( );
    CGC_SetPLL1             ( );
    CGC_SetPPLLCLK          ( );
    CGC_SetCPUClock         ( );
    CGC_SetPeripheralClock  ( );
    CGC_SetIICClock         ( );
}
