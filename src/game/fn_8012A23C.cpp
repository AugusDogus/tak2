#include "port/types.h"
struct S_fn_8012A23C { char pad[0x540]; S32 v; };
extern "C" int fn_8012A23C(S_fn_8012A23C* s) { return s->v; }
