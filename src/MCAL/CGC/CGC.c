/*-------------------------------------------------------------------------------------------------
    Layer       : MCAL
    Module      : CGC
    CPU         : R7F701684 RH850F1KMS-1
    Description : Clock Generate Controller
-------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------
    pragma
-------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------
    include
-------------------------------------------------------------------------------------------------*/
#include "CGC.h"

uint32_t g_cg_sync_read;

/*-------------------------------------------------------------------------------------------------
    defiane
-------------------------------------------------------------------------------------------------*/
#define MOSCDISTRG                  0x00000002UL
#define MOSCENTRG                   0x00000001UL

#define MAINOSC_24MGAIN             0x00000000UL
#define MAINOSC_20MGAIN             0x00000001UL
#define MAINOSC_16MGAIN             0x00000002UL
#define MAINOSC_8MGAIN              0x00000003UL

#define MAINOSC_OSC                 0x0000000UL
#define MAINOSC_EXCLK               0x00000001UL

#define MOSCCLKACT                  0x00000004UL

#define MAINOSC_STOP                0x00000002UL
#define MAINOSC_CONTINUE            0x00000003UL

#define CGC_WAIT_LOOP_TIMEOUT       1000000UL
#define CGC_CLK_SOURCE_MASK         0x00000007UL

/*-------------------------------------------------------------------------------------------------
    signature
-------------------------------------------------------------------------------------------------*/
static void MainOSC_WaitOperation   ( void );
static void MainOSC_Disable         ( void );
static void MainOSC_Enable          ( void );
static void MainOSC_SetGain         ( uint32_t gain );
static void MainOSC_SetMode         ( uint32_t mode );
static void MainOSC_Stabilizer      ( void );
static void CGC_WaitWhileMasked      ( volatile uint32_t *reg, uint32_t mask, uint32_t value );

static void CGC_WaitWhileMasked      ( volatile uint32_t *reg, uint32_t mask, uint32_t value )
{
    uint32_t timeout = CGC_WAIT_LOOP_TIMEOUT;

    while ( (((*reg) & mask) == value) && (timeout > 0U) )
    {
        timeout--;
    }
}

/*-------------------------------------------------------------------------------------------------
    HSIntOSC
-------------------------------------------------------------------------------------------------*/
void CGC_SetHSIntOSC ( void )
{
    /* HS IntOSC setting */
    CGC_REG_ROSCSTPM = _CGC_ROSCSTPM_DEFAULT_VALUE | _CGC_HSOSC_REQUEST_STOP;
}

/*-------------------------------------------------------------------------------------------------
    MainOSC
-------------------------------------------------------------------------------------------------*/
static void MainOSC_WaitOperation   ( void )
{
    uint32_t timeout = CGC_WAIT_LOOP_TIMEOUT;

    while ( (timeout > 0U)
         && ( ( ( CGC_REG_MOSCE & MOSCDISTRG ) == MOSCDISTRG )
           || ( ( CGC_REG_MOSCE & MOSCENTRG  ) == MOSCENTRG  ) ) )
    {
        timeout--;
    }
}

static void MainOSC_Disable         ( void )
{
    CGC_REG_PROTCMD0 = _WRITE_PROTECT_COMMAND;
    CGC_REG_MOSCE    =  MOSCDISTRG;
    CGC_REG_MOSCE    = ~MOSCDISTRG;
    CGC_REG_MOSCE    =  MOSCDISTRG;

    CGC_WaitWhileMasked ( &CGC_REG_MOSCE, MOSCDISTRG, MOSCDISTRG );
}

static void MainOSC_Enable          ( void )
{
    CGC_REG_PROTCMD0 = _WRITE_PROTECT_COMMAND;
    CGC_REG_MOSCE    =  MOSCENTRG;
    CGC_REG_MOSCE    = ~MOSCENTRG;
    CGC_REG_MOSCE    =  MOSCENTRG;

    CGC_WaitWhileMasked ( &CGC_REG_MOSCE, MOSCENTRG, MOSCENTRG );
}

static void MainOSC_SetGain         ( uint32_t gain )
{
    CGC_REG_PROTCMD0 = _WRITE_PROTECT_COMMAND;
    CGC_REG_MOSCC    =  gain;
    CGC_REG_MOSCC    = ~gain;
    CGC_REG_MOSCC    =  gain;
}

static void MainOSC_SetMode         ( uint32_t mode )
{
    CGC_REG_PROTCMD0 = _WRITE_PROTECT_COMMAND;
    CGC_REG_MOSCM    =  mode;
    CGC_REG_MOSCM    = ~mode;
    CGC_REG_MOSCM    =  mode;
}

