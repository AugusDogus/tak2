#include "port/types.h"
struct S { char pad[8]; F32 v[4]; };
extern "C" void fn_80177F34(S* p, int i, float f) { p->v[i] = f; }
