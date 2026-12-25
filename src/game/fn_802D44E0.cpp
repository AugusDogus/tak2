#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
struct Vec3 {
    F32 x, y, z;
    Vec3() {}
    Vec3(float ax, float ay, float az) { x = ax; y = ay; z = az; }
};
struct Vec2 { F32 x, y; };
struct Vtx { F32 x, y, u, v, r, g, b, a; };
struct M4 {
    F32 m[4][4];
    Vec3 Transform(float x, float y) const
    {
        return Vec3(x * m[0][0] + y * m[1][0] + m[3][0], x * m[0][1] + y * m[1][1] + m[3][1],
                    x * m[0][2] + y * m[1][2] + m[3][2]);
    }
};
struct Widget {
    char pad[0x1c];
    S32 w, h;                            // +0x1c default size
    char pad24[8];
    F32 sx, sy;                          // +0x2c
    char pad34[0x3c];
    Vtx v[4];                            // +0x70
    Vec2 off[4];                         // +0xf0 corner offsets in units of the size
};
static inline int Bits(float x)
{
    union { float f; int i; } u;
    u.f = x;
    return u.i;
}
// The four corners of the widget, transformed by m.
extern "C" void fn_802D44E0(Widget* o, const M4* m, Vec3* out)
{
    float w = o->sx;
    float h = o->sy;
    if (Bits(w) == 0) w = (float)o->w;
    if (Bits(h) == 0) h = (float)o->h;
    for (int i = 0; i < 4; i++) {
        float x = o->off[i].x * w + o->v[i].x;
        float y = o->off[i].y * h + o->v[i].y;
        out[i] = m->Transform(x, y);
    }
}
