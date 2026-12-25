#include "port/types.h"
extern "C" void CMenuItem_SetColor(void*, float, float, float, float);
struct M { S32 x; void Go(float f1, float f2, float f3, float f4) { CMenuItem_SetColor(this, f1, f2, f3, f4); } }; struct E { char pad[0x348]; M m; char rest[0x540 - 4 - 0x348]; };
extern "C" void fn_802C8DFC(E* p, int i, float f1, float f2, float f3, float f4) { p[i].m.Go(f1, f2, f3, f4); }
