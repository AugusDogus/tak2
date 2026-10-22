#include "port/types.h"
struct S { char pad[0x4c]; S32 a[4]; };
extern "C" void fn_800DA1F0(S* p, int v) { for (int i = 0; i < 4; i++) if (p->a[i] == v) p->a[i] = 0; }
