/*-------------------------------------------------------------------------------------------------
    Layer       : Kernel
    Module      : Kernel
    CPU         : R7F701684 RH850F1KMS-1
    Description : Kernel
-------------------------------------------------------------------------------------------------*/
#ifndef KERNEL_H
#define KERNEL_H

/*-------------------------------------------------------------------------------------------------
    include
-------------------------------------------------------------------------------------------------*/
#include <stdint.h>
#include <setjmp.h>

/*-------------------------------------------------------------------------------------------------
    define
-------------------------------------------------------------------------------------------------*/
#define KERNEL_EXCEPTION_UNSPECIFIED 1

/*-------------------------------------------------------------------------------------------------
    type
-------------------------------------------------------------------------------------------------*/
typedef struct Kernel_ExceptionFrameTag
{
    jmp_buf                             context;
    struct Kernel_ExceptionFrameTag    *previous;
    int                                 code;
} Kernel_ExceptionFrame;

/*-------------------------------------------------------------------------------------------------
    asm
-------------------------------------------------------------------------------------------------*/
#pragma inline_asm Kernel_Nop
static void Kernel_Nop ( void )
{
    nop
}

#pragma inline_asm Kernel_Syncp
static void Kernel_Syncp ( void )
{
    syncp
}

#define NOP()       Kernel_Nop ( )
#define SYNCP()     Kernel_Syncp ( )

#define try \
    do { \
        Kernel_ExceptionFrame kernelExceptionFrame; \
        int kernelExceptionState = Kernel_ExceptionEnter ( &kernelExceptionFrame ); \
        if ( kernelExceptionState == 0 )

#define catch(exceptionCode) \
        else if ( kernelExceptionFrame.code == ( exceptionCode ) )

#define catch_all \
        else

#define finally \
        Kernel_ExceptionLeave ( &kernelExceptionFrame ); \
    } while ( 0 )

#define throw(exceptionCode) \
    Kernel_ExceptionThrow ( exceptionCode )

/*-------------------------------------------------------------------------------------------------
    extern
-------------------------------------------------------------------------------------------------*/
extern uint32_t KernelEnabler;

/*-------------------------------------------------------------------------------------------------
    signature
-------------------------------------------------------------------------------------------------*/
int  Kernel_ExceptionEnter ( Kernel_ExceptionFrame * const frame );
void Kernel_ExceptionLeave ( Kernel_ExceptionFrame * const frame );
void Kernel_ExceptionThrow ( int exceptionCode );

void Kernel_Constructor ( void );
void Kernel_Destructor  ( void );
void Kernel_Sleep       ( void );
void Kernel_Wakeup      ( void );

#endif
