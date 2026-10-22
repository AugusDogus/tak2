#include "port/types.h"
extern "C" void fn_802D348C(void*, float);
struct M { S32 x; void Go(float f1) { fn_802D348C(this, f1); } }; struct E { char pad[0x4e4]; M m; char rest[0x540 - 4 - 0x4e4]; };
extern "C" void fn_802C8DA4(E* p, int i, float f1) { p[i].m.Go(f1); }
