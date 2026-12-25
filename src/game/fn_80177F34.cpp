#include "port/types.h"
struct S { char pad[8]; F32 v[4]; };
extern "C" void fn_80177F34(S* p, float f, int i) { p->v[i] = f; }
