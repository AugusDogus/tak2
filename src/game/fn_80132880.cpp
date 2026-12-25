#include "port/types.h"
extern "C" F32 lbl_80406F68;
extern "C" F32 lbl_80406F6C;
struct V3 { F32 x, y, z; void Set(float a, float b, float c) { x = a; y = b; z = c; } };
static inline float WrapPi(float t) {
    if (t > 1000.0f || !(t >= -1000.0f)) t = 0.0f;
    while (t < -lbl_80406F68) t += lbl_80406F6C;
    while (t > lbl_80406F68) t -= lbl_80406F6C;
    return t;
}
struct Pl { char p0[0x70]; V3 vel; char p7c[0x36c - 0x7c]; F32 yaw; F32 f370; void SetYaw(float t) { yaw = t; } };
struct P { GP(Pl) pl; char p4[0x27f0 - 4]; F32 speed; };
extern "C" void fn_80132880(P* p, float a, float b, float c) {
    p->pl->vel.Set(0.0f, c + p->speed, 0.0f);
    float t = p->speed * a + b;
    p->pl->SetYaw(WrapPi(t));
}
