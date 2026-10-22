#include "port/types.h"
struct S { char pad[0x14]; F32 v[4]; };
extern "C" void fn_80177D30(S*);
extern "C" void fn_80177E48(S* p, int i, float f) { p->v[i] = f; fn_80177D30(p); }
