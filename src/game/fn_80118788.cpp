#include "port/types.h"
#include "math/vec.h"
extern "C" char gEvents[];
extern "C" void CEventDispatcher_Send(char*, int, void*, int, int);
struct M { Vec3f pos; F32 k; S32 r; };
extern "C" int fn_80118788(Vec3f* v) { M m; m.r = 0; m.k = 100000.0f; m.pos = *v; CEventDispatcher_Send(gEvents, 0x10000, &m, 0, 0); return m.r; }
