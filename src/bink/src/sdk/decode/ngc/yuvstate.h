// Adapted from mitsevox/n100f (Scooby-Doo! Night of 100 Frights decompilation), CC0-1.0.
#ifndef BINK_YUVSTATE_H
#define BINK_YUVSTATE_H

#include "radtypes.h"

typedef struct YUVSTATE
{
    U8* dst0;
    U8* dst1;
    U8* y0;
    U8* y1;
    U8* u;
    U8* v;
    U8* a0;
    U8* a1;
    S32 pitch;
    U8* base;
} YUVSTATE;

extern YUVSTATE S;

#endif
