#include "port/types.h"
struct S_fn_802656B8 { char pad[0x34]; F32 v; };
extern "C" float fn_802656B8(S_fn_802656B8* s) { return s->v; }
