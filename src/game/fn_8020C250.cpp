#include "port/types.h"
struct V3 {
    F32 x, y, z;
    V3() {}
    V3(float a, float b, float c) : x(a), y(b), z(c) {}
};
extern "C" void fn_8020C250(V3* out, char* o, V3* p)
{
    V3 pos = *(V3*)(o + 0x34);
    F32* m = (F32*)(o + 0x40);
    V3 v = *(V3*)(o + 0x70);
    V3* base = (V3*)(o + 0x64);
    V3 d(pos.x - p->x, pos.y - p->y, pos.z - p->z);
    V3 w(v.x * m[0] + v.y * m[3] + v.z * m[6], v.x * m[1] + v.y * m[4] + v.z * m[7], v.x * m[2] + v.y * m[5] + v.z * m[8]);
    V3 c(d.y * w.z - w.y * d.z, w.x * d.z - d.x * w.z, d.x * w.y - w.x * d.y);
    *out = V3(base->x + c.x, base->y + c.y, base->z + c.z);
}
