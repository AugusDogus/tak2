/* Adapted from the n100f decompilation (github.com/mitsevox/n100f, CC0 1.0). */
#ifndef BINK_BINKACD_H
#define BINK_BINKACD_H

#include "bink_types.h"

void* BinkAudioDecompressOpen(U32 rate, U32 chans, U32 flags);
void BinkAudioDecompress(void* ac, S16** out, U32* len, void* src, void** srcend);
void BinkAudioDecompressClose(void* ac);

#endif
