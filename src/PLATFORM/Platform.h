/*-------------------------------------------------------------------------------------------------
    Layer       : Platform
    Module      : Platform
    CPU         : R7F701684 RH850F1KMS-1
    Description : Platform Kernel
-------------------------------------------------------------------------------------------------*/
#ifndef PLATFORM_H
#define PLATFORM_H

/*-------------------------------------------------------------------------------------------------
    signature
-------------------------------------------------------------------------------------------------*/
void Platform_Constructor ( void );
void Platform_Destructor  ( void );
void Platform_Sleep  ( void );
void Platform_Wakeup ( void );

#endif
