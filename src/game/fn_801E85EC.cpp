#include "port/types.h"
#include "game/vtab.h"
struct V3 {
    F32 x, y, z;
    V3() {}
    V3(float a, float b, float c) : x(a), y(b), z(c) {}
};
struct M9 { F32 m[9]; };
struct Sub { char pad[0xde]; unsigned char b; };
struct P { GP(Sub) s; };
struct Base { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS4(h) virtual void S60(M9*); };
struct O : Base { char pad2[0x574 - 0x34]; GP(P) p; char pad3[0x5bc - 0x578]; V3 v; };
extern "C" V3 fn_8023BF5C(O*, int);   // returns by value like its definition (was an out pointer; host ABI, 2026-10-07) // out a1=3
extern "C" void fn_801E85EC(O* o, V3* out)
{
    V3 pos;
    pos = fn_8023BF5C(o, o->p->s->b);
    M9 m;
    o->S60(&m);
    V3 v = o->v;
    V3 r(v.x * m.m[0] + v.y * m.m[3] + v.z * m.m[6], v.x * m.m[1] + v.y * m.m[4] + v.z * m.m[7], v.x * m.m[2] + v.y * m.m[5] + v.z * m.m[8]);
    V3 s(pos.x + r.x, pos.y + r.y, pos.z + r.z);
    *out = s;
}
