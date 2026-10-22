#include "port/types.h"
struct S_fn_8020C018 { char pad[0x25c]; S32 v; };
extern "C" int fn_8020C018(S_fn_8020C018* s) { return s->v; }
