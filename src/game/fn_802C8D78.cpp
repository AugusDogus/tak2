#include "port/types.h"
extern "C" void fn_802D30A8(void*, float, float);
struct M { S32 x; void Go(float f1, float f2) { fn_802D30A8(this, f1, f2); } }; struct E { char pad[0x4e4]; M m; char rest[0x540 - 4 - 0x4e4]; };
extern "C" void fn_802C8D78(E* p, int i, float f1, float f2) { p[i].m.Go(f1, f2); }
