#include "port/types.h"
struct S_fn_802DC080 { char pad[0x5c]; F32 v; };
extern "C" float fn_802DC080(S_fn_802DC080* s) { return s->v; }
