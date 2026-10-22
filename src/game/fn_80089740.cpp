#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern char lbl_803D55F4[];
extern char lbl_803D53E4[];
extern char lbl_803552A0[], lbl_803553B4[], lbl_803553C0[], lbl_803553C8[], lbl_803553D8[], lbl_803553EC[], lbl_80355340[], lbl_80355348[];
char* fn_801E1F28(char*);
char* fn_801CBA50(char*, char*, int, int);
float fn_801E1E30(char*, char*, char*);
void fn_80288C44(Vec3f*, int, int, int, float, float, float, float, float, float, float);
}
struct Xform { Mtx33 m; F32 pad[3]; Vec3f t; };
static inline Vec3f Apply(const Xform& x, const Vec3f& v)
{
    return Vec3f(v.x * x.m.m[0] + x.t.x, v.x * x.m.m[1] + x.t.y, v.x * x.m.m[2] + x.t.z);
}
// Shockwave emitter: load its model, read the ring parameters and start the wave at its position (owns its literal).
extern "C" void fn_80089740(void)
{
    char* f = fn_801E1F28(lbl_803D55F4);
    if (!f) return;
    char* c = fn_801CBA50(lbl_803D53E4, f, 0, 0);
    if (!c) return;
    float r0 = fn_801E1E30(lbl_803D55F4, lbl_803553B4, lbl_803552A0);
    float range = fn_801E1E30(lbl_803D55F4, lbl_803553C0, lbl_803552A0);
    float vel = fn_801E1E30(lbl_803D55F4, lbl_803553C8, lbl_803552A0);
    float acc = fn_801E1E30(lbl_803D55F4, lbl_803553D8, lbl_803552A0);
    float amp = fn_801E1E30(lbl_803D55F4, lbl_803553EC, lbl_803552A0);
    float damp = fn_801E1E30(lbl_803D55F4, lbl_80355340, lbl_803552A0);
    float life = fn_801E1E30(lbl_803D55F4, lbl_80355348, lbl_803552A0);
    volatile Vec3f v(0.0f, 0.0f, 0.0f);
    Vec3f p = Apply(*(Xform*)(c + 0x10), (Vec3f&)v);
    fn_80288C44(&p, 0, 0, 0, r0, range, vel, acc, amp, damp, life);
}
