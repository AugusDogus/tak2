#include "port/types.h"
struct S_fn_802656A8 { char pad[0x2c]; S32 v; };
extern "C" int fn_802656A8(S_fn_802656A8* s) { return s->v; }
