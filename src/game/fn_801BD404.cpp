#include "port/types.h"
// Alignment unit of a heap block: 1 << (header >> 27).
extern "C" unsigned fn_801BD404(U32* b) { return 1u << (*b >> 27); }
