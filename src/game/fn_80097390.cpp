#include "port/types.h"
struct V3 { F32 x, y, z; };
extern "C" float ts_PopFloat(char*, int);
extern "C" char* ts_PopInt(char*, int);
extern "C" void Light__SetPointLightPos(char* p, int i) { V3 v; V3* pv = &v; pv->x = ts_PopFloat(p, i); pv->y = ts_PopFloat(p, i); pv->z = ts_PopFloat(p, i); PORT_F(V3, ts_PopInt(p, i), 0x10) = *pv; }
