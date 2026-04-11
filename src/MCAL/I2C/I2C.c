/*-------------------------------------------------------------------------------------------------
    Layer       : MCAL
    Module      : I2C
    CPU         : R7F701684 RH850F1KMS-1
    Description : I2C Base Class
-------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------
    include
-------------------------------------------------------------------------------------------------*/
#include    "I2C.h"

/*-------------------------------------------------------------------------------------------------
    define
-------------------------------------------------------------------------------------------------*/
/*-------------------------------------------------------------------------------------------------
    Constructor
-------------------------------------------------------------------------------------------------*/
I2C_Result I2C_Constructor         ( I2C * const this )
{
    I2C_Result result;

    this->channel       = 0U;
    this->slaveAddress7 = 0x50U;
    this->clockHz       = I2C_DEFAULT_CLOCK_HZ;
    this->timeoutLoop   = I2C_DEFAULT_TIMEOUT_LOOP;
    this->opened        = 0U;

    if ( ( this->ops != NULL ) && ( this->ops->Open != NULL ) )
    {
        result = this->ops->Open( this );

        if ( result != I2C_RESULT_OK )
        {
            return result;
        }

        this->opened = 1U;
    }

    return I2C_RESULT_OK;
}

/*-------------------------------------------------------------------------------------------------
    Destructor
-------------------------------------------------------------------------------------------------*/
I2C_Result I2C_Destructor          ( I2C * const this )
{
    I2C_Result result;

    result = I2C_RESULT_OK;

    if ( ( this->opened != 0U ) && ( this->ops != NULL ) && ( this->ops->Close != NULL ) )
    {
        result = this->ops->Close( this );
    }

    this->opened = 0U;

    return result;
}

/*-------------------------------------------------------------------------------------------------
    SetOps
-------------------------------------------------------------------------------------------------*/
void       I2C_SetOps              ( I2C * const this , const I2C_Ops *ops , void *context )
{
    this->ops     = ops;
    this->context = context;
}

/*-------------------------------------------------------------------------------------------------
    SetAddress7
-------------------------------------------------------------------------------------------------*/
void       I2C_SetAddress7         ( I2C * const this , uint8_t address7 )
{
    this->slaveAddress7 = ( uint8_t )( address7 & 0x7FU );
}

/*-------------------------------------------------------------------------------------------------
    SetClock
-------------------------------------------------------------------------------------------------*/
I2C_Result I2C_SetClock            ( I2C * const this , uint32_t clockHz )
{
    this->clockHz = clockHz;

    if ( ( this->ops != NULL ) && ( this->ops->SetClock != NULL ) )
    {
        return this->ops->SetClock( this , clockHz );
    }

    return I2C_RESULT_OK;
}

/*-------------------------------------------------------------------------------------------------
    SetTimeoutLoop
-------------------------------------------------------------------------------------------------*/
void       I2C_SetTimeoutLoop      ( I2C * const this , uint32_t timeoutLoop )
{
    this->timeoutLoop = timeoutLoop;
}

/*-------------------------------------------------------------------------------------------------
    Write
-------------------------------------------------------------------------------------------------*/
I2C_Result I2C_Write               ( I2C * const this , const uint8_t *txData , uint16_t txSize , uint8_t issueStop )
{
    ( void )issueStop;

    if ( this->opened == 0U )
    {
        return I2C_RESULT_NOT_READY;
    }

    if ( ( this->ops == NULL ) || ( this->ops->Write == NULL ) )
    {
        return I2C_RESULT_UNSUPPORTED;
    }

    return this->ops->Write( this , txData , txSize , issueStop );
}

/*-------------------------------------------------------------------------------------------------
    Read
-------------------------------------------------------------------------------------------------*/
I2C_Result I2C_Read                ( I2C * const this , uint8_t *rxData , uint16_t rxSize , uint8_t issueStop )
{
    ( void )issueStop;

    if ( this->opened == 0U )
    {
        return I2C_RESULT_NOT_READY;
    }

    if ( ( this->ops == NULL ) || ( this->ops->Read == NULL ) )
    {
        return I2C_RESULT_UNSUPPORTED;
    }

    return this->ops->Read( this , rxData , rxSize , issueStop );
}

/*-------------------------------------------------------------------------------------------------
    WriteRead
-------------------------------------------------------------------------------------------------*/
I2C_Result I2C_WriteRead           ( I2C * const this ,
                                     const uint8_t *txData , uint16_t txSize ,
                                     uint8_t *rxData , uint16_t rxSize )
{
    if ( this->opened == 0U )
    {
        return I2C_RESULT_NOT_READY;
    }

    if ( ( this->ops == NULL ) || ( this->ops->WriteRead == NULL ) )
    {
        return I2C_RESULT_UNSUPPORTED;
    }

    return this->ops->WriteRead( this , txData , txSize , rxData , rxSize );
}



/*-------------------------------------------------------------------------------------------------
    include
-------------------------------------------------------------------------------------------------*/
#include    "I2C.h"

/*-------------------------------------------------------------------------------------------------
    define
-------------------------------------------------------------------------------------------------*/
#define RIIC_CHANNEL_MAX 2U
#define RIIC_SW_DEFAULT_DELAY_LOOP 32U
#define RIIC_PORT_FUNCTION_2ND 3U

#define RIIC_REG_CR1_OFFSET   0x0000UL
#define RIIC_REG_CR2_OFFSET   0x0004UL
#define RIIC_REG_MR1_OFFSET   0x0008UL
#define RIIC_REG_MR2_OFFSET   0x000CUL
#define RIIC_REG_MR3_OFFSET   0x0010UL
#define RIIC_REG_FER_OFFSET   0x0014UL
#define RIIC_REG_SER_OFFSET   0x0018UL
#define RIIC_REG_IER_OFFSET   0x001CUL
#define RIIC_REG_SR2_OFFSET   0x0024UL
#define RIIC_REG_BRL_OFFSET   0x0034UL
#define RIIC_REG_BRH_OFFSET   0x0038UL
#define RIIC_REG_DRT_OFFSET   0x003CUL
#define RIIC_REG_DRR_OFFSET   0x0040UL

#define RIIC_CR1_ICE          0x80U
#define RIIC_CR1_IICRST       0x40U

#define RIIC_CR2_BBSY         0x80U
#define RIIC_CR2_MST          0x40U
#define RIIC_CR2_TRS          0x20U
#define RIIC_CR2_SP           0x08U
#define RIIC_CR2_RS           0x04U
#define RIIC_CR2_ST           0x02U

#define RIIC_MR1_CKS_MASK     0x70U
#define RIIC_MR1_DEFAULT      0x08U
#define RIIC_MR2_DEFAULT      0x06U
#define RIIC_MR3_DEFAULT      0x00U
#define RIIC_MR3_ACKWP        0x10U
#define RIIC_MR3_ACKBT        0x08U

#define RIIC_FER_DEFAULT      0x72U

#define RIIC_SR2_TDRE         0x80U
#define RIIC_SR2_TEND         0x40U
#define RIIC_SR2_RDRF         0x20U
#define RIIC_SR2_NACKF        0x10U
#define RIIC_SR2_STOP         0x08U
#define RIIC_SR2_START        0x04U
#define RIIC_SR2_AL           0x02U
#define RIIC_SR2_TMOF         0x01U

#define RIIC_SR2_ERROR_MASK   ( RIIC_SR2_NACKF | RIIC_SR2_AL | RIIC_SR2_TMOF )
#define RIIC_SR2_CLEAR_MASK   ( RIIC_SR2_NACKF | RIIC_SR2_STOP | RIIC_SR2_START | RIIC_SR2_AL | RIIC_SR2_TMOF )

/*-------------------------------------------------------------------------------------------------
    local
-------------------------------------------------------------------------------------------------*/
static const uintptr_t s_riicBaseAddr[ RIIC_CHANNEL_MAX ] =
{
    ( uintptr_t )RIIC0_BASE_ADDR,
    ( uintptr_t )RIIC1_BASE_ADDR
};

static const uint16_t s_riicTiChannel[ RIIC_CHANNEL_MAX ] =
{
    76U,
    240U
};

static const uint16_t s_riicEeChannel[ RIIC_CHANNEL_MAX ] =
{
    77U,
    241U
};

static const uint16_t s_riicRiChannel[ RIIC_CHANNEL_MAX ] =
{
    78U,
    242U
};

static const uint16_t s_riicTeiChannel[ RIIC_CHANNEL_MAX ] =
{
    79U,
    243U
};

/*-------------------------------------------------------------------------------------------------
    signature
-------------------------------------------------------------------------------------------------*/
static I2C_Result I2C_RIIC_Open      ( I2C * const this );
static I2C_Result I2C_RIIC_Close     ( I2C * const this );
static I2C_Result I2C_RIIC_SetClock  ( I2C * const this , uint32_t clockHz );
static I2C_Result I2C_RIIC_Write     ( I2C * const this , const uint8_t *txData , uint16_t txSize , uint8_t issueStop );
static I2C_Result I2C_RIIC_Read      ( I2C * const this , uint8_t *rxData , uint16_t rxSize , uint8_t issueStop );
static I2C_Result I2C_RIIC_WriteRead ( I2C * const this , const uint8_t *txData , uint16_t txSize , uint8_t *rxData , uint16_t rxSize );

