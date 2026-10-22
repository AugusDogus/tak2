#include "port/types.h"
struct S_fn_802DC070 { char pad[0x54]; F32 v; };
extern "C" float fn_802DC070(S_fn_802DC070* s) { return s->v; }
