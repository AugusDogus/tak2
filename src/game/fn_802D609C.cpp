#include "port/types.h"
struct S_fn_802D609C { char pad[0x1110]; S32 v; };
extern "C" int fn_802D609C(S_fn_802D609C* s) { return s->v; }
