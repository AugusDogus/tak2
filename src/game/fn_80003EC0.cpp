#include "port/types.h"
struct S_fn_80003EC0 { char pad[0x4]; S32 v; };
extern "C" int fn_80003EC0(S_fn_80003EC0* s) { return s->v; }
