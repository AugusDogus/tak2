#include "port/types.h"
struct S_fn_80183280 { char pad[0x14]; F32 v; };
extern "C" float fn_80183280(S_fn_80183280* s) { return s->v; }
