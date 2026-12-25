#include "port/types.h"
#include "math/vec.h"
struct Key { char pad[0x14]; F32 len, start; float Len() const { return len; } };
// IsZero with the reference passed by address
inline bool Tiny(float f, const float& ref = 1.0f) { unsigned e = (*(unsigned*)&f >> 23) & 0xff; if (e != 0) return ((*(unsigned*)&ref >> 23) & 0xff) >= e + 127; return true; }
struct Curve {
    char pad[0x18]; S32 n; GP(Vec3f) pts; S32 c20; GP(Key) keys; char pad28[0x58 - 0x28]; GP(Vec3f) h; S32 c5c;
    F32 t, u; GP(Vec3f) p0; GP(Vec3f) p1; GP(Vec3f) p2; GP(Vec3f) p3;
};
extern "C" {
extern S32 lbl_804057B0;
void Profiler_Start(int);
void Profiler_Stop(int);
float fn_8026DCDC(Curve*, float);
int fn_8026DE20(Curve*, float);
int fn_8026BB24(Curve*);
}
// Point of the curve at distance t; caches the segment and its parameter for the derivative.
extern "C" Vec3f fn_8026EC24(Curve* c, float t)
{
    Profiler_Start(lbl_804057B0);
    t = fn_8026DCDC(c, t);
    int i = fn_8026DE20(c, t);
    float u;
    if (!Tiny(c->keys[i].len, 1.0f)) u = (t - c->keys[i].start) / c->keys[i].len;
    else u = 1.0f;
    float v = 1.0f - u;
    float v2 = v * v, u2 = u * u;
    float a = v * v2;
    float b = 3.0f * u * v2;
    float d = 3.0f * u2 * v;
    float e = u * u2;
    Vec3f* p0 = &c->pts[i];
    Vec3f* p1 = &c->h[i * 2];
    Vec3f* p2 = &c->h[i * 2 + 1];
    Vec3f* p3 = &c->pts[i + 1];
    if (fn_8026BB24(c) && i == c->n - 1) p3 = &c->pts[0];
    Vec3f r;
    r = *p0 * a + *p1 * b + *p2 * d + *p3 * e;
    c->t = t; c->u = u; c->p0 = p0; c->p1 = p1; c->p2 = p2; c->p3 = p3;
    Profiler_Stop(lbl_804057B0);
    return r;
}
