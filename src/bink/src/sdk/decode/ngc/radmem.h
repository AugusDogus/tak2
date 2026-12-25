// Adapted from mitsevox/n100f (Scooby-Doo! Night of 100 Frights decompilation), CC0-1.0.
#ifndef BINK_RADMEM_H
#define BINK_RADMEM_H

#include "radtypes.h"

typedef void* (*RADMEMALLOC)(U32 size);
typedef void (*RADMEMFREE)(void* mem);

#ifdef __cplusplus
extern "C" {
#endif

void* radmalloc(U32 size);
void radfree(void* ptr);
void RADSetMemory(RADMEMALLOC a, RADMEMFREE f);

#ifdef __cplusplus
}
#endif

#endif