static void MainOSC_Stabilizer      ( void )
{
    CGC_REG_PROTCMD0 = _WRITE_PROTECT_COMMAND;
    CGC_REG_MOSCST   =  0x44C0;
    CGC_REG_MOSCST   = ~0x44C0;
    CGC_REG_MOSCST   =  0x44C0;

    MainOSC_WaitOperation   ( );
}

/*-------------------------------------------------------------------------------------------------
    CGC_SetMainOSC
-------------------------------------------------------------------------------------------------*/
void CGC_SetMainOSC ( void )
{
    CGC_REG_MOSCSTPM = MAINOSC_STOP;
    if ( ( CGC_REG_MOSCS & MOSCCLKACT ) == MOSCCLKACT )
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
    CGC_REG_PROTCMD1            = _WRITE_PROTECT_COMMAND;
    CGC_REG_CKSC_PPLLCLKS_CTL   = _CGC_PPLLCLK_SOURCE_MAINOSC;
    CGC_REG_CKSC_PPLLCLKS_CTL   = (uint32_t) ~_CGC_PPLLCLK_SOURCE_MAINOSC;
    CGC_REG_CKSC_PPLLCLKS_CTL   = _CGC_PPLLCLK_SOURCE_MAINOSC;

    while ((CGC_REG_CKSC_PPLLCLKS_ACT & _CGC_PPLLCLK_SOURCE_ACTIVE) != _CGC_PPLLCLK_SOURCE_MAINOSC)
    {
        NOP();
    }
}

/*-------------------------------------------------------------------------------------------------
    CGC_SetCPUClock
-------------------------------------------------------------------------------------------------*/
static void CGC_SetCPUClock ( void )
{
    uint32_t timeout;

    /* CPU clock setting */
    CGC_REG_PROTCMD1           = _WRITE_PROTECT_COMMAND;
    CGC_REG_CKSC_CPUCLKS_CTL   = _CGC_CPU_CLK_SOURCE_MAINOSC;
    CGC_REG_CKSC_CPUCLKS_CTL   = (uint32_t) ~_CGC_CPU_CLK_SOURCE_MAINOSC;
    CGC_REG_CKSC_CPUCLKS_CTL   = _CGC_CPU_CLK_SOURCE_MAINOSC;
    timeout = CGC_WAIT_LOOP_TIMEOUT;
    while ((CGC_REG_CKSC_CPUCLKS_ACT != _CGC_CPU_CLK_SOURCE_MAINOSC) && (timeout > 0U))
    {
        timeout--;
        NOP();
    }

    CGC_REG_PROTCMD1           = _WRITE_PROTECT_COMMAND;
    CGC_REG_CKSC_CPUCLKD_CTL   = _CGC_CPU_CLK_DIVIDER_1;
    CGC_REG_CKSC_CPUCLKD_CTL   = (uint32_t) ~(_CGC_CPU_CLK_DIVIDER_1);
    CGC_REG_CKSC_CPUCLKD_CTL   = _CGC_CPU_CLK_DIVIDER_1;
    timeout = CGC_WAIT_LOOP_TIMEOUT;
    while ((CGC_REG_CKSC_CPUCLKD_ACT != (_CGC_CPU_CLK_DIVIDER_1)) && (timeout > 0U))
    {
        timeout--;
        NOP();
    }
}

/*-------------------------------------------------------------------------------------------------
    CGC_SetWDTA0Clock
-------------------------------------------------------------------------------------------------*/
static void CGC_SetWDTA0Clock ( void )
{
    /* WDTA0 clock domain setting */
    CGC_REG_PROTCMD0          = _WRITE_PROTECT_COMMAND;
    CGC_REG_CKSC_AWDTAD_CTL   = _CGC_WDTA_CLK_SOURCE_LSOSC_128;
    CGC_REG_CKSC_AWDTAD_CTL   = (uint32_t) ~_CGC_WDTA_CLK_SOURCE_LSOSC_128;
    CGC_REG_CKSC_AWDTAD_CTL   = _CGC_WDTA_CLK_SOURCE_LSOSC_128;
    while (CGC_REG_CKSC_AWDTAD_ACT != _CGC_WDTA_CLK_SOURCE_LSOSC_128)
    {
        NOP();
    }
    CGC_REG_CKSC_AWDTAD_STPM = _CGC_CKSC_AWDTAD_STPM_DEFAULT_VALUE | _CGC_WDTA_CLK_REQUEST_STOP;
}


