#include "port/types.h"
struct S_fn_802656A0 { char pad[0x28]; S32 v; };
extern "C" int fn_802656A0(S_fn_802656A0* s) { return s->v; }
