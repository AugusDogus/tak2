#include "port/types.h"
struct S_fn_802D8B08 { char pad[0x1b0]; F32 v; };
extern "C" float fn_802D8B08(S_fn_802D8B08* s) { return s->v; }
