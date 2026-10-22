#include "port/types.h"
struct S_fn_802AFEBC { char pad[0x10]; U16 v; };
extern "C" unsigned short fn_802AFEBC(S_fn_802AFEBC* s) { return s->v; }