/*-------------------------------------------------------------------------------------------------
    CGC_SetTAUJ0Clock
-------------------------------------------------------------------------------------------------*/
static void CGC_SetTAUJ0Clock ( void )
{
    /* TAUJ0 clock domain setting */
    CGC_REG_PROTCMD0          = _WRITE_PROTECT_COMMAND;
    CGC_REG_CKSC_ATAUJS_CTL   = _CGC_TAUJ_CLK_SOURCE_MAINOSC;
    CGC_REG_CKSC_ATAUJS_CTL   = (uint32_t) ~_CGC_TAUJ_CLK_SOURCE_MAINOSC;
    CGC_REG_CKSC_ATAUJS_CTL   = _CGC_TAUJ_CLK_SOURCE_MAINOSC;
    while (CGC_REG_CKSC_ATAUJS_ACT != _CGC_TAUJ_CLK_SOURCE_MAINOSC)
    {
        NOP();
    }
    CGC_REG_PROTCMD0          = _WRITE_PROTECT_COMMAND;
    CGC_REG_CKSC_ATAUJD_CTL   = _CGC_TAUJ_CLK_DIVIDER_1;
    CGC_REG_CKSC_ATAUJD_CTL   = (uint32_t) ~_CGC_TAUJ_CLK_DIVIDER_1;
    CGC_REG_CKSC_ATAUJD_CTL   = _CGC_TAUJ_CLK_DIVIDER_1;
    while (CGC_REG_CKSC_ATAUJD_ACT != _CGC_TAUJ_CLK_DIVIDER_1)
    {
        NOP();
    }
    CGC_REG_CKSC_ATAUJD_STPM = _CGC_CKSC_ATAUJD_STPM_DEFAULT_VALUE | _CGC_TAUJ_CLK_REQUEST_STOP;
}

/*-------------------------------------------------------------------------------------------------
    CGC_SetRTCA0Clock
-------------------------------------------------------------------------------------------------*/
static void CGC_SetRTCA0Clock ( void )
{
    /* RTCA0 clock domain setting */
    CGC_REG_PROTCMD0         = _WRITE_PROTECT_COMMAND;
    CGC_REG_CKSC_ARTCAS_CTL  = _CGC_RTCA_CLK_SOURCE_MAINOSC;
    CGC_REG_CKSC_ARTCAS_CTL  = (uint32_t) ~_CGC_RTCA_CLK_SOURCE_MAINOSC;
    CGC_REG_CKSC_ARTCAS_CTL  = _CGC_RTCA_CLK_SOURCE_MAINOSC;
    while (CGC_REG_CKSC_ARTCAS_ACT != _CGC_RTCA_CLK_SOURCE_MAINOSC)
    {
        NOP();
    }
    CGC_REG_PROTCMD0         = _WRITE_PROTECT_COMMAND;
    CGC_REG_CKSC_ARTCAD_CTL  = _CGC_RTCA_CLK_DIVIDER_DISABLE;
    CGC_REG_CKSC_ARTCAD_CTL  = (uint32_t) ~_CGC_RTCA_CLK_DIVIDER_DISABLE;
    CGC_REG_CKSC_ARTCAD_CTL  = _CGC_RTCA_CLK_DIVIDER_DISABLE;
    while (CGC_REG_CKSC_ARTCAD_ACT != _CGC_RTCA_CLK_DIVIDER_DISABLE)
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
    CGC_REG_PROTCMD0         = _WRITE_PROTECT_COMMAND;
    CGC_REG_CKSC_AADCAS_CTL  = _CGC_ADCA0_CLK_SOURCE_MAINOSC;
    CGC_REG_CKSC_AADCAS_CTL  = (uint32_t) ~_CGC_ADCA0_CLK_SOURCE_MAINOSC;
    CGC_REG_CKSC_AADCAS_CTL  = _CGC_ADCA0_CLK_SOURCE_MAINOSC;
    while (CGC_REG_CKSC_AADCAS_ACT != _CGC_ADCA0_CLK_SOURCE_MAINOSC)
    {
        NOP();
    }
    CGC_REG_PROTCMD0         = _WRITE_PROTECT_COMMAND;
    CGC_REG_CKSC_AADCAD_CTL  = _CGC_ADCA0_CLK_DIVIDER_1;
    CGC_REG_CKSC_AADCAD_CTL  = (uint32_t) ~_CGC_ADCA0_CLK_DIVIDER_1;
    CGC_REG_CKSC_AADCAD_CTL  = _CGC_ADCA0_CLK_DIVIDER_1;
    while (CGC_REG_CKSC_AADCAD_ACT != _CGC_ADCA0_CLK_DIVIDER_1)
    {
        NOP();
    }
    CGC_REG_CKSC_AADCAD_STPM = _CGC_CKSC_AADCAD_STPM_DEFAULT_VALUE | _CGC_ADCA0_CLK_REQUEST_STOP;
}