static void       I2C_RIIC_Delay       ( I2C_RIIC * const riic );
static void       I2C_RIIC_SCL_Low     ( I2C_RIIC * const riic );
static void       I2C_RIIC_SCL_Release ( I2C_RIIC * const riic );
static void       I2C_RIIC_SDA_Low     ( I2C_RIIC * const riic );
static void       I2C_RIIC_SDA_Release ( I2C_RIIC * const riic );
static uint8_t    I2C_RIIC_SDA_Read    ( I2C_RIIC * const riic );
static void       I2C_RIIC_Start       ( I2C_RIIC * const riic );
static void       I2C_RIIC_Stop        ( I2C_RIIC * const riic );
static uint8_t    I2C_RIIC_WriteByte   ( I2C_RIIC * const riic , uint8_t value );
static uint8_t    I2C_RIIC_ReadByte    ( I2C_RIIC * const riic , uint8_t ack );

static volatile uint8_t *I2C_RIIC_Reg8 ( I2C_RIIC * const riic , uint32_t offset );
static uint8_t    I2C_RIIC_Read8        ( I2C_RIIC * const riic , uint32_t offset );
static void       I2C_RIIC_Write8       ( I2C_RIIC * const riic , uint32_t offset , uint8_t value );
static void       I2C_RIIC_ClearStatus  ( I2C_RIIC * const riic );
static I2C_Result I2C_RIIC_WaitSet      ( I2C_RIIC * const riic , uint8_t mask , uint32_t timeoutLoop );
static I2C_Result I2C_RIIC_WaitClear    ( I2C_RIIC * const riic , uint8_t mask , uint32_t timeoutLoop );
static I2C_Result I2C_RIIC_WaitTxReady  ( I2C_RIIC * const riic , uint32_t timeoutLoop );
static I2C_Result I2C_RIIC_WaitRxReady  ( I2C_RIIC * const riic , uint32_t timeoutLoop );
static I2C_Result I2C_RIIC_WaitTxEnd    ( I2C_RIIC * const riic , uint32_t timeoutLoop );
static I2C_Result I2C_RIIC_IssueStart   ( I2C_RIIC * const riic , uint8_t restart , uint32_t timeoutLoop );
static I2C_Result I2C_RIIC_IssueStop    ( I2C_RIIC * const riic , uint32_t timeoutLoop );

static const I2C_Ops s_riicOps =
{
    I2C_RIIC_Open,
    I2C_RIIC_Close,
    I2C_RIIC_SetClock,
    I2C_RIIC_Write,
    I2C_RIIC_Read,
    I2C_RIIC_WriteRead
};

volatile uint8_t g_riic_diag_last_sr2;
volatile uint8_t g_riic_diag_last_cr2;
volatile uint8_t g_riic_diag_last_stage;
volatile uint8_t g_riic_diag_last_result;

/*-------------------------------------------------------------------------------------------------
    InitConfig
-------------------------------------------------------------------------------------------------*/
void I2C_RIIC_InitConfig             ( I2C_RIIC * const this , uint8_t channel )
{
    if ( channel >= RIIC_CHANNEL_MAX )
    {
        channel = 0U;
    }

    this->channel    = channel;
    this->baseAddress = s_riicBaseAddr[ channel ];
    this->irqTi      = s_riicTiChannel [ channel ];
    this->irqEe      = s_riicEeChannel [ channel ];
    this->irqRi      = s_riicRiChannel [ channel ];
    this->irqTei     = s_riicTeiChannel[ channel ];
    this->delayLoop  = RIIC_SW_DEFAULT_DELAY_LOOP;
    this->useSoftwareFallback = ( uint8_t )I2C_RIIC_USE_SW_FALLBACK;

    if ( channel == 0U )
    {
        PORT_Constructor( &this->scl , I2C_RIIC0_SCL_PORT , I2C_RIIC0_SCL_PIN );
        PORT_Constructor( &this->sda , I2C_RIIC0_SDA_PORT , I2C_RIIC0_SDA_PIN );
    }
    else
    {
        PORT_Constructor( &this->scl , I2C_RIIC1_SCL_PORT , I2C_RIIC1_SCL_PIN );
        PORT_Constructor( &this->sda , I2C_RIIC1_SDA_PORT , I2C_RIIC1_SDA_PIN );
    }

    this->opened     = 0U;
}

/*-------------------------------------------------------------------------------------------------
    Attach
-------------------------------------------------------------------------------------------------*/
void I2C_RIIC_Attach                 ( I2C * const i2c , I2C_RIIC * const riic )
{
    i2c->channel = riic->channel;
    I2C_SetOps( i2c , &s_riicOps , riic );
}

