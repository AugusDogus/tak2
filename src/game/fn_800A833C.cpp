#include "port/types.h"
struct E { S32 a, b; };
struct P { char pad[0x4d8]; E e[3]; };
extern "C" void fn_800A8400(P*);
extern "C" void fn_800A833C(P* p, int v) { if (!v) return; for (int i = 0; i <= 2; i++) if (v == p->e[i].a) { p->e[i].a = 0; if (PORT_F(S32, p, 0x188)) PORT_F(S32, p, 0x4f0) = 1; else fn_800A8400(p); return; } }
