#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
struct CurveBase {
    char pad[0x14];
    VS1(a) virtual Vec3f S1(float);
};
struct Curve : CurveBase {
    char pad2[0x60 - 0x18];
    F32 t;
    F32 u;
    GP(Vec3f) p0;
    GP(Vec3f) p1;
    GP(Vec3f) p2;
    GP(Vec3f) p3;
};
extern "C" {
extern S32 lbl_804057B0;
void Profiler_Start(int);
void Profiler_Stop(int);
}
// First derivative of the cubic Bezier segment at t (the segment and u are cached for the last t).
extern "C" Vec3f fn_8026F01C(Curve* c, float t)
{
    if (c->t != t) c->S1(t);
    Profiler_Start(lbl_804057B0);
    float u = c->u;
    float v = 1.0f - u;
    float a = v * v * 3.0f;
    v *= 6.0f;
    float b = u * v;
    float d = u * u * 3.0f;
    Vec3f r = *c->p0 * -a + *c->p1 * (a - b) + *c->p2 * (b - d) + *c->p3 * d;
    Profiler_Stop(lbl_804057B0);
    return r;
}
