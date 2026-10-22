#include "port/types.h"
struct S_fn_8020C440 { char pad[0x4f4]; S32 v; };
extern "C" int fn_8020C440(S_fn_8020C440* s) { return s->v; }
