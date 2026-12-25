// Adapted from mitsevox/n100f (Scooby-Doo! Night of 100 Frights decompilation), CC0-1.0.
#ifndef BINK_BINKNGC_H
#define BINK_BINKNGC_H

#include "radtypes.h"

#ifdef __cplusplus
extern "C" {
#endif

U32 mult64anddiv(U32 a, U32 b, U32 d);
U32 mult64andshift(U32 a, U32 b, U32 shift);
U32 RADTimerRead(void);
void radmemset16(void* dest, U16 value, U32 size);

#ifdef __cplusplus
}
#endif

#endif
