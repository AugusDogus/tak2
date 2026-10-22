#include "port/types.h"
struct S_fn_80259EBC { char pad[0x8]; S32 v; };
extern "C" int fn_80259EBC(S_fn_80259EBC* s) { return s->v; }
