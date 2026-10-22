#include "port/types.h"
struct S { char pad[0x2bd4]; S32 a[4]; S32 b[4]; S32 c; S32 d; };
extern "C" void fn_800E53BC(S* p) { for (int i = 0; i < 4; i++) { p->a[i] = 0; p->b[i] = 0; } p->c = 0; p->d = -1; }
