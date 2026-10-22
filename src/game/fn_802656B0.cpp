#include "port/types.h"
struct S_fn_802656B0 { char pad[0x30]; F32 v; };
extern "C" float fn_802656B0(S_fn_802656B0* s) { return s->v; }
