#include "port/types.h"
#include "game/vtab.h"
struct V3 { F32 x, y, z; };
struct Rect { F32 x0, z0, x1, z1; void Set(float a, float b, float c, float d) { x0 = a; z0 = b; x1 = c; z1 = d; } };
struct Ob {
    char d[0x30];
    VS8(f0)
    VS8(f1)
    VS8(f2)
    VS8(f3)
    VS8(f4)
    VS1(f5)
    virtual V3* s41();
};
struct Sphere { char pad[0x1c]; F32 r; char pad2[4]; GP(V3) pos; };
struct Ob2 : Ob { char pad[0x138 - 0x34]; Sphere s; char pad2[0x174 - 0x160]; Rect box; };
extern "C" void fn_802598A4(Ob2* o, float f) {
    Sphere* s = &o->s;
    float r = s->r;
    float x0 = s->pos->x - r, z0 = s->pos->z - r, x1 = s->pos->x + r, z1 = s->pos->z + r;
    V3* d = o->s41();
    if (!(d->x >= 0.0f)) x0 += d->x * f; else x1 += d->x * f;
    if (!(d->z >= 0.0f)) z0 += d->z * f; else z1 += d->z * f;
    o->box.Set(x0, z0, x1, z1);
}
