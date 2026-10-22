#include "port/types.h"
struct S_fn_802D403C { char pad[0x50]; F32 v; };
extern "C" float fn_802D403C(S_fn_802D403C* s) { return s->v; }
