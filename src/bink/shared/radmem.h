/* Adapted from the n100f decompilation (github.com/mitsevox/n100f, CC0 1.0). */
#ifndef BINK_RADMEM_H
#define BINK_RADMEM_H

#include "bink_types.h"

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
