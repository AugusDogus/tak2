#include "port/types.h"
struct S_fn_802DC060 { char pad[0x34]; F32 v; };
extern "C" float fn_802DC060(S_fn_802DC060* s) { return s->v; }
