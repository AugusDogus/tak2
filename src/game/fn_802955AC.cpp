#include "port/types.h"
#include "math/vec.h"
struct Box {
    Vec3f lo, hi;
};
struct Ent {
    U32 id;
    U32 fl;
    S32 kind;
    U16 tex;
    char pad2[0x90 - 0xe];
    F32 size;
    S32 x94;
    char pad3[0xa8 - 0x98];
    F32 density;
};
extern "C" {
extern S32 lbl_80406058;                  // random state
void fn_8028D870(int kind, int tex, Vec3f* pos, Vec3f* dir, F32* speed, Vec3f* acc, float x, float y, float z, float w,
                 int g, int flags, int id, int a, int b, Ent* owner);
float fn_801CDF9C(S32*, float);
}
static inline float Vol(const Vec3f& a, const Vec3f& b) { return (b.x - a.x) * (b.y - a.y) * (b.z - a.z); }
static inline float Rnd(float n) { return fn_801CDF9C(&lbl_80406058, n); }
// Emit particles at random places in a box, as many as its volume asks for; returns the unused fraction.
extern "C" float fn_802955AC(Ent* o, int id, Box* b, float carry)
{
    float vol = Vol(b->lo, b->hi);
    if (__builtin_fabsf(vol) < 1e-7f) return carry;
    Vec3f d = b->hi - b->lo;
    float n = vol * (1.0f / o->density) * 0.1f + carry;
    while (n >= 1.0f) {
        n -= 1.0f;
        Vec3f p = b->lo;
        p.Set(Rnd(1.0f), Rnd(1.0f), Rnd(1.0f));
        p = p * d;
        int flags = 0x20000;
        if (o->fl & 0x100000) flags = 0x2020000;
        fn_8028D870(o->kind, o->tex, &p, 0, 0, 0, 0.0f, o->size, 1.0f, 1.0f, o->x94, flags, id, 0, 0, o);
    }
    return n;
}
