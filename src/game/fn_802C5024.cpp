#include "port/types.h"
struct S_fn_802C5024 { char pad[0x28]; S32 v; };
extern "C" int fn_802C5024(S_fn_802C5024* s) { return s->v; }
