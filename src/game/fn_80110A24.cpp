#include "port/types.h"
struct V3 { F32 x, y, z; V3 operator+(const V3& o) const { V3 r; r.x = x + o.x; r.y = y + o.y; r.z = z + o.z; return r; } };
extern "C" float fn_80110A24(char* p) { V3 a = *(V3*)(p + 0x334) + *(V3*)(p + 0x13c); V3 b = *(V3*)(p + 0x334) + *(V3*)(p + 0x148); return PORT_F(F32, p, 0x338) - a.y; }
