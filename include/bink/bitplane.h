// Adapted from the n100f decompilation project (Scooby-Doo! Night of 100 Frights), CC0 1.0.
#ifndef BINK_BITPLANE_H
#define BINK_BITPLANE_H

#include "types.h"
#include "bink/varbits.h"

void ReadBPLossless(S16* coefs, VARBITS* vb);
void ReadBPLossyWithMotion(U8* dest, U32 pitch, VARBITS* vb, U32 q, U8* motion);

#endif
