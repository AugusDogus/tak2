#include "port/types.h"
struct V3 { F32 x, y, z; };
extern "C" float fn_802AB6B8(char*, int);
extern "C" char* fn_802AB650(char*, int);
extern "C" void fn_80097390(char* p, int i) { V3 v; V3* pv = &v; pv->x = fn_802AB6B8(p, i); pv->y = fn_802AB6B8(p, i); pv->z = fn_802AB6B8(p, i); PORT_F(V3, fn_802AB650(p, i), 0x10) = *pv; }
