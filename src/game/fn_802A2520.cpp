#include "port/types.h"
#include "math/vec.h"
struct O {
    char pad[0x18]; GP(Vec3f) base; char pad1[0x30 - 0x1c]; F32 t; char pad2[0x38 - 0x34];
    S32 n; GP(U32) h; GP(Vec3f) a; GP(Vec3f) b;
};
extern "C" {
extern F32 lbl_80406F68;   // pi
extern F32 lbl_80406F6C;   // 2 pi
float fn_8018D25C(float);  // cosf
float fn_8018D424(float);  // sinf
void fn_802A4C90(unsigned);
}
static inline float WrapPi(float a)
{
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline void SetOffset(Vec3f& d, const Vec3f& b, float x, float y, float z)
{
    d.Set(b.x + x, b.y + y, b.z + z);
}
// Three pairs of points circle the base point, one pair per coordinate plane.
extern "C" int fn_802A2520(O* o, float dt)
{
    o->t += dt;
    float a = WrapPi(o->t * 3.0f);
    float c = fn_8018D25C(a);
    float s = fn_8018D424(a);
    float z = o->base->z, x = o->base->x;
    o->a[0].Set(x + s * 3.0f, o->base->y, z + c * 3.0f);
    SetOffset(o->b[0], *o->base, s * 2.0f, 0.0f, c * 2.0f);
    SetOffset(o->a[1], *o->base, 0.0f, s * 3.0f, c * 3.0f);
    SetOffset(o->b[1], *o->base, 0.0f, s * 2.0f, c * 2.0f);
    SetOffset(o->a[2], *o->base, s * 3.0f, c * 3.0f, 0.0f);
    SetOffset(o->b[2], *o->base, s * 2.0f, c * 2.0f, 0.0f);
    for (int i = 0; i < o->n; i++) fn_802A4C90(o->h[i]);
    return 1;
}