/*-------------------------------------------------------------------------------------------------
    Open
-------------------------------------------------------------------------------------------------*/
static I2C_Result I2C_RIIC_Open      ( I2C * const this )
{
    I2C_RIIC *riic;

    if ( this == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    riic = ( I2C_RIIC * )this->context;

    if ( riic == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    if ( ( riic->baseAddress == 0UL ) && ( riic->useSoftwareFallback == 0U ) )
    {
        return I2C_RESULT_NOT_READY;
    }

    if ( riic->useSoftwareFallback != 0U )
    {
        PORT_SetMode      ( &riic->scl , PORT_MODE_GPIO );
        PORT_SetMode      ( &riic->sda , PORT_MODE_GPIO );
        PORT_SetPullup    ( &riic->scl , 1U );
        PORT_SetPullup    ( &riic->sda , 1U );
        I2C_RIIC_SCL_Release ( riic );
        I2C_RIIC_SDA_Release ( riic );
    }
    else
    {
        PORT_SetMode            ( &riic->scl , PORT_MODE_GPIO );
        PORT_SetMode            ( &riic->sda , PORT_MODE_GPIO );
        PORT_SetFunction        ( &riic->scl , RIIC_PORT_FUNCTION_2ND );
        PORT_SetFunction        ( &riic->sda , RIIC_PORT_FUNCTION_2ND );
        PORT_SetDirection       ( &riic->scl , PORT_DIR_OUTPUT );
        PORT_SetDirection       ( &riic->sda , PORT_DIR_OUTPUT );
        PORT_SetPullup          ( &riic->scl , 1U );
        PORT_SetPullup          ( &riic->sda , 1U );
        PORT_SetInputBuffer     ( &riic->scl , 1U );
        PORT_SetInputBuffer     ( &riic->sda , 1U );
        PORT_SetOpenDrain       ( &riic->scl , 1U );
        PORT_SetOpenDrain       ( &riic->sda , 1U );
        PORT_SetBidirection     ( &riic->scl , 1U );
        PORT_SetBidirection     ( &riic->sda , 1U );
        PORT_SetPeripheralInput ( &riic->scl , 0U );
        PORT_SetPeripheralInput ( &riic->sda , 0U );
        PORT_SetMode            ( &riic->scl , PORT_MODE_PERIPHERAL );
        PORT_SetMode            ( &riic->sda , PORT_MODE_PERIPHERAL );

        I2C_RIIC_Write8( riic , RIIC_REG_CR1_OFFSET , RIIC_CR1_IICRST );
        I2C_RIIC_Write8( riic , RIIC_REG_CR1_OFFSET , ( uint8_t )( RIIC_CR1_IICRST | RIIC_CR1_ICE ) );

        I2C_RIIC_Write8( riic , RIIC_REG_MR1_OFFSET , RIIC_MR1_DEFAULT );
        I2C_RIIC_Write8( riic , RIIC_REG_MR2_OFFSET , RIIC_MR2_DEFAULT );
        I2C_RIIC_Write8( riic , RIIC_REG_MR3_OFFSET , RIIC_MR3_DEFAULT );
        I2C_RIIC_Write8( riic , RIIC_REG_FER_OFFSET , RIIC_FER_DEFAULT );
        I2C_RIIC_Write8( riic , RIIC_REG_SER_OFFSET , 0x00U );
        I2C_RIIC_Write8( riic , RIIC_REG_IER_OFFSET , 0x00U );

        I2C_RIIC_ClearStatus( riic );

        I2C_RIIC_Write8( riic , RIIC_REG_CR1_OFFSET , RIIC_CR1_ICE );
    }

    riic->opened = 1U;

    return I2C_RESULT_OK;
}

/*-------------------------------------------------------------------------------------------------
    Close
-------------------------------------------------------------------------------------------------*/
static I2C_Result I2C_RIIC_Close     ( I2C * const this )
{
    I2C_RIIC *riic;

    if ( this == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    riic = ( I2C_RIIC * )this->context;

    if ( riic == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    riic->opened = 0U;

    if ( riic->useSoftwareFallback != 0U )
    {
        I2C_RIIC_SCL_Release ( riic );
        I2C_RIIC_SDA_Release ( riic );
    }
    else
    {
        I2C_RIIC_Write8( riic , RIIC_REG_CR1_OFFSET , RIIC_CR1_IICRST );
        I2C_RIIC_Write8( riic , RIIC_REG_CR1_OFFSET , 0x00U );
    }

    return I2C_RESULT_OK;
}

/*-------------------------------------------------------------------------------------------------
    SetClock
-------------------------------------------------------------------------------------------------*/
static I2C_Result I2C_RIIC_SetClock  ( I2C * const this , uint32_t clockHz )
{
    I2C_RIIC *riic;

    if ( this == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    riic = ( I2C_RIIC * )this->context;

    if ( riic == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    if ( riic->opened == 0U )
    {
        return I2C_RESULT_NOT_READY;
    }

    if ( riic->useSoftwareFallback != 0U )
    {
        uint32_t delayLoop;

        if ( clockHz == 0UL )
        {
            return I2C_RESULT_INVALID;
        }

        delayLoop = ( 1000000UL / clockHz ) + 1UL;

        if ( delayLoop > 65535UL )
        {
            delayLoop = 65535UL;
        }

        if ( delayLoop < 2UL )
        {
            delayLoop = 2UL;
        }

        riic->delayLoop = ( uint16_t )delayLoop;
    }
    else
    {
        uint8_t cks;
        uint32_t iicClock;
        uint32_t brValue;
        uint8_t mr1;

        if ( clockHz == 0UL )
        {
            return I2C_RESULT_INVALID;
        }

        cks = 0U;
        brValue = 0x1FU;

        for ( cks = 0U ; cks < 8U ; cks++ )
        {
            iicClock = I2C_RIIC_INTERNAL_CLOCK_HZ >> cks;

            if ( iicClock <= ( clockHz * 2UL ) )
            {
                brValue = 0U;
                break;
            }

            brValue = ( iicClock / ( clockHz * 2UL ) ) - 1UL;

            if ( brValue <= 0x1FUL )
            {
                break;
            }
        }

        if ( cks >= 8U )
        {
            cks = 7U;
            brValue = 0x1FUL;
        }

        mr1 = RIIC_MR1_DEFAULT;
        mr1 &= ( uint8_t )~RIIC_MR1_CKS_MASK;
        mr1 |= ( uint8_t )( cks << 4U );

        I2C_RIIC_Write8( riic , RIIC_REG_MR1_OFFSET , mr1 );
        I2C_RIIC_Write8( riic , RIIC_REG_BRL_OFFSET , ( uint8_t )brValue );
        I2C_RIIC_Write8( riic , RIIC_REG_BRH_OFFSET , ( uint8_t )brValue );
    }

    return I2C_RESULT_OK;
}

/*-------------------------------------------------------------------------------------------------
    Write
-------------------------------------------------------------------------------------------------*/
static I2C_Result I2C_RIIC_Write     ( I2C * const this , const uint8_t *txData , uint16_t txSize , uint8_t issueStop )
{
    I2C_RIIC *riic;

    uint16_t i;
    uint8_t addressByte;

    riic = ( I2C_RIIC * )this->context;

    if ( ( riic == NULL ) || ( riic->opened == 0U ) )
    {
        return I2C_RESULT_NOT_READY;
    }

    if ( riic->useSoftwareFallback == 0U )
    {
        I2C_Result result;

        result = I2C_RIIC_WaitClear( riic , RIIC_CR2_BBSY , this->timeoutLoop );

        if ( result != I2C_RESULT_OK )
        {
            return result;
        }

        I2C_RIIC_ClearStatus( riic );

        result = I2C_RIIC_IssueStart( riic , 0U , this->timeoutLoop );

        if ( result != I2C_RESULT_OK )
        {
            return result;
        }

        addressByte = ( uint8_t )( ( this->slaveAddress7 << 1U ) | 0U );
        I2C_RIIC_Write8( riic , RIIC_REG_DRT_OFFSET , addressByte );

        result = I2C_RIIC_WaitTxReady( riic , this->timeoutLoop );

        if ( result != I2C_RESULT_OK )
        {
            I2C_RIIC_IssueStop( riic , this->timeoutLoop );
            return result;
        }

        for ( i = 0U ; i < txSize ; i++ )
        {
            I2C_RIIC_Write8( riic , RIIC_REG_DRT_OFFSET , txData[ i ] );

            result = I2C_RIIC_WaitTxReady( riic , this->timeoutLoop );

            if ( result != I2C_RESULT_OK )
            {
                I2C_RIIC_IssueStop( riic , this->timeoutLoop );
                return result;
            }
        }

        result = I2C_RIIC_WaitTxEnd( riic , this->timeoutLoop );

        if ( result != I2C_RESULT_OK )
        {
            I2C_RIIC_IssueStop( riic , this->timeoutLoop );
            return result;
        }

        if ( issueStop != 0U )
        {
            result = I2C_RIIC_IssueStop( riic , this->timeoutLoop );
        }

        return result;
    }

    addressByte = ( uint8_t )( ( this->slaveAddress7 << 1U ) | 0U );

    I2C_RIIC_Start( riic );

    if ( I2C_RIIC_WriteByte( riic , addressByte ) == 0U )
    {
        I2C_RIIC_Stop( riic );
        return I2C_RESULT_NACK;
    }

    for ( i = 0U ; i < txSize ; i++ )
    {
        if ( I2C_RIIC_WriteByte( riic , txData[ i ] ) == 0U )
        {
            I2C_RIIC_Stop( riic );
            return I2C_RESULT_NACK;
        }
    }

    if ( issueStop != 0U )
    {
        I2C_RIIC_Stop( riic );
    }

    return I2C_RESULT_OK;
}

/*-------------------------------------------------------------------------------------------------
    Read
-------------------------------------------------------------------------------------------------*/
static I2C_Result I2C_RIIC_Read      ( I2C * const this , uint8_t *rxData , uint16_t rxSize , uint8_t issueStop )
{
    I2C_RIIC *riic;

    uint16_t i;
    uint8_t addressByte;

    riic = ( I2C_RIIC * )this->context;

    if ( ( riic == NULL ) || ( riic->opened == 0U ) )
    {
        return I2C_RESULT_NOT_READY;
    }

    if ( riic->useSoftwareFallback == 0U )
    {
        I2C_Result result;
        uint8_t mr3;

        result = I2C_RIIC_WaitClear( riic , RIIC_CR2_BBSY , this->timeoutLoop );

        if ( result != I2C_RESULT_OK )
        {
            return result;
        }

        I2C_RIIC_ClearStatus( riic );

        result = I2C_RIIC_IssueStart( riic , 0U , this->timeoutLoop );

        if ( result != I2C_RESULT_OK )
        {
            return result;
        }

        addressByte = ( uint8_t )( ( this->slaveAddress7 << 1U ) | 1U );
        I2C_RIIC_Write8( riic , RIIC_REG_DRT_OFFSET , addressByte );

        for ( i = 0U ; i < rxSize ; i++ )
        {
            if ( i == ( uint16_t )( rxSize - 1U ) )
            {
                mr3 = I2C_RIIC_Read8( riic , RIIC_REG_MR3_OFFSET );
                mr3 |= ( uint8_t )( RIIC_MR3_ACKWP | RIIC_MR3_ACKBT );
                I2C_RIIC_Write8( riic , RIIC_REG_MR3_OFFSET , mr3 );

                if ( issueStop != 0U )
                {
                    I2C_RIIC_IssueStop( riic , this->timeoutLoop );
                }
            }

            result = I2C_RIIC_WaitRxReady( riic , this->timeoutLoop );

            if ( result != I2C_RESULT_OK )
            {
                I2C_RIIC_IssueStop( riic , this->timeoutLoop );
                return result;
            }

            rxData[ i ] = I2C_RIIC_Read8( riic , RIIC_REG_DRR_OFFSET );
        }

        mr3 = I2C_RIIC_Read8( riic , RIIC_REG_MR3_OFFSET );
        mr3 &= ( uint8_t )~RIIC_MR3_ACKBT;
        I2C_RIIC_Write8( riic , RIIC_REG_MR3_OFFSET , mr3 );

        if ( issueStop != 0U )
        {
            result = I2C_RIIC_WaitSet( riic , RIIC_SR2_STOP , this->timeoutLoop );

            if ( result != I2C_RESULT_OK )
            {
                return result;
            }

            I2C_RIIC_ClearStatus( riic );
        }

        return I2C_RESULT_OK;
    }

    addressByte = ( uint8_t )( ( this->slaveAddress7 << 1U ) | 1U );

    I2C_RIIC_Start( riic );

    if ( I2C_RIIC_WriteByte( riic , addressByte ) == 0U )
    {
        I2C_RIIC_Stop( riic );
        return I2C_RESULT_NACK;
    }

    for ( i = 0U ; i < rxSize ; i++ )
    {
        rxData[ i ] = I2C_RIIC_ReadByte( riic , ( i < ( uint16_t )( rxSize - 1U ) ) ? 1U : 0U );
    }

    if ( issueStop != 0U )
    {
        I2C_RIIC_Stop( riic );
    }

    return I2C_RESULT_OK;
}

/*-------------------------------------------------------------------------------------------------
    WriteRead
-------------------------------------------------------------------------------------------------*/
static I2C_Result I2C_RIIC_WriteRead ( I2C * const this , const uint8_t *txData , uint16_t txSize , uint8_t *rxData , uint16_t rxSize )
{
    I2C_RIIC *riic;

    uint16_t i;
    uint8_t addressWrite;
    uint8_t addressRead;

    riic = ( I2C_RIIC * )this->context;

    if ( ( riic == NULL ) || ( riic->opened == 0U ) )
    {
        return I2C_RESULT_NOT_READY;
    }

    if ( riic->useSoftwareFallback == 0U )
    {
        I2C_Result result;
        uint8_t mr3;

        result = I2C_RIIC_WaitClear( riic , RIIC_CR2_BBSY , this->timeoutLoop );

        if ( result != I2C_RESULT_OK )
        {
            return result;
        }

        I2C_RIIC_ClearStatus( riic );

        result = I2C_RIIC_IssueStart( riic , 0U , this->timeoutLoop );

        if ( result != I2C_RESULT_OK )
        {
            return result;
        }

        addressWrite = ( uint8_t )( ( this->slaveAddress7 << 1U ) | 0U );
        addressRead  = ( uint8_t )( ( this->slaveAddress7 << 1U ) | 1U );

        I2C_RIIC_Write8( riic , RIIC_REG_DRT_OFFSET , addressWrite );

        result = I2C_RIIC_WaitTxReady( riic , this->timeoutLoop );

        if ( result != I2C_RESULT_OK )
        {
            I2C_RIIC_IssueStop( riic , this->timeoutLoop );
            return result;
        }

        for ( i = 0U ; i < txSize ; i++ )
        {
            I2C_RIIC_Write8( riic , RIIC_REG_DRT_OFFSET , txData[ i ] );

            result = I2C_RIIC_WaitTxReady( riic , this->timeoutLoop );

            if ( result != I2C_RESULT_OK )
            {
                I2C_RIIC_IssueStop( riic , this->timeoutLoop );
                return result;
            }
        }

        result = I2C_RIIC_IssueStart( riic , 1U , this->timeoutLoop );

        if ( result != I2C_RESULT_OK )
        {
            I2C_RIIC_IssueStop( riic , this->timeoutLoop );
            return result;
        }

        I2C_RIIC_Write8( riic , RIIC_REG_DRT_OFFSET , addressRead );

        for ( i = 0U ; i < rxSize ; i++ )
        {
            if ( i == ( uint16_t )( rxSize - 1U ) )
            {
                mr3 = I2C_RIIC_Read8( riic , RIIC_REG_MR3_OFFSET );
                mr3 |= ( uint8_t )( RIIC_MR3_ACKWP | RIIC_MR3_ACKBT );
                I2C_RIIC_Write8( riic , RIIC_REG_MR3_OFFSET , mr3 );
                I2C_RIIC_IssueStop( riic , this->timeoutLoop );
            }

            result = I2C_RIIC_WaitRxReady( riic , this->timeoutLoop );

            if ( result != I2C_RESULT_OK )
            {
                I2C_RIIC_IssueStop( riic , this->timeoutLoop );
                return result;
            }

            rxData[ i ] = I2C_RIIC_Read8( riic , RIIC_REG_DRR_OFFSET );
        }

        mr3 = I2C_RIIC_Read8( riic , RIIC_REG_MR3_OFFSET );
        mr3 &= ( uint8_t )~RIIC_MR3_ACKBT;
        I2C_RIIC_Write8( riic , RIIC_REG_MR3_OFFSET , mr3 );

        result = I2C_RIIC_WaitSet( riic , RIIC_SR2_STOP , this->timeoutLoop );

        if ( result != I2C_RESULT_OK )
        {
            return result;
        }

        I2C_RIIC_ClearStatus( riic );

        return I2C_RESULT_OK;
    }

    addressWrite = ( uint8_t )( ( this->slaveAddress7 << 1U ) | 0U );
    addressRead  = ( uint8_t )( ( this->slaveAddress7 << 1U ) | 1U );

    I2C_RIIC_Start( riic );

    if ( I2C_RIIC_WriteByte( riic , addressWrite ) == 0U )
    {
        I2C_RIIC_Stop( riic );
        return I2C_RESULT_NACK;
    }

    for ( i = 0U ; i < txSize ; i++ )
    {
        if ( I2C_RIIC_WriteByte( riic , txData[ i ] ) == 0U )
        {
            I2C_RIIC_Stop( riic );
            return I2C_RESULT_NACK;
        }
    }

    I2C_RIIC_Start( riic );

    if ( I2C_RIIC_WriteByte( riic , addressRead ) == 0U )
    {
        I2C_RIIC_Stop( riic );
        return I2C_RESULT_NACK;
    }

    for ( i = 0U ; i < rxSize ; i++ )
    {
        rxData[ i ] = I2C_RIIC_ReadByte( riic , ( i < ( uint16_t )( rxSize - 1U ) ) ? 1U : 0U );
    }

    I2C_RIIC_Stop( riic );

    return I2C_RESULT_OK;
}

/*-------------------------------------------------------------------------------------------------
    Hardware Access
-------------------------------------------------------------------------------------------------*/
static volatile uint8_t *I2C_RIIC_Reg8 ( I2C_RIIC * const riic , uint32_t offset )
{
    return ( volatile uint8_t * )( riic->baseAddress + ( uintptr_t )offset );
}

static uint8_t I2C_RIIC_Read8         ( I2C_RIIC * const riic , uint32_t offset )
{
    return *I2C_RIIC_Reg8( riic , offset );
}

static void I2C_RIIC_Write8           ( I2C_RIIC * const riic , uint32_t offset , uint8_t value )
{
    *I2C_RIIC_Reg8( riic , offset ) = value;
}

static void I2C_RIIC_ClearStatus      ( I2C_RIIC * const riic )
{
    uint8_t sr2;

    sr2 = I2C_RIIC_Read8( riic , RIIC_REG_SR2_OFFSET );
    sr2 &= ( uint8_t )~RIIC_SR2_CLEAR_MASK;
    I2C_RIIC_Write8( riic , RIIC_REG_SR2_OFFSET , sr2 );
}

static I2C_Result I2C_RIIC_WaitSet    ( I2C_RIIC * const riic , uint8_t mask , uint32_t timeoutLoop )
{
    while ( timeoutLoop > 0UL )
    {
        if ( ( I2C_RIIC_Read8( riic , RIIC_REG_SR2_OFFSET ) & mask ) == mask )
        {
            return I2C_RESULT_OK;
        }

        timeoutLoop--;
    }

    return I2C_RESULT_TIMEOUT;
}

static I2C_Result I2C_RIIC_WaitClear  ( I2C_RIIC * const riic , uint8_t mask , uint32_t timeoutLoop )
{
    while ( timeoutLoop > 0UL )
    {
        if ( ( I2C_RIIC_Read8( riic , RIIC_REG_CR2_OFFSET ) & mask ) == 0U )
        {
            return I2C_RESULT_OK;
        }

        timeoutLoop--;
    }

    return I2C_RESULT_TIMEOUT;
}

static I2C_Result I2C_RIIC_WaitTxReady ( I2C_RIIC * const riic , uint32_t timeoutLoop )
{
    uint8_t sr2;

    while ( timeoutLoop > 0UL )
    {
        sr2 = I2C_RIIC_Read8( riic , RIIC_REG_SR2_OFFSET );

        if ( ( sr2 & RIIC_SR2_ERROR_MASK ) != 0U )
        {
            g_riic_diag_last_stage  = 1U;
            g_riic_diag_last_sr2    = sr2;
            g_riic_diag_last_cr2    = I2C_RIIC_Read8( riic , RIIC_REG_CR2_OFFSET );

            if ( ( sr2 & RIIC_SR2_NACKF ) != 0U )
            {
                g_riic_diag_last_result = ( uint8_t )I2C_RESULT_NACK;
                return I2C_RESULT_NACK;
            }

            g_riic_diag_last_result = ( uint8_t )I2C_RESULT_ERROR;
            return I2C_RESULT_ERROR;
        }

        if ( ( sr2 & RIIC_SR2_TDRE ) != 0U )
        {
            return I2C_RESULT_OK;
        }

        timeoutLoop--;
    }

    g_riic_diag_last_stage  = 1U;
    g_riic_diag_last_sr2    = I2C_RIIC_Read8( riic , RIIC_REG_SR2_OFFSET );
    g_riic_diag_last_cr2    = I2C_RIIC_Read8( riic , RIIC_REG_CR2_OFFSET );
    g_riic_diag_last_result = ( uint8_t )I2C_RESULT_TIMEOUT;

    return I2C_RESULT_TIMEOUT;
}

static I2C_Result I2C_RIIC_WaitRxReady ( I2C_RIIC * const riic , uint32_t timeoutLoop )
{
    uint8_t sr2;

    while ( timeoutLoop > 0UL )
    {
        sr2 = I2C_RIIC_Read8( riic , RIIC_REG_SR2_OFFSET );

        if ( ( sr2 & RIIC_SR2_ERROR_MASK ) != 0U )
        {
            if ( ( sr2 & RIIC_SR2_NACKF ) != 0U )
            {
                return I2C_RESULT_NACK;
            }

            return I2C_RESULT_ERROR;
        }

        if ( ( sr2 & RIIC_SR2_RDRF ) != 0U )
        {
            return I2C_RESULT_OK;
        }

        timeoutLoop--;
    }

    return I2C_RESULT_TIMEOUT;
}

static I2C_Result I2C_RIIC_WaitTxEnd  ( I2C_RIIC * const riic , uint32_t timeoutLoop )
{
    uint8_t sr2;

    while ( timeoutLoop > 0UL )
    {
        sr2 = I2C_RIIC_Read8( riic , RIIC_REG_SR2_OFFSET );

        if ( ( sr2 & RIIC_SR2_ERROR_MASK ) != 0U )
        {
            if ( ( sr2 & RIIC_SR2_NACKF ) != 0U )
            {
                return I2C_RESULT_NACK;
            }

            return I2C_RESULT_ERROR;
        }

        if ( ( sr2 & RIIC_SR2_TEND ) != 0U )
        {
            return I2C_RESULT_OK;
        }

        timeoutLoop--;
    }

    return I2C_RESULT_TIMEOUT;
}

static I2C_Result I2C_RIIC_IssueStart ( I2C_RIIC * const riic , uint8_t restart , uint32_t timeoutLoop )
{
    uint8_t cr2;
    I2C_Result result;

    cr2 = I2C_RIIC_Read8( riic , RIIC_REG_CR2_OFFSET );

    if ( restart == 0U )
    {
        cr2 |= RIIC_CR2_ST;
    }
    else
    {
        cr2 |= RIIC_CR2_RS;
    }

    I2C_RIIC_Write8( riic , RIIC_REG_CR2_OFFSET , cr2 );

    result = I2C_RIIC_WaitSet( riic , RIIC_SR2_START , timeoutLoop );

    if ( result != I2C_RESULT_OK )
    {
        g_riic_diag_last_stage  = 2U;
        g_riic_diag_last_sr2    = I2C_RIIC_Read8( riic , RIIC_REG_SR2_OFFSET );
        g_riic_diag_last_cr2    = I2C_RIIC_Read8( riic , RIIC_REG_CR2_OFFSET );
        g_riic_diag_last_result = ( uint8_t )result;
        return result;
    }

    return I2C_RIIC_WaitTxReady( riic , timeoutLoop );
}

static I2C_Result I2C_RIIC_IssueStop  ( I2C_RIIC * const riic , uint32_t timeoutLoop )
{
    uint8_t cr2;
    I2C_Result result;

    cr2 = I2C_RIIC_Read8( riic , RIIC_REG_CR2_OFFSET );
    cr2 |= RIIC_CR2_SP;
    I2C_RIIC_Write8( riic , RIIC_REG_CR2_OFFSET , cr2 );

    result = I2C_RIIC_WaitSet( riic , RIIC_SR2_STOP , timeoutLoop );

    if ( result != I2C_RESULT_OK )
    {
        return result;
    }

    I2C_RIIC_ClearStatus( riic );

    return I2C_RESULT_OK;
}

/*-------------------------------------------------------------------------------------------------
    Software Fallback
-------------------------------------------------------------------------------------------------*/
static void I2C_RIIC_Delay           ( I2C_RIIC * const riic )
{
    volatile uint16_t i;

    for ( i = 0U ; i < riic->delayLoop ; i++ )
    {
    }
}

static void I2C_RIIC_SCL_Low         ( I2C_RIIC * const riic )
{
    PORT_Write        ( &riic->scl , PORT_LEVEL_LOW );
    PORT_SetDirection ( &riic->scl , PORT_DIR_OUTPUT );
}

static void I2C_RIIC_SCL_Release     ( I2C_RIIC * const riic )
{
    PORT_SetDirection ( &riic->scl , PORT_DIR_INPUT );
}

static void I2C_RIIC_SDA_Low         ( I2C_RIIC * const riic )
{
    PORT_Write        ( &riic->sda , PORT_LEVEL_LOW );
    PORT_SetDirection ( &riic->sda , PORT_DIR_OUTPUT );
}

static void I2C_RIIC_SDA_Release     ( I2C_RIIC * const riic )
{
    PORT_SetDirection ( &riic->sda , PORT_DIR_INPUT );
}

static uint8_t I2C_RIIC_SDA_Read     ( I2C_RIIC * const riic )
{
    return ( PORT_Read( &riic->sda ) == PORT_LEVEL_HIGH ) ? 1U : 0U;
}

static void I2C_RIIC_Start           ( I2C_RIIC * const riic )
{
    I2C_RIIC_SDA_Release( riic );
    I2C_RIIC_SCL_Release( riic );
    I2C_RIIC_Delay      ( riic );
    I2C_RIIC_SDA_Low    ( riic );
    I2C_RIIC_Delay      ( riic );
    I2C_RIIC_SCL_Low    ( riic );
    I2C_RIIC_Delay      ( riic );
}

static void I2C_RIIC_Stop            ( I2C_RIIC * const riic )
{
    I2C_RIIC_SDA_Low    ( riic );
    I2C_RIIC_Delay      ( riic );
    I2C_RIIC_SCL_Release( riic );
    I2C_RIIC_Delay      ( riic );
    I2C_RIIC_SDA_Release( riic );
    I2C_RIIC_Delay      ( riic );
}

static uint8_t I2C_RIIC_WriteByte    ( I2C_RIIC * const riic , uint8_t value )
{
    uint8_t bit;
    uint8_t ack;

    for ( bit = 0U ; bit < 8U ; bit++ )
    {
        if ( ( value & 0x80U ) == 0U )
        {
            I2C_RIIC_SDA_Low( riic );
        }
        else
        {
            I2C_RIIC_SDA_Release( riic );
        }

        I2C_RIIC_Delay      ( riic );
        I2C_RIIC_SCL_Release( riic );
        I2C_RIIC_Delay      ( riic );
        I2C_RIIC_SCL_Low    ( riic );
        I2C_RIIC_Delay      ( riic );

        value <<= 1U;
    }

    I2C_RIIC_SDA_Release( riic );
    I2C_RIIC_Delay      ( riic );
    I2C_RIIC_SCL_Release( riic );
    I2C_RIIC_Delay      ( riic );
    ack = ( I2C_RIIC_SDA_Read( riic ) == 0U ) ? 1U : 0U;
    I2C_RIIC_SCL_Low    ( riic );
    I2C_RIIC_Delay      ( riic );

    return ack;
}

static uint8_t I2C_RIIC_ReadByte     ( I2C_RIIC * const riic , uint8_t ack )
{
    uint8_t bit;
    uint8_t value;

    value = 0U;
    I2C_RIIC_SDA_Release( riic );

    for ( bit = 0U ; bit < 8U ; bit++ )
    {
        value <<= 1U;
        I2C_RIIC_Delay      ( riic );
        I2C_RIIC_SCL_Release( riic );
        I2C_RIIC_Delay      ( riic );

        if ( I2C_RIIC_SDA_Read( riic ) != 0U )
        {
            value |= 1U;
        }

        I2C_RIIC_SCL_Low( riic );
        I2C_RIIC_Delay  ( riic );
    }

    if ( ack != 0U )
    {
        I2C_RIIC_SDA_Low( riic );
    }
    else
    {
        I2C_RIIC_SDA_Release( riic );
    }

    I2C_RIIC_Delay      ( riic );
    I2C_RIIC_SCL_Release( riic );
    I2C_RIIC_Delay      ( riic );
    I2C_RIIC_SCL_Low    ( riic );
    I2C_RIIC_Delay      ( riic );
    I2C_RIIC_SDA_Release( riic );

    return value;
}


/*-------------------------------------------------------------------------------------------------
    Layer       : MCAL
    Module      : I2C_SW
    CPU         : R7F701684 RH850F1KMS-1
    Description : Software I2C backend for I2C class
-------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------
    include
-------------------------------------------------------------------------------------------------*/
#include    "I2C.h"

/*-------------------------------------------------------------------------------------------------
    define
-------------------------------------------------------------------------------------------------*/
#define I2C_SW_DEFAULT_DELAY_LOOP  32U

/*-------------------------------------------------------------------------------------------------
    signature
-------------------------------------------------------------------------------------------------*/
static I2C_Result I2C_SW_Open       ( I2C * const this );
static I2C_Result I2C_SW_Close      ( I2C * const this );
static I2C_Result I2C_SW_SetClock   ( I2C * const this , uint32_t clockHz );
static I2C_Result I2C_SW_Write      ( I2C * const this , const uint8_t *txData , uint16_t txSize , uint8_t issueStop );
static I2C_Result I2C_SW_Read       ( I2C * const this , uint8_t *rxData , uint16_t rxSize , uint8_t issueStop );
static I2C_Result I2C_SW_WriteRead  ( I2C * const this , const uint8_t *txData , uint16_t txSize , uint8_t *rxData , uint16_t rxSize );

static void       I2C_SW_Delay      ( I2C_SW * const sw );
static void       I2C_SW_SCL_Low    ( I2C_SW * const sw );
static void       I2C_SW_SCL_Release( I2C_SW * const sw );
static void       I2C_SW_SDA_Low    ( I2C_SW * const sw );
static void       I2C_SW_SDA_Release( I2C_SW * const sw );
static uint8_t    I2C_SW_SDA_Read   ( I2C_SW * const sw );
static void       I2C_SW_Start      ( I2C_SW * const sw );
static void       I2C_SW_Stop       ( I2C_SW * const sw );
static uint8_t    I2C_SW_WriteByte  ( I2C_SW * const sw , uint8_t value );
static uint8_t    I2C_SW_ReadByte   ( I2C_SW * const sw , uint8_t ack );

static const I2C_Ops s_swOps =
{
    I2C_SW_Open,
    I2C_SW_Close,
    I2C_SW_SetClock,
    I2C_SW_Write,
    I2C_SW_Read,
    I2C_SW_WriteRead
};

/*-------------------------------------------------------------------------------------------------
    InitConfig
-------------------------------------------------------------------------------------------------*/
void I2C_SW_InitConfig               ( I2C_SW * const this ,
                                       uint8_t sclPort , uint8_t sclPin ,
                                       uint8_t sdaPort , uint8_t sdaPin )
{
    PORT_Constructor( &this->scl , sclPort , sclPin );
    PORT_Constructor( &this->sda , sdaPort , sdaPin );

    this->delayLoop = I2C_SW_DEFAULT_DELAY_LOOP;
    this->opened = 0U;
}

/*-------------------------------------------------------------------------------------------------
    Attach
-------------------------------------------------------------------------------------------------*/
void I2C_SW_Attach                   ( I2C * const i2c , I2C_SW * const sw )
{
    I2C_SetOps( i2c , &s_swOps , sw );
}

/*-------------------------------------------------------------------------------------------------
    Open
-------------------------------------------------------------------------------------------------*/
static I2C_Result I2C_SW_Open        ( I2C * const this )
{
    I2C_SW *sw;

    sw = ( I2C_SW * )this->context;

    if ( sw == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    PORT_SetMode      ( &sw->scl , PORT_MODE_GPIO );
    PORT_SetMode      ( &sw->sda , PORT_MODE_GPIO );
    PORT_SetPullup    ( &sw->scl , 1U );
    PORT_SetPullup    ( &sw->sda , 1U );

    I2C_SW_SCL_Release( sw );
    I2C_SW_SDA_Release( sw );

    sw->opened = 1U;

    return I2C_RESULT_OK;
}

/*-------------------------------------------------------------------------------------------------
    Close
-------------------------------------------------------------------------------------------------*/
static I2C_Result I2C_SW_Close       ( I2C * const this )
{
    I2C_SW *sw;

    sw = ( I2C_SW * )this->context;

    if ( sw == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    I2C_SW_SCL_Release( sw );
    I2C_SW_SDA_Release( sw );
    sw->opened = 0U;

    return I2C_RESULT_OK;
}

/*-------------------------------------------------------------------------------------------------
    SetClock
-------------------------------------------------------------------------------------------------*/
static I2C_Result I2C_SW_SetClock    ( I2C * const this , uint32_t clockHz )
{
    I2C_SW *sw;
    uint32_t delayLoop;

    sw = ( I2C_SW * )this->context;

    if ( sw == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    if ( clockHz == 0UL )
    {
        return I2C_RESULT_INVALID;
    }

    delayLoop = ( 1000000UL / clockHz ) + 1UL;

    if ( delayLoop > 65535UL )
    {
        delayLoop = 65535UL;
    }

    if ( delayLoop < 2UL )
    {
        delayLoop = 2UL;
    }

    sw->delayLoop = ( uint16_t )delayLoop;

    return I2C_RESULT_OK;
}

/*-------------------------------------------------------------------------------------------------
    Write
-------------------------------------------------------------------------------------------------*/
static I2C_Result I2C_SW_Write       ( I2C * const this , const uint8_t *txData , uint16_t txSize , uint8_t issueStop )
{
    I2C_SW *sw;
    uint16_t i;
    uint8_t addressByte;

    sw = ( I2C_SW * )this->context;

    if ( ( sw == NULL ) || ( sw->opened == 0U ) )
    {
        return I2C_RESULT_NOT_READY;
    }

    addressByte = ( uint8_t )( ( this->slaveAddress7 << 1U ) | 0U );

    I2C_SW_Start( sw );

    if ( I2C_SW_WriteByte( sw , addressByte ) == 0U )
    {
        I2C_SW_Stop( sw );
        return I2C_RESULT_NACK;
    }

    for ( i = 0U ; i < txSize ; i++ )
    {
        if ( I2C_SW_WriteByte( sw , txData[ i ] ) == 0U )
        {
            I2C_SW_Stop( sw );
            return I2C_RESULT_NACK;
        }
    }

    if ( issueStop != 0U )
    {
        I2C_SW_Stop( sw );
    }

    return I2C_RESULT_OK;
}

/*-------------------------------------------------------------------------------------------------
    Read
-------------------------------------------------------------------------------------------------*/
static I2C_Result I2C_SW_Read        ( I2C * const this , uint8_t *rxData , uint16_t rxSize , uint8_t issueStop )
{
    I2C_SW *sw;
    uint16_t i;
    uint8_t addressByte;

    sw = ( I2C_SW * )this->context;

    if ( ( sw == NULL ) || ( sw->opened == 0U ) )
    {
        return I2C_RESULT_NOT_READY;
    }

    addressByte = ( uint8_t )( ( this->slaveAddress7 << 1U ) | 1U );

    I2C_SW_Start( sw );

    if ( I2C_SW_WriteByte( sw , addressByte ) == 0U )
    {
        I2C_SW_Stop( sw );
        return I2C_RESULT_NACK;
    }

    for ( i = 0U ; i < rxSize ; i++ )
    {
        rxData[ i ] = I2C_SW_ReadByte( sw , ( i < ( uint16_t )( rxSize - 1U ) ) ? 1U : 0U );
    }

    if ( issueStop != 0U )
    {
        I2C_SW_Stop( sw );
    }

    return I2C_RESULT_OK;
}

/*-------------------------------------------------------------------------------------------------
    WriteRead
-------------------------------------------------------------------------------------------------*/
static I2C_Result I2C_SW_WriteRead   ( I2C * const this , const uint8_t *txData , uint16_t txSize , uint8_t *rxData , uint16_t rxSize )
{
    I2C_SW *sw;
    uint16_t i;
    uint8_t addressWrite;
    uint8_t addressRead;

    sw = ( I2C_SW * )this->context;

    if ( ( sw == NULL ) || ( sw->opened == 0U ) )
    {
        return I2C_RESULT_NOT_READY;
    }

    addressWrite = ( uint8_t )( ( this->slaveAddress7 << 1U ) | 0U );
    addressRead  = ( uint8_t )( ( this->slaveAddress7 << 1U ) | 1U );

    I2C_SW_Start( sw );

    if ( I2C_SW_WriteByte( sw , addressWrite ) == 0U )
    {
        I2C_SW_Stop( sw );
        return I2C_RESULT_NACK;
    }

    for ( i = 0U ; i < txSize ; i++ )
    {
        if ( I2C_SW_WriteByte( sw , txData[ i ] ) == 0U )
        {
            I2C_SW_Stop( sw );
            return I2C_RESULT_NACK;
        }
    }

    I2C_SW_Start( sw );

    if ( I2C_SW_WriteByte( sw , addressRead ) == 0U )
    {
        I2C_SW_Stop( sw );
        return I2C_RESULT_NACK;
    }

    for ( i = 0U ; i < rxSize ; i++ )
    {
        rxData[ i ] = I2C_SW_ReadByte( sw , ( i < ( uint16_t )( rxSize - 1U ) ) ? 1U : 0U );
    }

    I2C_SW_Stop( sw );

    return I2C_RESULT_OK;
}

/*-------------------------------------------------------------------------------------------------
    Delay
-------------------------------------------------------------------------------------------------*/
static void I2C_SW_Delay             ( I2C_SW * const sw )
{
    volatile uint16_t i;

    for ( i = 0U ; i < sw->delayLoop ; i++ )
    {
    }
}

/*-------------------------------------------------------------------------------------------------
    Line Control
-------------------------------------------------------------------------------------------------*/
static void I2C_SW_SCL_Low           ( I2C_SW * const sw )
{
    PORT_Write        ( &sw->scl , PORT_LEVEL_LOW );
    PORT_SetDirection ( &sw->scl , PORT_DIR_OUTPUT );
}

static void I2C_SW_SCL_Release       ( I2C_SW * const sw )
{
    PORT_SetDirection ( &sw->scl , PORT_DIR_INPUT );
}

static void I2C_SW_SDA_Low           ( I2C_SW * const sw )
{
    PORT_Write        ( &sw->sda , PORT_LEVEL_LOW );
    PORT_SetDirection ( &sw->sda , PORT_DIR_OUTPUT );
}

static void I2C_SW_SDA_Release       ( I2C_SW * const sw )
{
    PORT_SetDirection ( &sw->sda , PORT_DIR_INPUT );
}

static uint8_t I2C_SW_SDA_Read       ( I2C_SW * const sw )
{
    return ( PORT_Read( &sw->sda ) == PORT_LEVEL_HIGH ) ? 1U : 0U;
}

/*-------------------------------------------------------------------------------------------------
    Start Stop
-------------------------------------------------------------------------------------------------*/
static void I2C_SW_Start             ( I2C_SW * const sw )
{
    I2C_SW_SDA_Release( sw );
    I2C_SW_SCL_Release( sw );
    I2C_SW_Delay      ( sw );
    I2C_SW_SDA_Low    ( sw );
    I2C_SW_Delay      ( sw );
    I2C_SW_SCL_Low    ( sw );
    I2C_SW_Delay      ( sw );
}

static void I2C_SW_Stop              ( I2C_SW * const sw )
{
    I2C_SW_SDA_Low    ( sw );
    I2C_SW_Delay      ( sw );
    I2C_SW_SCL_Release( sw );
    I2C_SW_Delay      ( sw );
    I2C_SW_SDA_Release( sw );
    I2C_SW_Delay      ( sw );
}

/*-------------------------------------------------------------------------------------------------
    Byte Access
-------------------------------------------------------------------------------------------------*/
static uint8_t I2C_SW_WriteByte      ( I2C_SW * const sw , uint8_t value )
{
    uint8_t bit;
    uint8_t ack;

    for ( bit = 0U ; bit < 8U ; bit++ )
    {
        if ( ( value & 0x80U ) == 0U )
        {
            I2C_SW_SDA_Low( sw );
        }
        else
        {
            I2C_SW_SDA_Release( sw );
        }

        I2C_SW_Delay      ( sw );
        I2C_SW_SCL_Release( sw );
        I2C_SW_Delay      ( sw );
        I2C_SW_SCL_Low    ( sw );
        I2C_SW_Delay      ( sw );

        value <<= 1U;
    }

    I2C_SW_SDA_Release( sw );
    I2C_SW_Delay      ( sw );
    I2C_SW_SCL_Release( sw );
    I2C_SW_Delay      ( sw );
    ack = ( I2C_SW_SDA_Read( sw ) == 0U ) ? 1U : 0U;
    I2C_SW_SCL_Low    ( sw );
    I2C_SW_Delay      ( sw );

    return ack;
}

static uint8_t I2C_SW_ReadByte       ( I2C_SW * const sw , uint8_t ack )
{
    uint8_t bit;
    uint8_t value;

    value = 0U;
    I2C_SW_SDA_Release( sw );

    for ( bit = 0U ; bit < 8U ; bit++ )
    {
        value <<= 1U;
        I2C_SW_Delay      ( sw );
        I2C_SW_SCL_Release( sw );
        I2C_SW_Delay      ( sw );

        if ( I2C_SW_SDA_Read( sw ) != 0U )
        {
            value |= 1U;
        }

        I2C_SW_SCL_Low( sw );
        I2C_SW_Delay  ( sw );
    }

    if ( ack != 0U )
    {
        I2C_SW_SDA_Low( sw );
    }
    else
    {
        I2C_SW_SDA_Release( sw );
    }

    I2C_SW_Delay      ( sw );
    I2C_SW_SCL_Release( sw );
    I2C_SW_Delay      ( sw );
    I2C_SW_SCL_Low    ( sw );
    I2C_SW_Delay      ( sw );
    I2C_SW_SDA_Release( sw );

    return value;
}


/*-------------------------------------------------------------------------------------------------
    Layer       : MCAL
    Module      : I2C_DMA
    CPU         : R7F701684 RH850F1KMS-1
    Description : DMA-enabled I2C backend (RIIC bridge)
-------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------
    signature
-------------------------------------------------------------------------------------------------*/
static I2C_Result I2C_DMA_Open       ( I2C * const this );
static I2C_Result I2C_DMA_Close      ( I2C * const this );
static I2C_Result I2C_DMA_SetClock   ( I2C * const this , uint32_t clockHz );
static I2C_Result I2C_DMA_Write      ( I2C * const this , const uint8_t *txData , uint16_t txSize , uint8_t issueStop );
static I2C_Result I2C_DMA_Read       ( I2C * const this , uint8_t *rxData , uint16_t rxSize , uint8_t issueStop );
static I2C_Result I2C_DMA_WriteRead  ( I2C * const this , const uint8_t *txData , uint16_t txSize , uint8_t *rxData , uint16_t rxSize );
static uint16_t   I2C_DMA_CopyToTxShadow ( I2C_DMA * const dma , const uint8_t *src , uint16_t size );
static uint16_t   I2C_DMA_CopyFromRxShadow ( I2C_DMA * const dma , uint8_t *dst , uint16_t size );
static DMA_Result I2C_DMA_MemoryCopy ( DMA * const dmaObj , uintptr_t src , uintptr_t dst , uint16_t size );

static const I2C_Ops s_dmaOps =
{
    I2C_DMA_Open,
    I2C_DMA_Close,
    I2C_DMA_SetClock,
    I2C_DMA_Write,
    I2C_DMA_Read,
    I2C_DMA_WriteRead
};

/*-------------------------------------------------------------------------------------------------
    InitConfig
-------------------------------------------------------------------------------------------------*/
void I2C_DMA_InitConfig               ( I2C_DMA * const this , uint8_t channel )
{
    if ( this == NULL )
    {
        return;
    }

    this->channel = channel;
    this->opened  = 0U;
    this->txDmaReady = 0U;
    this->rxDmaReady = 0U;
    this->lastTxUsedDma = 0U;
    this->lastRxUsedDma = 0U;
    this->lastTxSize    = 0U;
    this->lastRxSize    = 0U;
    this->txDma   = NULL;
    this->rxDma   = NULL;

    I2C_RIIC_InitConfig( &this->bridgeRIIC , channel );
    I2C_RIIC_Attach    ( &this->bridgeI2C , &this->bridgeRIIC );
}

/*-------------------------------------------------------------------------------------------------
    AttachDma
-------------------------------------------------------------------------------------------------*/
void I2C_DMA_AttachDma                ( I2C_DMA * const this , DMA * const txDma , DMA * const rxDma )
{
    if ( this == NULL )
    {
        return;
    }

    this->txDma = txDma;
    this->rxDma = rxDma;
}

/*-------------------------------------------------------------------------------------------------
    Attach
-------------------------------------------------------------------------------------------------*/
void I2C_DMA_Attach                   ( I2C * const i2c , I2C_DMA * const dma )
{
    if ( ( i2c == NULL ) || ( dma == NULL ) )
    {
        return;
    }

    i2c->channel = dma->channel;
    I2C_SetOps( i2c , &s_dmaOps , dma );
}

/*-------------------------------------------------------------------------------------------------
    Open
-------------------------------------------------------------------------------------------------*/
static I2C_Result I2C_DMA_Open        ( I2C * const this )
{
    I2C_DMA *dma;
    I2C_Result result;
    DMA_Result dmaResult;

    if ( this == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    dma = ( I2C_DMA * )this->context;

    if ( dma == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    I2C_RIIC_InitConfig( &dma->bridgeRIIC , dma->channel );
    I2C_RIIC_Attach    ( &dma->bridgeI2C , &dma->bridgeRIIC );

    result = I2C_Constructor( &dma->bridgeI2C );

    if ( result != I2C_RESULT_OK )
    {
        return result;
    }

    dma->opened = 1U;

    dma->txDmaReady = 0U;
    dma->rxDmaReady = 0U;

    if ( dma->txDma != NULL )
    {
        dmaResult = DMA_Constructor( dma->txDma );

        if ( dmaResult == DMA_RESULT_OK )
        {
            dma->txDmaReady = 1U;
        }
    }

    if ( dma->rxDma != NULL )
    {
        dmaResult = DMA_Constructor( dma->rxDma );

        if ( dmaResult == DMA_RESULT_OK )
        {
            dma->rxDmaReady = 1U;
        }
    }

    return I2C_SetClock( &dma->bridgeI2C , this->clockHz );
}

/*-------------------------------------------------------------------------------------------------
    Close
-------------------------------------------------------------------------------------------------*/
static I2C_Result I2C_DMA_Close       ( I2C * const this )
{
    I2C_DMA *dma;
    I2C_Result result;

    if ( this == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    dma = ( I2C_DMA * )this->context;

    if ( dma == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    result = I2C_Destructor( &dma->bridgeI2C );

    if ( dma->txDmaReady != 0U )
    {
        ( void )DMA_Destructor( dma->txDma );
    }

    if ( dma->rxDmaReady != 0U )
    {
        ( void )DMA_Destructor( dma->rxDma );
    }

    dma->txDmaReady = 0U;
    dma->rxDmaReady = 0U;
    dma->opened = 0U;

    return result;
}

/*-------------------------------------------------------------------------------------------------
    SetClock
-------------------------------------------------------------------------------------------------*/
static I2C_Result I2C_DMA_SetClock    ( I2C * const this , uint32_t clockHz )
{
    I2C_DMA *dma;

    if ( this == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    dma = ( I2C_DMA * )this->context;

    if ( ( dma == NULL ) || ( dma->opened == 0U ) )
    {
        return I2C_RESULT_NOT_READY;
    }

    return I2C_SetClock( &dma->bridgeI2C , clockHz );
}

/*-------------------------------------------------------------------------------------------------
    Write
-------------------------------------------------------------------------------------------------*/
static I2C_Result I2C_DMA_Write       ( I2C * const this , const uint8_t *txData , uint16_t txSize , uint8_t issueStop )
{
    I2C_DMA *dma;
    const uint8_t *txPtr;
    uint16_t useSize;

    if ( this == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    dma = ( I2C_DMA * )this->context;

    if ( ( dma == NULL ) || ( dma->opened == 0U ) )
    {
        return I2C_RESULT_NOT_READY;
    }

    I2C_SetAddress7( &dma->bridgeI2C , this->slaveAddress7 );

    dma->lastTxUsedDma = 0U;
    dma->lastTxSize    = txSize;

    txPtr = txData;
    useSize = txSize;

    if ( ( txData != NULL ) && ( txSize > 0U ) && ( txSize <= ( uint16_t )sizeof( dma->txShadow ) ) )
    {
        useSize = I2C_DMA_CopyToTxShadow( dma , txData , txSize );
        txPtr   = dma->txShadow;

        if ( dma->txDmaReady != 0U )
        {
            dma->lastTxUsedDma = 1U;
        }
    }

    return I2C_Write( &dma->bridgeI2C , txPtr , useSize , issueStop );
}

/*-------------------------------------------------------------------------------------------------
    Read
-------------------------------------------------------------------------------------------------*/
static I2C_Result I2C_DMA_Read        ( I2C * const this , uint8_t *rxData , uint16_t rxSize , uint8_t issueStop )
{
    I2C_DMA *dma;
    I2C_Result result;
    uint16_t useSize;

    if ( this == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    dma = ( I2C_DMA * )this->context;

    if ( ( dma == NULL ) || ( dma->opened == 0U ) )
    {
        return I2C_RESULT_NOT_READY;
    }

    I2C_SetAddress7( &dma->bridgeI2C , this->slaveAddress7 );

    dma->lastRxUsedDma = 0U;
    dma->lastRxSize    = rxSize;

    if ( ( rxData == NULL ) || ( rxSize == 0U ) )
    {
        return I2C_Read( &dma->bridgeI2C , rxData , rxSize , issueStop );
    }

    if ( rxSize > ( uint16_t )sizeof( dma->rxShadow ) )
    {
        return I2C_Read( &dma->bridgeI2C , rxData , rxSize , issueStop );
    }

    useSize = ( rxSize <= ( uint16_t )sizeof( dma->rxShadow ) ) ? rxSize : ( uint16_t )sizeof( dma->rxShadow );
    result = I2C_Read( &dma->bridgeI2C , dma->rxShadow , useSize , issueStop );

    if ( result != I2C_RESULT_OK )
    {
        return result;
    }

    ( void )I2C_DMA_CopyFromRxShadow( dma , rxData , useSize );

    if ( dma->rxDmaReady != 0U )
    {
        dma->lastRxUsedDma = 1U;
    }

    return I2C_RESULT_OK;
}

/*-------------------------------------------------------------------------------------------------
    WriteRead
-------------------------------------------------------------------------------------------------*/
static I2C_Result I2C_DMA_WriteRead   ( I2C * const this , const uint8_t *txData , uint16_t txSize , uint8_t *rxData , uint16_t rxSize )
{
    I2C_DMA *dma;
    I2C_Result result;
    const uint8_t *txPtr;
    uint16_t txUseSize;
    uint16_t rxUseSize;

    if ( this == NULL )
    {
        return I2C_RESULT_INVALID;
    }

    dma = ( I2C_DMA * )this->context;

    if ( ( dma == NULL ) || ( dma->opened == 0U ) )
    {
        return I2C_RESULT_NOT_READY;
    }

    I2C_SetAddress7( &dma->bridgeI2C , this->slaveAddress7 );

    dma->lastTxUsedDma = 0U;
    dma->lastRxUsedDma = 0U;
    dma->lastTxSize    = txSize;
    dma->lastRxSize    = rxSize;

    if ( ( txSize > ( uint16_t )sizeof( dma->txShadow ) ) ||
         ( rxSize > ( uint16_t )sizeof( dma->rxShadow ) ) )
    {
        return I2C_WriteRead( &dma->bridgeI2C , txData , txSize , rxData , rxSize );
    }

    txPtr = txData;
    txUseSize = txSize;

    if ( ( txData != NULL ) && ( txSize > 0U ) )
    {
        txUseSize = I2C_DMA_CopyToTxShadow( dma , txData , txSize );
        txPtr     = dma->txShadow;

        if ( dma->txDmaReady != 0U )
        {
            dma->lastTxUsedDma = 1U;
        }
    }

    if ( ( rxData == NULL ) || ( rxSize == 0U ) )
    {
        return I2C_WriteRead( &dma->bridgeI2C , txPtr , txUseSize , rxData , rxSize );
    }

    rxUseSize = ( rxSize <= ( uint16_t )sizeof( dma->rxShadow ) ) ? rxSize : ( uint16_t )sizeof( dma->rxShadow );
    result = I2C_WriteRead( &dma->bridgeI2C , txPtr , txUseSize , dma->rxShadow , rxUseSize );

    if ( result != I2C_RESULT_OK )
    {
        return result;
    }

    ( void )I2C_DMA_CopyFromRxShadow( dma , rxData , rxUseSize );

    if ( dma->rxDmaReady != 0U )
    {
        dma->lastRxUsedDma = 1U;
    }

    return I2C_RESULT_OK;
}

static uint16_t I2C_DMA_CopyToTxShadow ( I2C_DMA * const dma , const uint8_t *src , uint16_t size )
{
    uint16_t copySize;
    uint16_t i;

    copySize = ( size <= ( uint16_t )sizeof( dma->txShadow ) ) ? size : ( uint16_t )sizeof( dma->txShadow );

    if ( ( dma->txDmaReady != 0U ) && ( src != NULL ) && ( copySize > 0U ) )
    {
        if ( I2C_DMA_MemoryCopy( dma->txDma , ( uintptr_t )src , ( uintptr_t )dma->txShadow , copySize ) == DMA_RESULT_OK )
        {
            return copySize;
        }
    }

    for ( i = 0U ; i < copySize ; i++ )
    {
        dma->txShadow[ i ] = src[ i ];
    }

    return copySize;
}

static uint16_t I2C_DMA_CopyFromRxShadow ( I2C_DMA * const dma , uint8_t *dst , uint16_t size )
{
    uint16_t copySize;
    uint16_t i;

    copySize = ( size <= ( uint16_t )sizeof( dma->rxShadow ) ) ? size : ( uint16_t )sizeof( dma->rxShadow );

    if ( ( dma->rxDmaReady != 0U ) && ( dst != NULL ) && ( copySize > 0U ) )
    {
        if ( I2C_DMA_MemoryCopy( dma->rxDma , ( uintptr_t )dma->rxShadow , ( uintptr_t )dst , copySize ) == DMA_RESULT_OK )
        {
            return copySize;
        }
    }

    for ( i = 0U ; i < copySize ; i++ )
    {
        dst[ i ] = dma->rxShadow[ i ];
    }

    return copySize;
}

static DMA_Result I2C_DMA_MemoryCopy ( DMA * const dmaObj , uintptr_t src , uintptr_t dst , uint16_t size )
{
    DMA_Result result;

    result = DMA_Configure( dmaObj ,
                            src ,
                            dst ,
                            size ,
                            DMA_TRANSFER_MEMORY_TO_PERIPHERAL ,
                            DMA_ADDRESS_INCREMENTED ,
                            DMA_ADDRESS_INCREMENTED );

    if ( result != DMA_RESULT_OK )
    {
        return result;
    }

    result = DMA_Start( dmaObj );

    if ( result != DMA_RESULT_OK )
    {
        return result;
    }

    return DMA_Wait( dmaObj , dmaObj->timeoutLoop );
}
