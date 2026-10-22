#include "port/types.h"
struct S_fn_802689EC { char pad[0x44]; S32 v; };
extern "C" int fn_802689EC(S_fn_802689EC* s) { return s->v; }