/*-------------------------------------------------------------------------------------------------
    CGC_SetRLINClock
-------------------------------------------------------------------------------------------------*/
static void CGC_SetRLINClock ( void )
{
    /* RLIN clock domain setting */
    CGC_REG_PROTCMD1        = _WRITE_PROTECT_COMMAND;
    CGC_REG_CKSC_ILINS_CTL  = _CGC_RLIN_CLK_SOURCE_MAINOSC;
    CGC_REG_CKSC_ILINS_CTL  = (uint32_t) ~_CGC_RLIN_CLK_SOURCE_MAINOSC;
    CGC_REG_CKSC_ILINS_CTL  = _CGC_RLIN_CLK_SOURCE_MAINOSC;
    while (CGC_REG_CKSC_ILINS_ACT != _CGC_RLIN_CLK_SOURCE_MAINOSC)
    {
        NOP();
    }
    CGC_REG_PROTCMD1        = _WRITE_PROTECT_COMMAND;
    CGC_REG_CKSC_ILIND_CTL  = _CGC_RLIN_CLK_DIVIDER_1;
    CGC_REG_CKSC_ILIND_CTL  = (uint32_t) ~_CGC_RLIN_CLK_DIVIDER_1;
    CGC_REG_CKSC_ILIND_CTL  = _CGC_RLIN_CLK_DIVIDER_1;
    while (CGC_REG_CKSC_ILIND_ACT != _CGC_RLIN_CLK_DIVIDER_1)
    {
        NOP();
    }
    CGC_REG_CKSC_ILIND_STPM = _CGC_CKSC_ILIND_STPM_DEFAULT_VALUE | _CGC_RLIN_CLK_REQUEST_STOP;
}

/*-------------------------------------------------------------------------------------------------
    CGC_SetPeripheralClock
-------------------------------------------------------------------------------------------------*/
static void CGC_SetPeripheralClock ( void )
{
    uint32_t timeout;
    uint32_t expectedPeri2Source;

    /* Peripheral clock domain setting */
    CGC_REG_PROTCMD1           = _WRITE_PROTECT_COMMAND;
    CGC_REG_CKSC_IPERI1S_CTL   = _CGC_PERI1_CLK_SOURCE_PPLLCLK;
    CGC_REG_CKSC_IPERI1S_CTL   = (uint32_t) ~_CGC_PERI1_CLK_SOURCE_PPLLCLK;
    CGC_REG_CKSC_IPERI1S_CTL   = _CGC_PERI1_CLK_SOURCE_PPLLCLK;
    timeout = CGC_WAIT_LOOP_TIMEOUT;
    while ((CGC_REG_CKSC_IPERI1S_ACT != _CGC_PERI1_CLK_SOURCE_PPLLCLK) && (timeout > 0U))
    {
        timeout--;
        NOP();
    }

    CGC_REG_PROTCMD1           = _WRITE_PROTECT_COMMAND;
    CGC_REG_CKSC_IPERI2S_CTL   = _CGC_PERI2_CLK_SOURCE_PPLLCLK;
    CGC_REG_CKSC_IPERI2S_CTL   = (uint32_t) ~_CGC_PERI2_CLK_SOURCE_PPLLCLK;
    CGC_REG_CKSC_IPERI2S_CTL   = _CGC_PERI2_CLK_SOURCE_PPLLCLK;
    expectedPeri2Source = ( CGC_REG_CKSC_IPERI2S_CTL & CGC_CLK_SOURCE_MASK );
    timeout = CGC_WAIT_LOOP_TIMEOUT;
    while ( ( ( CGC_REG_CKSC_IPERI2S_ACT & CGC_CLK_SOURCE_MASK ) != expectedPeri2Source )
         && ( timeout > 0U ) )
    {
        timeout--;
        NOP();
    }
}

