#include "port/types.h"
// Alignment mask of a heap block: unit - 1.
extern "C" unsigned fn_801BD3EC(U32* b) { return ~(~0u << (*b >> 27)); }
