#include "port/types.h"
#include "game/vtab.h"
struct V3 {
    F32 x, y, z;
    V3() {}
    V3(float a, float b, float c) { x = a; y = b; z = c; }
    V3 operator-() const { return V3(-x, -y, -z); }
};
struct V { VS8(a) VS3(b) virtual int F(const V3&, const V3&, int); };
struct Obj {
    U8 pad00[0x44];
    U8 flags;    // 0x44
    U8 pad45[0x77];
    GP(V) o;     // 0xbc
    U8 padc0[0x18];
    V3 pos;      // 0xd8
    V3 dir;      // 0xe4
    U8 padf0[0x48];
    S32 arg;     // 0x138
    U8 pad13c[0x744];
    S32 res;     // 0x880
};
extern "C" void fn_80184CE0(Obj* p)
{
    if (p->o) p->res = p->o->F(p->pos, -p->dir, p->arg);
    if (p->flags & 8) p->res = -1;
}
