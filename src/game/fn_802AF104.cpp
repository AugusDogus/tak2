#include "port/types.h"
struct S_fn_802AF104 { char pad[0xd8]; S32 v; };
extern "C" int fn_802AF104(S_fn_802AF104* s) { return s->v; }
