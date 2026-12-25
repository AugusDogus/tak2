#include "port/types.h"
struct S { char pad[0x14]; F32 v[5]; F32 k; };
extern "C" void fn_80177D30(S*);
extern "C" void fn_80177E10(S* p, float f, int i) { p->v[i] = f * p->k + p->v[i]; fn_80177D30(p); }
