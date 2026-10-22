#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern char lbl_803D55F4[];
extern char lbl_803D53E4[];
extern char lbl_803552A0[], lbl_803552C8[], lbl_803552D4[], lbl_803552E8[], lbl_803552F4[];
char* fn_801E1F28(char*);
char* fn_801CBA50(char*, char*, int, int);
char* fn_801E1E58(char*, char*, char*);
void fn_801E1E30(char*, char*, char*);
void fn_801C0F1C(void);
void fn_801B77D8(char*, ...);
}
struct Xform { Mtx33 m; F32 pad[3]; Vec3f t; };
static inline Vec3f Apply(const Xform& x, const Vec3f& v)
{
    return Vec3f(v.x * x.m.m[0] + x.t.x, v.x * x.m.m[1] + x.t.y, v.x * x.m.m[2] + x.t.z);
}
// Obsolete sound emitter: load its model, read "soundName"/"distanceNoVolume"/"soundVolume",
// compute its position (unused) and warn that it is obsolete (owns its literal).
extern "C" void fn_80088DDC(void)
{
    char* f = fn_801E1F28(lbl_803D55F4);
    if (!f) return;
    char* c = fn_801CBA50(lbl_803D53E4, f, 0, 0);
    if (!c) return;
    char* s = fn_801E1E58(lbl_803D55F4, lbl_803552C8, lbl_803552A0);
    fn_801E1E30(lbl_803D55F4, lbl_803552D4, lbl_803552A0);
    fn_801E1E30(lbl_803D55F4, lbl_803552E8, lbl_803552A0);
    fn_801C0F1C();
    volatile Vec3f v(0.0f, 0.0f, 0.0f);
    volatile Vec3f p = Apply(*(Xform*)(c + 0x10), (Vec3f&)v);
    if (s && *s) fn_801B77D8(lbl_803552F4, s);
}
