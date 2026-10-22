#include "port/types.h"
struct S_fn_802D4064 { char pad[0x30]; F32 v; };
extern "C" float fn_802D4064(S_fn_802D4064* s) { return s->v; }
