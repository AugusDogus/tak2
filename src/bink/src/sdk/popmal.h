/* Adapted from the n100f decompilation (github.com/mitsevox/n100f, CC0 1.0). */
#ifndef BINK_POPMAL_H
#define BINK_POPMAL_H

#include "bink_types.h"

void pushmalloc(void** ptr, U32 amount);
U32 popmalloctotal(void);
void* popmalloc(U32 extra);

#endif
