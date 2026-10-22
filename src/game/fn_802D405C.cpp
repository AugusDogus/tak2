#include "port/types.h"
struct S_fn_802D405C { char pad[0x2c]; F32 v; };
extern "C" float fn_802D405C(S_fn_802D405C* s) { return s->v; }
