#include "port/types.h"
extern "C" { extern const F32 lbl_8038A3F0[]; void fn_802F3CD8(void* s); }
struct It { S32 a; F32 b; S32 c0, c1; S32 c; };
struct S { It it[4]; S32 n; };
extern "C" void fn_802F3AA4(S* s, int a, int c) { int n = s->n; if (n + 1 <= 3) { It* e = &s->it[n]; e->a = a; e->c = c; e->b = lbl_8038A3F0[0]; s->n = s->n + 1; fn_802F3CD8(s); } }