/*-------------------------------------------------------------------------------------------------
    CGC_SetRSCANClock
-------------------------------------------------------------------------------------------------*/
static void CGC_SetRSCANClock ( void )
{
    /* RS-CANn clock domains setting */
    CGC_REG_PROTCMD1         = _WRITE_PROTECT_COMMAND;
    CGC_REG_CKSC_ICANS_CTL   = _CGC_RSCAN_CLK_SOURCE_MAINOSC;
    CGC_REG_CKSC_ICANS_CTL   = (uint32_t) ~_CGC_RSCAN_CLK_SOURCE_MAINOSC;
    CGC_REG_CKSC_ICANS_CTL   = _CGC_RSCAN_CLK_SOURCE_MAINOSC;
    while (CGC_REG_CKSC_ICANS_ACT != _CGC_RSCAN_CLK_SOURCE_MAINOSC)
    {
        NOP();
    }
    CGC_REG_CKSC_ICANS_STPM  = _CGC_CKSC_ICANS_STPM_DEFAULT_VALUE | _CGC_RSCAN_CLK_REQUEST_STOP;
    CGC_REG_PROTCMD1         = _WRITE_PROTECT_COMMAND;
    CGC_REG_CKSC_ICANOSCD_CTL = _CGC_RSCANOSC_CLK_SOURCE_DISABLE;
    CGC_REG_CKSC_ICANOSCD_CTL = (uint32_t) ~_CGC_RSCANOSC_CLK_SOURCE_DISABLE;
    CGC_REG_CKSC_ICANOSCD_CTL = _CGC_RSCANOSC_CLK_SOURCE_DISABLE;
    while (CGC_REG_CKSC_ICANOSCD_ACT != _CGC_RSCANOSC_CLK_SOURCE_DISABLE)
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
    CGC_REG_PROTCMD1         = _WRITE_PROTECT_COMMAND;
    CGC_REG_CKSC_ICSIS_CTL   = _CGC_CSI_CLK_SOURCE_MAINOSC;
    CGC_REG_CKSC_ICSIS_CTL   = (uint32_t) ~_CGC_CSI_CLK_SOURCE_MAINOSC;
    CGC_REG_CKSC_ICSIS_CTL   = _CGC_CSI_CLK_SOURCE_MAINOSC;
    while (CGC_REG_CKSC_ICSIS_ACT != _CGC_CSI_CLK_SOURCE_MAINOSC)
    {
        NOP();
    }
}

/*-------------------------------------------------------------------------------------------------
    CGC_SetIICClock
    RIICn PCLK 注1 CKSCLK_IIIC 通信クロック
    レジスタアクセスクロックCPUCLK_L, CKSCLK_IIIC バスクロック
    注1. PCLK は、SCL クロック（ハイレベル幅）の1/2 未満に設定してください。
-------------------------------------------------------------------------------------------------*/
static void CGC_SetIICClock ( void )
{
    uint32_t timeout;
    uint32_t expectedIicSource;

    /* IIC clock domain setting */
    CGC_REG_PROTCMD1        = _WRITE_PROTECT_COMMAND;
    CGC_REG_CKSC_IIICS_CTL  = _CGC_IIC_CLK_SOURCE_PPLLCLK;
    CGC_REG_CKSC_IIICS_CTL  = (uint32_t) ~_CGC_IIC_CLK_SOURCE_PPLLCLK;
    CGC_REG_CKSC_IIICS_CTL  = _CGC_IIC_CLK_SOURCE_PPLLCLK;
    expectedIicSource = ( CGC_REG_CKSC_IIICS_CTL & CGC_CLK_SOURCE_MASK );
    timeout = CGC_WAIT_LOOP_TIMEOUT;
    while ( ( ( CGC_REG_CKSC_IIICS_ACT & CGC_CLK_SOURCE_MASK ) != expectedIicSource )
         && ( timeout > 0U ) )
    {
        timeout--;
        NOP();
    }
}

/*-------------------------------------------------------------------------------------------------
    CGC_SyncProcessing
-------------------------------------------------------------------------------------------------*/
static void CGC_SyncProcessing ( void )
{
    /* Synchronization processing */
    g_cg_sync_read = CGC_REG_CKSC_CPUCLKS_CTL;
    __syncp();
}

/*-------------------------------------------------------------------------------------------------
    CGC_Constructor
-------------------------------------------------------------------------------------------------*/
void CGC_Constructor ( void )
{
    CGC_SetMainOSC          ( );
    CGC_SetPPLLCLK          ( );
    CGC_SetCPUClock         ( );
    CGC_SetPeripheralClock  ( );
    CGC_SetIICClock         ( );
    CGC_SyncProcessing      ( );
}
