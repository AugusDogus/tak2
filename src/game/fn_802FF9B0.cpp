#include "port/types.h"
struct V { F32 x, y, z; V() {} V(float a, float b, float c) { x = a; y = b; z = c; } };
struct M { F32 m[16]; };
static inline V Xf(const V& v, const M& M) {
    return V(v.x * M.m[0] + v.y * M.m[4] + v.z * M.m[8] + M.m[12],
             v.x * M.m[1] + v.y * M.m[5] + v.z * M.m[9] + M.m[13],
             v.x * M.m[2] + v.y * M.m[6] + v.z * M.m[10] + M.m[14]);
}
struct E { F32 a, b, c; };
struct O { char pad[0xf0]; E e[3]; char pad2[0x154 - 0xf0 - 0x24]; F32 f154; char pad3[0x1fc - 0x158]; M m; };
extern "C" void fn_802FF9B0(O* o, V* in) {
    int best = 0;
    for (int i = 1; i <= 2; i++) if (o->e[i].c < o->e[best].c) best = i;
    V t = Xf(*in, o->m);
    o->e[best].a = t.x;
    o->e[best].b = t.z;
    o->e[best].c = o->f154;
}
