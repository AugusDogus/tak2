#include "port/types.h"
struct S_fn_8020C000 { char pad[0x374]; S32 v; };
extern "C" int fn_8020C000(S_fn_8020C000* s) { return s->v; }
