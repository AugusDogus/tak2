#include "port/types.h"
#include "math/vec.h"
struct S { char pad[0x10]; Vec3f v; };
struct O {
    char pad[4];
    GP(void) vp4;
    char pad2[0x60 - 8];
    F32 f60;
    S32 i64;
    F32 f68;
    S32 i6c;
    F32 f70, f74;
    char sub78[4];
};
extern "C" {
extern char lbl_80382418[];
int fn_802C401C(O*, int, S*);
int AmbientTrack__Copy(char*, int);
}
static inline float Min(float a, float b)
{
    if (!(a >= b)) return a;
    return b;
}
static inline float Volume(const Vec3f& v) { return v.x * v.y * v.z; }
static inline float Min3(float a, float b, float c) { return Min(Min(a, b), c); }
extern "C" O* fn_802656C0(O* o, int a, S* s, int d, float f1, int e, float f2) {
    fn_802C401C(o, a, s);
    o->vp4 = lbl_80382418;
    o->i64 = d;
    o->f68 = f1;
    AmbientTrack__Copy(o->sub78, e);
    const Vec3f& v = s->v;
    o->f60 = Volume(v);
    float n = Min3(v.x, v.y, v.z);
    float len = v.Length();
    o->f70 = (len - n) * (1.0f - f2) + n;
    float dd = len - o->f70;
    if (!(__builtin_fabsf(dd) >= 0.0000001f)) {
        o->i6c = 0;
    } else {
        o->i6c = 1;
        o->f74 = 1.0f / dd;
    }
    return o;
}
