#include "port/types.h"
struct S_fn_802689FC { char pad[0x10]; S32 v; };
extern "C" int fn_802689FC(S_fn_802689FC* s) { return s->v; }
