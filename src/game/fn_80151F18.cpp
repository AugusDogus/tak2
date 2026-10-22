#include "port/types.h"
struct V5 { F32 a, b, c, d, e; };
struct S { char pad[0x684]; V5 s, d; };
extern "C" void fn_80151F18(S* p) { p->d.a = p->s.a; p->d.b = p->s.b; p->d.c = p->s.c; p->d.d = p->s.d; p->d.e = p->s.e; }
