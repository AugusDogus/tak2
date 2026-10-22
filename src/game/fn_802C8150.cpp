#include "port/types.h"
struct S_fn_802C8150 { char pad[0x4034]; F32 v; };
extern "C" float fn_802C8150(S_fn_802C8150* s) { return s->v; }
