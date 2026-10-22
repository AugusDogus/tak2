#include "port/types.h"
struct S_fn_802D8B00 { char pad[0x1bc]; F32 v; };
extern "C" float fn_802D8B00(S_fn_802D8B00* s) { return s->v; }
